// =====================================================================
//  MECE-309 Otonom Forklift - WiFi KUMANDA (Wemos D1 mini, ESP8266)
//
//  Kendi WiFi ağını açar, Chrome'da http://192.168.4.1 sayfasını gösterir.
//  Telefondan gelen komutları seri hattan Mega'ya iletir, Mega'dan gelen
//  bilgileri ve günlüğü sayfaya verir. Bu kod D1 mini'ye yüklenir.
//
//  Bağlantı:  D5 (RX) <- Mega D18 (TX1), 1k/2k gerilim bölücü ile (5 V -> 3.3 V)
//             D6 (TX) -> Mega D19 (RX1)
//             5V, G   -> 5.0 V'a ayarlı voltaj düşürücü, ortak GND
//
//  Satır biçimi: $icerik*HH   (HH = XOR sağlaması)
// =====================================================================
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <SoftwareSerial.h>
#include "sayfa.h"

const char *AG_ADI   = "MECE309-Robot";
const char *AG_SIFRE = "robot309!";       // en az 8 karakter, kendi şifrenizle değiştirin, GitHub'a göndermeyin
const unsigned long HAT_BAUD = 38400;

const unsigned long TELEFON_ZAMAN_ASIMI_MS = 350;   // telefondan sürüş gelmezse Mega'ya bir şey gönderilmez
const unsigned long KONTROL_KILIDI_MS      = 2000;  // aynı anda tek telefon sürebilir

SoftwareSerial hat(D5, D6);   // RX, TX
ESP8266WebServer sunucu(80);

int ileri = 0, donus = 0;
unsigned long sonTelefonMs = 0, sonHatMs = 0, sonMegaMs = 0;
IPAddress surucu;

String bilgiT = "", bilgiS = "", bilgiB = "";
const uint8_t AYAR_SATIR = 7;            // 39 ayar, satırda 6
String bilgiA[AYAR_SATIR];
const uint8_t GUNLUK_SATIR = 30;         // telefona son 30 günlük satırı
String gunluk[GUNLUK_SATIR];
uint8_t gunlukBas = 0, gunlukAdet = 0;
char tampon[80];
uint8_t uzunluk = 0;
bool basladi = false;

// Tek seferlik komutlar Mega onaylayana kadar tekrar gönderilir
int siraNo = 0;
char bekleyen = 0;                       // komut harfi, '=' ise ayar değişikliği
int bekleyenAyar = 0, bekleyenDeger = 0;
unsigned long bekleyenMs = 0;

void hatGonder(const char *s) {
  uint8_t x = 0;
  for (const char *p = s; *p; p++) x ^= *p;
  char son[6];
  snprintf(son, sizeof(son), "*%02X\n", x);
  hat.print('$');
  hat.print(s);
  hat.print(son);
}

void gunlugeEkle(const char *s) {
  uint8_t yer = (gunlukBas + gunlukAdet) % GUNLUK_SATIR;
  if (gunlukAdet == GUNLUK_SATIR) {
    gunlukBas = (gunlukBas + 1) % GUNLUK_SATIR;
    gunlukAdet--;
  }
  gunluk[yer] = s;
  gunlukAdet++;
}

void satirIsle() {
  if (uzunluk < 4 || tampon[uzunluk - 3] != '*') return;
  char hx[3] = {tampon[uzunluk - 2], tampon[uzunluk - 1], 0};
  uint8_t x = 0;
  for (uint8_t i = 0; i < uzunluk - 3; i++) x ^= tampon[i];
  if (strtol(hx, NULL, 16) != x) return;
  tampon[uzunluk - 3] = 0;
  sonMegaMs = millis();
  switch (tampon[0]) {
    case 'T': {
      bilgiT = tampon;
      int onay;                          // 10. alan: Mega'nın son uyguladığı komutun sıra numarası
      if (sscanf(tampon, "T,%*d,%*d,%*d,%*d,%*d,%*d,%*d,%*d,%*d,%d", &onay) == 1 && onay == siraNo) bekleyen = 0;
      break;
    }
    case 'S': bilgiS = tampon; break;
    case 'B': bilgiB = tampon; break;
    case 'A': {
      int i;
      if (sscanf(tampon, "A,%d", &i) == 1 && i >= 0 && i / 6 < AYAR_SATIR) bilgiA[i / 6] = tampon;
      break;
    }
    case 'L': gunlugeEkle(tampon + 2); break;   // "no,metin"
    default: break;
  }
}

void hatOku() {
  while (hat.available()) {
    char c = hat.read();
    if (c == '$') {
      basladi = true;
      uzunluk = 0;
    } else if (basladi && c == '\n') {
      basladi = false;
      satirIsle();
    } else if (basladi && uzunluk < sizeof(tampon) - 1) {
      tampon[uzunluk++] = c;
    } else {
      basladi = false;
    }
  }
}

void jsonMetin(String &j, const String &s) {
  j += '"';
  for (unsigned i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '"' || c == '\\') j += '\\';
    if (c >= 32) j += c;
  }
  j += '"';
}

void durumYolla(int kod) {
  String j;
  j.reserve(2600);
  j += "{\"t\":";
  jsonMetin(j, bilgiT);
  j += ",\"s\":";
  jsonMetin(j, bilgiS);
  j += ",\"b\":";
  jsonMetin(j, bilgiB);
  j += ",\"a\":[";
  for (uint8_t i = 0; i < AYAR_SATIR; i++) {
    if (i) j += ',';
    jsonMetin(j, bilgiA[i]);
  }
  j += "],\"g\":[";
  for (uint8_t i = 0; i < gunlukAdet; i++) {
    if (i) j += ',';
    jsonMetin(j, gunluk[(gunlukBas + i) % GUNLUK_SATIR]);
  }
  j += "],\"yas\":";
  j += String(sonMegaMs ? millis() - sonMegaMs : 99999UL);
  j += ",\"bekliyor\":";
  j += String(bekleyen ? 1 : 0);
  j += '}';
  sunucu.sendHeader("Cache-Control", "no-store");
  sunucu.send(kod, "application/json", j);
}

// Sürücü kilidi: başka bir telefon sürüyorsa izin verme
bool surebilir() {
  IPAddress ip = sunucu.client().remoteIP();
  if (ip != surucu && millis() - sonTelefonMs < KONTROL_KILIDI_MS && sonTelefonMs != 0) return false;
  surucu = ip;
  return true;
}

void surusIstegi() {          // /v?i=ileri&d=donus
  if (!surebilir()) {
    durumYolla(409);
    return;
  }
  ileri = constrain(sunucu.arg("i").toInt(), -100, 100);
  donus = constrain(sunucu.arg("d").toInt(), -100, 100);
  sonTelefonMs = millis();
  durumYolla(200);
}

void komutIstegi() {          // /k?c=harf
  String c = sunucu.arg("c");
  if (!surebilir() || bekleyen || c.length() != 1 || !strchr("GRBYATNMZEFOQPKX", c[0])) {
    durumYolla(409);
    return;
  }
  sonTelefonMs = millis();
  ileri = donus = 0;
  siraNo = siraNo % 999 + 1;
  bekleyen = c[0];
  bekleyenMs = millis();
  durumYolla(200);
}

void ayarIstegi() {           // /a?n=ayar&v=deger
  int n = sunucu.arg("n").toInt(), v = sunucu.arg("v").toInt();
  if (!surebilir() || bekleyen || sunucu.arg("v").length() == 0 || n < 0 || n >= AYAR_SATIR * 6 || abs(v) > 9999) {
    durumYolla(409);
    return;
  }
  sonTelefonMs = millis();
  ileri = donus = 0;
  siraNo = siraNo % 999 + 1;
  bekleyen = '=';
  bekleyenAyar = n;
  bekleyenDeger = v;
  bekleyenMs = millis();
  durumYolla(200);
}

// DURDUR: sürücü kilidi yok, bağlı her telefon durdurabilir. Bekleyen komutun önüne geçer.
void durIstegi() {
  if (bekleyen != 'D') {
    siraNo = siraNo % 999 + 1;
    bekleyen = 'D';
    bekleyenMs = millis();
  }
  ileri = donus = 0;
  sonHatMs = 0;                // sıradaki 100 ms'yi bekleme, hemen gönder
  durumYolla(200);
}

void setup() {
  hat.begin(HAT_BAUD);
  siraNo = random(1, 900);
  WiFi.persistent(false);
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AG_ADI, AG_SIFRE);
  sunucu.on("/", []() { sunucu.send_P(200, "text/html; charset=utf-8", SAYFA); });
  sunucu.on("/v", surusIstegi);
  sunucu.on("/k", komutIstegi);
  sunucu.on("/a", ayarIstegi);
  sunucu.on("/d", durIstegi);
  sunucu.begin();
}

void loop() {
  sunucu.handleClient();
  hatOku();
  if (millis() - sonHatMs < 100) return;
  sonHatMs = millis();

  char s[24];
  bool telefonVar = sonTelefonMs != 0 && millis() - sonTelefonMs < TELEFON_ZAMAN_ASIMI_MS;
  if (bekleyen) {
    if (millis() - bekleyenMs > (bekleyen == 'D' ? 30000UL : 8000UL)) bekleyen = 0;  // Mega cevap vermiyor
    if (bekleyen == '=') snprintf(s, sizeof(s), "A,%d,%d,%d", siraNo, bekleyenAyar, bekleyenDeger);
    else snprintf(s, sizeof(s), "C,%d,%c", siraNo, bekleyen);
    hatGonder(s);
  } else if (telefonVar) {
    snprintf(s, sizeof(s), "V,%d,%d", ileri, donus);
    hatGonder(s);
  }
  // Telefon yoksa hiçbir şey gönderilmez. Telefondan sürerken Mega 0.4 s sonra durur;
  // görev sürüyorsa görev etkilenmez.
}
