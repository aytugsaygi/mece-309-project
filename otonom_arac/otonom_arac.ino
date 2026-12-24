// =====================================================================
//  MECE-309 Otonom Araç - ANA PROGRAM
//
//  Görev: rastgele yerlerdeki 3 kırmızı kutuyu bul, forkliftle al,
//  renkli işaretle belirtilmiş bırakma alanına yan yana bırak.
//  Saha sınırına (bant) ve ortadaki engele çarpma.
//
//  Dosyalar:
//    ayarlar.h       pinler, hızlar, eşikler, kalibrasyon sabitleri
//    otonom_arac.ino durum makinesi (bu dosya)
//    surus.ino       motorlar, enkoder, odometri, düz git / dön
//    jiroskop.ino    MPU6050 ile dönüş açısı
//    harita.ino      alan, kutu ve engel konumları, noktaya gitme
//    sensorler.ino   TCRT5000 çizgi, HC-SR04 engel
//    kamera.ino      HuskyLens okuma, kutu/işaret seçimi
//    forklift.ino    servo
//    haberlesme.ino  D1 mini ile seri hat
//    manuel.ino      telefondan sürüş, haritalama ve görev sırasında müdahale
//    ayar_kayit.ino  telefondan değişen ayarların kalıcı kaydı
//    kalibrasyon.ino testler (telefondan ya da Seri Monitör menüsünden)
//
//  Kart: Arduino Mega 2560
//
//  Gerekli kütüphaneler: HUSKYLENS (DFRobot), Servo, Wire
// =====================================================================
#include <Wire.h>
#include <Servo.h>
#include <EEPROM.h>
#include <setjmp.h>
#include "HUSKYLENS.h"
#include "ayarlar.h"
#include "kayit.h"

// 1: kutu görünüyorsa etrafı taramadan, haritaya bakmadan doğrudan ona git
// 0: önce tam tur atıp harita çıkar (kalibrasyonu bitmiş robot için)
#ifndef GORUNCE_GIT
#define GORUNCE_GIT 1
#endif
const unsigned long KUTU_KAYIP_MS = 800;   // kutu bu kadar süre görünmezse yeniden ara

// ---------------------------- Global durum ----------------------------
HUSKYLENS huskylens;
Servo catal;
int16_t ayar[AYAR_SAYISI];            // telefondan değiştirilen ayarlar (setup içinde yüklenir)
bool ayarKayitli = false;
int catalAci = 70;

Durum durum = BASLANGIC;
int birakilanKutu = 0;
bool kutuTasiniyor = false;
unsigned long gorevBaslangicMs = 0;
unsigned long sonGorulmeMs = 0;
unsigned long sonIsaretYakinMs = 0;
int sonGorulenHata = 0;      // hedef en son görüntünün neresindeydi (+ sağ, - sol)
uint8_t alanHataSayaci = 0, seritDenemesi = 0, alanDuzeltme = 0;
float kesifX[KESIF_HAFIZA], kesifY[KESIF_HAFIZA];
uint8_t kesifAdedi = 0;
int8_t taramaYonu = 1;       // her taramada değişir: hep aynı yöne dönmek açı hatası biriktirir
uint8_t kacisSayaci = 0;     // aynı hedefe giderken üst üste sınıra gelme sayısı
bool gorevBasladi = OTOMATIK_BASLA;
bool duraklatildi = false;   // görev sırasında telefondan durduruldu, kontrol telefonda

// Uzun süren bir hareket telefondan her an kesilebilsin diye: kesme gelince program
// nerede olursa olsun loop() başına döner (bkz. hatIsle)
jmp_buf kesmeNoktasi;
bool kesilebilir = false;
unsigned long sonHareketMs = 0;

// Engelden kaçma tarafı bir süre hatırlanır
unsigned long sonKacinmaMs = 0;
bool sonKacinmaSola = false;

// Enkoder
volatile long solSayac = 0, sagSayac = 0;
volatile int8_t solYon = 1, sagYon = 1;
volatile unsigned long solSonKesme = 0, sagSonKesme = 0;
bool enkSolCalisti = false, enkSagCalisti = false;   // açılıştan beri en az bir sayım geldi mi
bool enkoderYok = !ENKODER_VAR;      // true: mesafe süreden tahmin edilir (enkoder sayım vermezse kendiliğinden)
unsigned long enkBosMs = 0;          // motorlar çalıştığı halde sayım gelmeyen toplam süre

// Odometri (başlangıç noktası = 0,0; başlangıç yönü = 0 rad; sola dönüş +)
float odoX = 0, odoY = 0, odoTeta = 0;
float odoYol = 0;            // toplam yol (ileri +, geri -)
float odoDonus = 0;          // toplam dönüş (sarmalanmamış, radyan)
long oncekiSol = 0, oncekiSag = 0;
unsigned long oncekiOdoMs = 0;
float donPay = 0;            // dönüşte frenin kaydırdığı açı (kendiliğinden öğrenilir)
int solKomut = 0, sagKomut = 0;

// Jiroskop
bool jiroHazir = false;
float jiroSifir = 0, jiroSonHiz = 0;
unsigned long jiroSonUs = 0;
uint8_t jiroHata = 0;

// Harita
bool alanBiliniyor = false;          // kart en az bir kez görüldü
float alanX = 0, alanY = 0;          // kartın yaklaşık yeri
bool kartKarsida = false;            // kartın karşısına geçildi
bool alanHizali = false;             // ön çizgiye hizalanıldı, aşağıdakiler kesin
float alanOnX = 0, alanOnY = 0;      // alanın ön çizgisinin ortası
float alanTeta = 0;                  // alana dik bakış yönü
HaritaKutu haritaKutu[HARITA_KUTU];
uint8_t haritaKutuAdedi = 0;
bool engelUcVar[2] = {false, false};
float engelX[2] = {0, 0}, engelY[2] = {0, 0};
uint8_t engelUcSayi[2] = {0, 0};     // kaç kez ölçüldü
float cisimX[CISIM_HAFIZA], cisimY[CISIM_HAFIZA];   // ultrasoniğin gördüğü cisimler
unsigned long cisimMs[CISIM_HAFIZA] = {0};
float payCarpan = 1;                 // dar yerde yol bulunamazsa güvenlik payı küçültülür
uint8_t cisimSira = 0;
bool hedefSecili = false;            // peşinde olduğumuz kutu: yolda hedef değiştirmeyelim
float hedefX = 0, hedefY = 0;
uint8_t ucAramaSayisi = 0;
bool ucHicGoruldu = false;           // silindir kullanılmıyorsa onları boşuna aramayalım
bool ilkTaramaYapildi = false;
uint8_t ucUyumsuz = 0;
uint8_t engelIcindeyiz = 0;
bool haritaKayitli = false;          // EEPROM'da geçerli bir kayıt var

// Telefon
unsigned long sonManuelMs = 0, sonTelemetriMs = 0, sonKameraDenemeMs = 0;
uint8_t telemetriSira = 0, haritaSira = 0, ayarSira = 0;
int sonSiraNo = -1;

// Sensör önbellekleri
int irZeminSol = 0, irZeminSag = 0, irZeminArka = 0;
int usArkaCm = 999;
bool irArkaVar = ARKA_SENSOR_VAR;     // açılışta bağlı olmadığı anlaşılırsa kapanır
unsigned long usArkaMs = 0;
bool sonCizgiSol = false, sonCizgiSag = false;
int usSolCm = 999, usSagCm = 999;
unsigned long usSonOlcumMs = 0;
bool usSiradakiSol = true;

// Kamera
const uint8_t MAKS_KUTU = 6;
Blok kutular[MAKS_KUTU];
uint8_t kutuAdedi = 0;
Blok isaret;
Blok engelBlok;              // engel şeridi (görüntüdeki en büyüğü)
Blok ucBlok;                 // son görülen sarı silindir (kalibrasyon için)
Blok hedef;                  // en son seçilen kutu veya işaret
unsigned long sonKameraMs = 0;
bool kameraEngelKullan = true;
bool arkaCizgiYoksay = false;  // true: alanın içinden geri çıkarken ön çizgide durma

// ---------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  pinMode(PIN_DURUM_LED, OUTPUT);
  ayarYukle();
  catalAci = FORK_UST_DERECE;

  motorBaslat();
  enkoderBaslat();
  sensorBaslat();
  catalBaslat();
  hatBaslat();

  Wire.begin();
  Wire.setWireTimeout(25000, true);   // kablo parazitinde program kilitlenmesin
  int deneme = 0;
  while (!huskylens.begin(Wire)) {
    Serial.println(F("HuskyLens bekleniyor (I2C modunu ve kablolari kontrol edin)"));
    digitalWrite(PIN_DURUM_LED, !digitalRead(PIN_DURUM_LED));
    delay(300);
    if (!OTOMATIK_BASLA && ++deneme > 10) break;    // kamerasız da açılsın, telefondan bakılabilsin
  }
  huskylens.writeAlgorithm(HUSKY_MOD);
  digitalWrite(PIN_DURUM_LED, LOW);

  delay(500);        // robot yerinde dursun: zemin ve jiroskop ölçülecek
  irKalibre();
  jiroBaslat();
  haritaKaydiniAra();

  if (OTOMATIK_BASLA) {
    gorevBaslangicMs = millis();
    durumDegistir(KUTU_ARA);
  } else {
    kalibrasyonYardim();
  }
}

void loop() {
  if (setjmp(kesmeNoktasi) != 0) return;   // telefon hareketi kesti, motorlar zaten durdu
  if (gorevBasladi && !duraklatildi) {
    kesilebilir = true;
    hatIsle();
    gorevAdimi();
    kesilebilir = false;
  } else {
    manuelDongusu();
  }
}

bool sureDoldu() {
  return gorevBasladi && millis() - gorevBaslangicMs > GOREV_SURESI_MS;
}

void gorevAdimi() {
  odometriGuncelle();
  if (durum != BITTI && sureDoldu()) durumDegistir(BITTI);

  switch (durum) {
    case KUTU_ARA:      kutuAraDurumu();      break;
    case KUTUYA_YAKLAS: kutuyaYaklasDurumu(); break;
    case KUTU_AL:       kutuAlDurumu();       break;
    case ALAN_ARA:      alanAraDurumu();      break;
    case ALANA_YAKLAS:  alanaYaklasDurumu();  break;
    case ALAN_HIZALAN:  alanHizalanDurumu();  break;
    case KUTU_BIRAK:    kutuBirakDurumu();    break;
    case BITTI:         bittiDurumu();        break;
    default: break;
  }
}

// ---------------------------------------------------------------------
void durumDegistir(Durum yeni) {
  durum = yeni;
  sonGorulmeMs = millis();
  Serial.print(F("[DURUM] "));
  Serial.print((millis() - gorevBaslangicMs) / 1000.0, 1);
  Serial.print(F(" s -> "));
  Serial.println(durumAdi(yeni));
}

const __FlashStringHelper* durumAdi(Durum d) {
  switch (d) {
    case KUTU_ARA:      return F("KUTU_ARA");
    case KUTUYA_YAKLAS: return F("KUTUYA_YAKLAS");
    case KUTU_AL:       return F("KUTU_AL");
    case ALAN_ARA:      return F("ALAN_ARA");
    case ALANA_YAKLAS:  return F("ALANA_YAKLAS");
    case ALAN_HIZALAN:  return F("ALAN_HIZALAN");
    case KUTU_BIRAK:    return F("KUTU_BIRAK");
    case BITTI:         return F("BITTI");
    default:            return F("BASLANGIC");
  }
}

// ------------------------- KUTU_ARA ----------------------------------
// Haritada kutu varsa önce ona git. Yoksa yerinde adım adım dönerek ara,
// tam turda bulamazsa ileri keşfe çık.
void kutuAraDurumu() {
  catalIndir();   // boşken çatal hep aşağıda, kutuya hazır
  hedefSecili = false;
  // Açılışta etrafa bir kez bak: kutular, kart ve engel haritaya girsin. Kutu zaten önümüzdeyse,
  // harita telefondan geldiyse ya da konum takibi zayıfsa (sensör yok) bunu atla.
  if (!ilkTaramaYapildi) {
    ilkTaramaYapildi = true;
    if (GORUNCE_GIT == 0 && haritaKutuAdedi == 0 && konumGuvenilir()) etrafiHaritala(360);
  }
  // Kutu önümüzdeyse haritaya bakmadan ona git
  bekle(TARAMA_BEKLEME_MS);
  if (hedefGoruluyor(true)) {
    durumDegistir(KUTUYA_YAKLAS);
    return;
  }
  int i = siradakiHaritaKutusu();
  if (i >= 0) {
    float kx = haritaKutu[i].x, ky = haritaKutu[i].y;
    haritaKutu[i].bakildi = true;        // bulunamazsa bir daha gelme (görülürse yeniden eklenir)
    kutununOnuneGit(kx, ky);
    yoneDon(atan2(ky - odoY, kx - odoX), HIZ_DONUS);
    hedefSecili = true;
    hedefX = kx;
    hedefY = ky;
    if (cevreyeBak(true, 60)) {
      durumDegistir(KUTUYA_YAKLAS);
      return;
    }
    hedefSecili = false;                 // harita yanılmış olabilir: başka kutu görünüyorsa ona da razıyız
  }
  if (tara(true, 360 - TARAMA_ADIM_DERECE, taramaYonu = -taramaYonu)) {
    durumDegistir(KUTUYA_YAKLAS);
    return;
  }
  kesifYap();
}

// Dönüş ve mesafe ölçülebiliyor mu? Değilse harita kısa sürede işe yaramaz hâle gelir.
bool konumGuvenilir() {
  return jiroHazir || !enkoderYok;
}

// Haritadaki bakılmamış kutulardan en yakını (yoksa -1)
int siradakiHaritaKutusu() {
  int enIyi = -1;
  float enYakin = 1e9;
  for (uint8_t i = 0; i < haritaKutuAdedi; i++) {
    if (haritaKutu[i].bakildi) continue;
    float d = yolUzunlugu(haritaKutu[i].x, haritaKutu[i].y);
    if (d < enYakin) {
      enYakin = d;
      enIyi = i;
    }
  }
  return enIyi;
}

// ------------------------- KUTUYA_YAKLAS -----------------------------
// Kutuyu görüntünün ortasında tutarak yaklaş.
void kutuyaYaklasDurumu() {
  kameraGuncelle();
  if (!enIyiKutuBul(hedef)) {
    dur();
    if (millis() - sonGorulmeMs > KUTU_KAYIP_MS) {
      // Aramaya kutunun kaybolduğu taraftan başla (kutuAraDurumu yönü bir kez çevirir)
      taramaYonu = sonGorulenHata > 0 ? 1 : -1;
      Serial.println(F("Kutu gorunmuyor, yeniden aranacak"));
      durumDegistir(KUTU_ARA);
    }
    return;
  }
  sonGorulmeMs = millis();
  int hata = hedef.x - KAMERA_ORTA_X;
  sonGorulenHata = hata;

  // Kutuyla aramızda bilinen engel varsa üstüne gitme, etrafından dolaş
  if (hedef.w < KUTU_US_KAPAT_GENISLIK && engelBiliniyor()) {
    float kx, ky;
    blokKonumu(hedef, KUTU_MESAFE_K, kx, ky);
    if (parcaEngel(odoX, odoY, kx, ky) < 150 && noktaEngel(kx, ky) > 100) {
      fren();
      kutununOnuneGit(kx, ky);
      yoneDon(atan2(ky - odoY, kx - odoX), HIZ_DONUS);
      sonGorulmeMs = millis();
      if (++kacisSayaci >= 4) {
        kacisSayaci = 0;
        kesifYap();
      }
      hedefSecili = true;
      hedefX = kx;
      hedefY = ky;
      if (!cevreyeBak(true, 45)) durumDegistir(KUTU_ARA);
      return;
    }
  }

  if (hedef.w >= KUTU_YAKIN_GENISLIK) {
    dur();
    kacisSayaci = 0;
    durumDegistir(KUTU_AL);
    return;
  }

  bool yakin = hedef.w >= KUTU_US_KAPAT_GENISLIK;
  // Kutu yakındayken çizgiyi yoksay: kutu sınırın dibindeyse teker çizgiye değebilir (serbest)
  if (!yakin && cizgiVarMi()) {
    cizgidenKac();
    // Üst üste sınıra geliyorsak hedef sahanın dışındadır: başka yerden ara
    if (++kacisSayaci >= 2) {
      kacisSayaci = 0;
      kesifYap();
    }
    durumDegistir(KUTU_ARA);
    return;
  }
  // Kutu görüntüde engelden daha aşağıdaysa bize daha yakındır: kameradaki engel yolumuzu kesmiyor
  kameraEngelKullan = !(engelBlok.var && hedef.y + hedef.h / 2 > engelBlok.y + engelBlok.h / 2);
  bool engelli = !yakin && engelVarMi();
  kameraEngelKullan = true;
  // Kutu yakındayken ultrasonik kutunun kendisini görür, yoksay
  if (engelli) {
    float kx, ky;
    blokKonumu(hedef, KUTU_MESAFE_K, kx, ky);
    engeliIsle();
    if (++kacisSayaci >= 4) {          // bu kutuya yol bulamıyoruz, sonra deneriz
      kacisSayaci = 0;
      haritadanKutuSil(kx, ky);
      kesifYap();
    } else {
      haritayaKutuEkle(kx, ky);
    }
    durumDegistir(KUTU_ARA);
    return;
  }

  int taban = (hedef.w < KUTU_YAKIN_GENISLIK / 2) ? HIZ_NORMAL : HIZ_YAVAS;
  if (abs(hata) > 70) taban = 0;   // hedef çok yandaysa önce yerinde dön
  int fark = constrain((int)(hata * KP_HIZALAMA), -40, 40);
  motorlar(taban + fark, taban - fark);
}

// ------------------------- KUTU_AL -----------------------------------
void kutuAlDurumu() {
  // 1) İnce hizalama: kutu tam ortada olsun ki çatal 60 mm'lik kanala girsin
  unsigned long bas = millis();
  while (millis() - bas < 1500) {
    kameraGuncelle();
    Blok b;
    if (!enIyiKutuBul(b)) break;
    int hata = b.x - KAMERA_ORTA_X;
    if (abs(hata) <= HIZALAMA_TOLERANS_PX) break;
    int h = hata > 0 ? HIZ_INCE : -HIZ_INCE;
    motorlar(h, -h);
    bekle(40);
    fren();
  }
  dur();

  // 2) Çatal aşağı, körlemesine ileri, kaldır
  catalIndir();
  git(SON_ITIS_MM, HIZ_YAVAS, false, false);
  catalKaldir();

  // 3) Geri çekil. Kutu çatalda olsaydı görüntüde aynı büyüklükte kalırdı;
  //    küçüldüyse yerde kalmıştır, tekrar dene.
  int once = enGenisKutu();
  git(-ALMA_SONRASI_GERI_MM, HIZ_YAVAS, false, false);
  bekle(TARAMA_BEKLEME_MS);
  int sonra = enGenisKutu();
  if (ALMA_KONTROL && once > 0 && sonra > 0 && sonra < once * 3 / 4) {
    Serial.println(F("Kutu alinamadi, tekrar deneniyor"));
    catalIndir();
    durumDegistir(KUTU_ARA);
    return;
  }

  haritadanKutuSil(odoX + 330 * cos(odoTeta), odoY + 330 * sin(odoTeta));
  tasimaAyarla(true);       // kutunun çatalda olduğu doğrulanmadan "taşıyor" denmez
  durumDegistir(ALAN_ARA);
}

void tasimaAyarla(bool tasiyor) {
  kutuTasiniyor = tasiyor;
  digitalWrite(PIN_DURUM_LED, tasiyor ? HIGH : LOW);
}

// Görüntünün ortasındaki en geniş kırmızı (piksel), yoksa 0
int enGenisKutu() {
  int w = 0;
  for (uint8_t k = 0; k < 5; k++) {          // kamera bazen bir kareyi kaçırır: 5 kareye bak
    if (kameraGuncelle()) {
      for (uint8_t i = 0; i < kutuAdedi; i++) {
        if (abs(kutular[i].x - KAMERA_ORTA_X) < 60) w = max(w, (int)kutular[i].w);
      }
    }
    bekle(30);
  }
  return w;
}

// ------------------------- ALAN_ARA ----------------------------------
// Alanın yeri bilinmiyorsa kartı ara. Biliniyorsa bu kutunun şeridinin
// karşısına geç ve alana dik dur.
void alanAraDurumu() {
  if (alanHizali) {
    float serit = birakmaSeridi();
    if (!noktayaGit(alanOnX - ALAN_BEKLEME_MM * cos(alanTeta) - serit * sin(alanTeta),
                    alanOnY - ALAN_BEKLEME_MM * sin(alanTeta) + serit * cos(alanTeta))) {
      alanBasarisiz();
      return;
    }
    yoneDon(alanTeta, HIZ_DONUS);
    // Odometri kaymışsa kart burada beklenen yerde değildir: konumu karta göre düzelt
    if (cevreyeBak(false, 60)) {
      float ox = odoX, oy = odoY;
      if (karttanKonumBul() && sq(odoX - ox) + sq(odoY - oy) > 100.0 * 100.0 && ++alanDuzeltme <= 2) return;
    }
    alanDuzeltme = 0;
    yoneDon(alanTeta, HIZ_DONUS);
    float hata;
    if (seritHatasi(serit, hata)) {        // kart görünmüyorsa odometriye güven
      yanalDuzelt(serit - hata);
      if (fabs(hata) > 60) yanaKay(hata);  // küçük sapmaları seritteIlerle kendisi düzeltir
    }
    durumDegistir(ALANA_YAKLAS);
    return;
  }
  if (alanBiliniyor) {
    // Kartla aramızda engel varsa önce yolun açıldığı noktaya geç
    if (engelBiliniyor() && parcaEngel(odoX, odoY, alanX, alanY) < engelPayi() * 0.7) {
      float ux, uy;
      araNoktaBul(alanX, alanY, ux, uy);
      noktayaGit(ux, uy);
    }
    yoneDon(atan2(alanY - odoY, alanX - odoX), HIZ_DONUS);
    if (cevreyeBak(false, 60)) {
      durumDegistir(ALANA_YAKLAS);
      return;
    }
  }
  if (tara(false, 360 - TARAMA_ADIM_DERECE, taramaYonu = -taramaYonu)) {
    durumDegistir(ALANA_YAKLAS);
    return;
  }
  kesifYap();
}

// Bırakılacak kutunun, alanın ortasından yana uzaklığı (sola +)
float birakmaSeridi() {
  return -BIRAKMA_SIRASI[min(birakilanKutu, KUTU_SAYISI - 1)] * (float)BIRAKMA_ARALIK_MM;
}

// Alana dik bakarken robotun şeritten ne kadar saptığını karttan ölçer.
// hata > 0: robot bu kadar sola kaymalı. Kart görünmüyorsa false.
bool seritHatasi(float serit, float &hata) {
  bekle(TARAMA_BEKLEME_MS);
  float toplam = 0;
  int adet = 0;
  for (int i = 0; i < 6; i++) {
    if (kameraGuncelle() && isaret.var) {
      float aci = -(isaret.x - KAMERA_ORTA_X) * KAMERA_DERECE_PIKSEL * DEG_TO_RAD + aciNormalize(odoTeta - alanTeta);
      toplam += tan(aci);
      adet++;
    }
    bekle(30);
  }
  if (adet < 3) return false;
  float cizgiyeMesafe = (alanOnX - odoX) * cos(alanTeta) + (alanOnY - odoY) * sin(alanTeta);
  float derinlik = cizgiyeMesafe + ALAN_DERINLIK_MM - KAMERA_ONDE_MM;
  hata = derinlik * toplam / adet + serit;   // kartın solda görünen uzaklığı + şeridin yeri
  return true;
}

// Robotun alan ortasına göre yana uzaklığı (sola +)
float yanKonum() {
  return -(odoX - alanOnX) * sin(alanTeta) + (odoY - alanOnY) * cos(alanTeta);
}

// Ölçülen yana uzaklığa göre odometriyi düzelt
void yanalDuzelt(float yan) {
  float fark = yan - yanKonum();
  odoX -= fark * sin(alanTeta);
  odoY += fark * cos(alanTeta);
}

// Şeridi izleyerek çizgiye kadar ilerle: yana sapma varsa yol boyunca kapatır
bool seritteIlerle(float serit, int enFazla) {
  odometriGuncelle();
  float basYol = odoYol;
  unsigned long bas = millis();
  while (odoYol - basYol < enFazla && millis() - bas < 8000) {
    if (cizgiVarMi()) {
      fren();
      return true;
    }
    float sapma = yanKonum() - serit;
    float hedefTeta = alanTeta - constrain(sapma * 0.008, -0.35, 0.35);
    int duz = constrain((int)(aciNormalize(hedefTeta - odoTeta) * KP_DUZ), -25, 25);
    motorlar(HIZ_YAVAS - duz, HIZ_YAVAS + duz);
    bekle(5);
  }
  fren();
  return false;
}

// Alana dik duran robotu yana kaydır (mm > 0 sola)
void yanaKay(float mm) {
  yoneDon(alanTeta + (mm > 0 ? HALF_PI : -HALF_PI), HIZ_DONUS);
  git((int)fabs(mm), HIZ_YAVAS, true, false);
  yoneDon(alanTeta, HIZ_DONUS);
}

// ------------------------- ALANA_YAKLAS ------------------------------
void alanaYaklasDurumu() {
  if (alanHizali) {
    // Şeritte dik duruyoruz: çizgiye kadar dümdüz git
    if (seritteIlerle(birakmaSeridi(), ALAN_BEKLEME_MM + 250)) {
      durumDegistir(ALAN_HIZALAN);
    } else {
      alanBasarisiz();
    }
    return;
  }

  kameraGuncelle();
  bool gorunuyor = isaret.var;
  if (gorunuyor && isaret.w >= ISARET_YAKIN_GENISLIK) sonIsaretYakinMs = millis();
  bool alanYakin = sonIsaretYakinMs != 0 && (millis() - sonIsaretYakinMs) < 1500;

  if (cizgiVarMi()) {
    if (alanYakin) {           // kart yakındayken görülen çizgi = bırakma alanının çizgisi
      fren();
      durumDegistir(ALAN_HIZALAN);
    } else {                   // kart uzaktayken görülen çizgi = saha sınırı
      cizgidenKac();
      if (++kacisSayaci >= 2) {
        kacisSayaci = 0;
        kesifYap();
      }
      durumDegistir(ALAN_ARA);
    }
    return;
  }

  // Alana girmeden önce kartın karşısına geç: çapraz gelirsek yan kenara ya da köşeye denk geliriz
  if (gorunuyor && !kartKarsida && isaret.h > 0 && ISARET_YUKSEK_K / isaret.h < KART_KARSI_MM) {
    fren();
    kartinKarsisinaGec();
    kartKarsida = true;
    durumDegistir(ALAN_ARA);
    return;
  }

  if (!gorunuyor) {
    if (alanYakin) {           // kart çok yakınken görüş alanından çıkabilir, düz devam
      motorlar(HIZ_INCE, HIZ_INCE);
      return;
    }
    dur();
    if (millis() - sonGorulmeMs > HEDEF_KAYIP_MS) durumDegistir(ALAN_ARA);
    return;
  }
  sonGorulmeMs = millis();

  if (!alanYakin && engelVarMi()) {
    engeliIsle();
    // Kartın önüne planlı yoldan git
    float d = sqrt(sq(alanX - odoX) + sq(alanY - odoY));
    float oran = max((float)0.0, d - 1000) / max((float)1.0, d);
    if (!noktayaGit(odoX + (alanX - odoX) * oran, odoY + (alanY - odoY) * oran)) kesifYap();
    durumDegistir(ALAN_ARA);
    return;
  }

  if (!alanYakin && engelBiliniyor() && parcaEngel(odoX, odoY, alanX, alanY) < 160) {
    fren();
    durumDegistir(ALAN_ARA);
    return;
  }

  int hata = isaret.x - KAMERA_ORTA_X;
  sonGorulenHata = hata;
  int taban = alanYakin ? HIZ_YAVAS : HIZ_NORMAL;
  if (abs(hata) > 70) taban = 0;
  int fark = constrain((int)(hata * KP_HIZALAMA), -40, 40);
  motorlar(taban + fark, taban - fark);
}

// Alana varılamadı: geri çekil, yeniden dene. Üç kez olursa haritadaki yer yanlıştır.
void alanBasarisiz() {
  git(-250, HIZ_YAVAS, false, false);
  // Haritayı atma: kartı bul, konumu karta göre düzelt. Harita atılırsa robot alanın ortasına
  // gelip bırakılmış kutulara çarpabilir.
  if (++alanHataSayaci < 6) {
    if (tara(false, 360 - TARAMA_ADIM_DERECE, taramaYonu = -taramaYonu)) karttanKonumBul();
    else kesifYap();
  } else {
    alanHataSayaci = 0;
    alanHizali = false;
    Serial.println(F("Alanin yeri kayboldu, yeniden aranacak"));
  }
  durumDegistir(ALAN_ARA);
}

// ------------------------- ALAN_HIZALAN ------------------------------
void alanHizalanDurumu() {
  sonIsaretYakinMs = 0;

  if (!alanHizali) {           // ilk geliş: alanın yerini ve yönünü öğren
    if (cizgiyeHizalan()) alaniBul();
    kartKarsida = false;
    git(-250, HIZ_YAVAS, false, false);
    durumDegistir(ALAN_ARA);
    return;
  }

  if (!cizgiyeHizalan() || !cizgiDogruMu()) {
    alanBasarisiz();
    return;
  }
  odoTeta = alanTeta;          // çizgiye dik duruyoruz: biriken açı hatasını sıfırla
  float serit = birakmaSeridi();
  float hata;
  // Çizgideyiz: derinlik konumunu da sıfırla
  float cizgiHata = (alanOnX - odoX) * cos(alanTeta) + (alanOnY - odoY) * sin(alanTeta) - CIZGI_ONDE_MM;
  odoX += cizgiHata * cos(alanTeta);
  odoY += cizgiHata * sin(alanTeta);
  bool olculdu = seritHatasi(serit, hata);
  if (olculdu) yanalDuzelt(serit - hata);
  if (olculdu && fabs(hata) > SERIT_TOLERANS_MM && seritDenemesi < 3) {
    seritDenemesi++;
    git(-ALAN_BEKLEME_MM, HIZ_YAVAS, false, false);
    durumDegistir(ALANA_YAKLAS);
    return;
  }
  seritDenemesi = 0;
  alanHataSayaci = 0;
  durumDegistir(KUTU_BIRAK);
}

// Hizalandığımız çizgi gerçekten alanın ön kenarı mı? Kart görünüyorsa ona göre (odometri
// kaymış olsa da doğru), görünmüyorsa odometri açısına göre karar verilir.
bool cizgiDogruMu() {
  float sapma = fabs(aciNormalize(odoTeta - alanTeta));
  float kx, ky, oran;
  if (!kartOlc(kx, ky, oran)) return sapma < 15 * DEG_TO_RAD;
  float ileri = (kx - odoX) * cos(odoTeta) + (ky - odoY) * sin(odoTeta) - CIZGI_ONDE_MM;
  float yan = -(kx - odoX) * sin(odoTeta) + (ky - odoY) * cos(odoTeta);
  float bakis = atan2(ky - odoY, kx - odoX);
  return sapma < 50 * DEG_TO_RAD && fabs(ileri - ALAN_DERINLIK_MM) < 130 &&
         fabs(yan) < ALAN_YARI_GENISLIK_MM + 80 && fabs(oran - cos(bakis - odoTeta)) < 0.2;
}

// Çizgiye dik hizalan. Her teker kendi sensörüne göre ayrı hareket eder. Bant geniş olduğu için
// "iki sensör de bantta" demek yetmez (robot 20 dereceye kadar eğik kalabilir): bandın ön
// kenarından geri çıkıp tekrar girerek iki sensörü de aynı kenara getirir.
bool cizgiyeHizalan() {
  if (!kenaraGel(true, 4000)) return false;
  for (int i = 0; i < 2; i++) {
    if (!kenaraGel(false, 2500)) return false;
    if (!kenaraGel(true, 2500)) return false;
  }
  return true;
}

// ileri = true: iki sensör de banda girene kadar ileri; false: ikisi de çıkana kadar geri
bool kenaraGel(bool ileri, unsigned long sure) {
  unsigned long bas = millis();
  int h = ileri ? HIZ_INCE : -HIZ_INCE;
  bool tamam = false;
  while (millis() - bas < sure) {
    bool solTamam = solCizgide() == ileri;
    bool sagTamam = sagCizgide() == ileri;
    if (solTamam && sagTamam) {
      tamam = true;
      break;
    }
    motorlar(solTamam ? 0 : h, sagTamam ? 0 : h);
    bekle(2);
  }
  fren();
  return tamam;
}

// ------------------------- KUTU_BIRAK --------------------------------
void kutuBirakDurumu() {
  if (BIRAKMA_ILERI_EK_MM > 0) git(BIRAKMA_ILERI_EK_MM, HIZ_INCE, false, false);
  catalIndir();
  tasimaAyarla(false);      // burada kesilirse kutu bırakılmış sayılsın
  birakilanKutu++;
  bekle(200);
  git(-BIRAKMA_SONRASI_GERI_MM, HIZ_YAVAS, false, false);

  Serial.print(F("Birakilan kutu: "));
  Serial.println(birakilanKutu);

  if (birakilanKutu >= KUTU_SAYISI) {
    durumDegistir(BITTI);
  } else {
    don(180, HIZ_DONUS);   // alana sırtını dön, yeni kutu ara
    durumDegistir(KUTU_ARA);
  }
}

// ------------------------- BITTI -------------------------------------
void bittiDurumu() {
  dur();
  gorevBasladi = false;        // kontrol telefona geçer, istenirse yeni görev başlatılır
  duraklatildi = false;
  digitalWrite(PIN_DURUM_LED, LOW);
}

// ------------------------- Yardımcı davranışlar ----------------------

// Adım adım dönerek hedef ara. kutuAraniyor: true = kırmızı kutu, false = alan işareti.
// yon: +1 sola, -1 sağa. Bulursa true döner ve 'hedef' doldurulur.
bool tara(bool kutuAraniyor, int toplamDerece, int yon) {
  for (int donulen = 0; donulen <= toplamDerece; donulen += TARAMA_ADIM_DERECE) {
    if (donulen > 0) don(yon * TARAMA_ADIM_DERECE, HIZ_TARAMA);
    bekle(TARAMA_BEKLEME_MS);
    if (hedefGoruluyor(kutuAraniyor)) return true;
    if (sureDoldu()) return false;
  }
  return false;
}

// Dönerek etrafa bak: görülen kutular, kart ve engel uçları haritaya girer
void etrafiHaritala(int derece) {
  for (int d = 0; d < derece; d += TARAMA_ADIM_DERECE) {
    bekle(TARAMA_BEKLEME_MS);
    for (uint8_t i = 0; i < 3; i++) {
      kameraGuncelle();
      bekle(20);
    }
    don(TARAMA_ADIM_DERECE, HIZ_TARAMA);
  }
}

// Önce karşıya, görünmüyorsa iki yana 'aci' derece bak
bool cevreyeBak(bool kutuAraniyor, int aci) {
  bekle(TARAMA_BEKLEME_MS);
  if (hedefGoruluyor(kutuAraniyor)) return true;
  taramaYonu = -taramaYonu;
  don(-taramaYonu * aci, HIZ_TARAMA);
  return tara(kutuAraniyor, 2 * aci, taramaYonu);
}

bool hedefGoruluyor(bool kutuAraniyor) {
  for (uint8_t i = 0; i < 4; i++) {        // kamera bazen bir kareyi kaçırır
    if (i > 0) bekle(35);
    if (!kameraGuncelle()) continue;
    if (kutuAraniyor) {
      if (enIyiKutuBul(hedef)) return true;
    } else if (isaret.var) {
      hedef = isaret;
      return true;
    }
  }
  return false;
}

// Hiçbir şey görünmüyorsa, daha önce bakılmamış bir yere planlı yoldan git. Bakılan yerler
// ve gidilemeyen noktalar hatırlanır; çevredeki adaylardan bunlara en uzak düşeni seçilir.
void kesifYap() {
  odometriGuncelle();
  kesifNoktasiEkle(odoX, odoY);
  float enIyi = -1, hx = odoX, hy = odoY;
  float gerek = kutuTasiniyor ? DONUS_YARICAP_DOLU_MM - 40 : DONUS_YARICAP_MM;
  for (uint8_t i = 0; i < 36; i++) {
    float t = odoTeta + (i % 12) * 30 * DEG_TO_RAD;
    float u = i < 12 ? KESIF_ILERI_MM : i < 24 ? KESIF_ILERI_MM * 0.6 : KESIF_ILERI_MM * 1.6;
    float x = odoX + u * cos(t), y = odoY + u * sin(t);
    if (noktaEngel(x, y) < gerek || alandaMi(x, y)) continue;
    float enYakin = 1e9;
    for (uint8_t k = 0; k < kesifAdedi; k++) {
      enYakin = min(enYakin, sqrt(sq(kesifX[k] - x) + sq(kesifY[k] - y)));
    }
    for (uint8_t k = 0; k < CISIM_HAFIZA; k++) {       // az önce çizgi ya da cisim gördüğümüz yere gitme
      if (cisimMs[k] == 0 || millis() - cisimMs[k] > CISIM_OMUR_MS) continue;
      enYakin = min(enYakin, (float)1.2 * sqrt(sq(cisimX[k] - x) + sq(cisimY[k] - y)));
    }
    if (parcaEngel(odoX, odoY, x, y) < gerek) enYakin *= 0.75;   // dolaşmak gerekecek
    if (enYakin > enIyi) {
      enIyi = enYakin;
      hx = x;
      hy = y;
    }
  }
  if (enIyi < 0) {                     // sıkıştık: olduğumuz yerden uzaklaşmayı dene
    engeldenKac();
    return;
  }
  if (!noktayaGit(hx, hy)) kesifNoktasiEkle(hx, hy);
}

void kesifNoktasiEkle(float x, float y) {
  if (kesifAdedi == KESIF_HAFIZA) {  // dolduysa en eskisini unut
    for (uint8_t k = 1; k < KESIF_HAFIZA; k++) {
      kesifX[k - 1] = kesifX[k];
      kesifY[k - 1] = kesifY[k];
    }
    kesifAdedi--;
  }
  kesifX[kesifAdedi] = x;
  kesifY[kesifAdedi] = y;
  kesifAdedi++;
}

void cizgidenKac() {
  bool sol = sonCizgiSol, sag = sonCizgiSag;
  dur();
  Serial.print(F("Cizgi goruldu, sol/sag: "));
  Serial.print(sol); Serial.print(F(" ")); Serial.println(sag);
  git(-KACINMA_GERI_MM, HIZ_NORMAL, false, false);
  float aci = 180;
  if (sol && !sag) aci = -135;        // çizgi solda -> sağa dön
  else if (sag && !sol) aci = 135;    // çizgi sağda -> sola dön
  don(aci, HIZ_DONUS);
}

// Engelin yanından dolaş: yana çekil, eski yöne dön, yol açıldıysa ileri geçip engeli arkada bırak.
void engeldenKac() {
  // Gördüğümüz, haritadaki engelse körlemesine dolaşma: geri çekil, yolu planlayan çağıran devam etsin
  if (engelBiliniyor() && noktaEngel(odoX + 280 * cos(odoTeta), odoY + 280 * sin(odoTeta)) < 220) {
    fren();
    git(-(kutuTasiniyor ? KACINMA_GERI_DOLU_MM : KACINMA_GERI_MM), HIZ_NORMAL, false, false);
    return;
  }
  // Az önce de kaçtıysak aynı tarafa devam et: yoksa uzun engelin önünde gidip geliriz.
  // Değilse kamera şeridi görüyorsa görüntüde daha çok boşluk kalan tarafa (çubuğun yakın ucu),
  // görmüyorsa ultrasoniğin daha uzak ölçtüğü tarafa dön.
  bool solaDon;
  if (sonKacinmaMs != 0 && millis() - sonKacinmaMs < KACINMA_TARAF_MS) {
    solaDon = sonKacinmaSola;
  } else if (engelBlok.var && millis() - sonKameraMs < KAMERA_ENGEL_GECERLILIK_MS) {
    int solBosluk = engelBlok.x - engelBlok.w / 2;
    int sagBosluk = 2 * KAMERA_ORTA_X - (engelBlok.x + engelBlok.w / 2);
    solaDon = solBosluk > sagBosluk;
  } else {
    solaDon = usSolCm > usSagCm;
  }
  // Çataldaki kutu dönerken geniş yer tarar: taşırken daha çok geri çekil
  int geri = kutuTasiniyor ? KACINMA_GERI_DOLU_MM : KACINMA_GERI_MM;
  fren();
  git(-geri, HIZ_NORMAL, false, false);
  float eskiYon = odoTeta;

  float sapma = HALF_PI;             // engelden ne kadar yana dönülecek
  unsigned long bas = millis();
  for (int i = 0; i < KACINMA_DENEME && millis() - bas < 20000UL; i++) {
    don(aciNormalize(eskiYon + (solaDon ? sapma : -sapma) - odoTeta) * RAD_TO_DEG, HIZ_DONUS);
    // Yana giderken şerit görüntünün kenarında kalır; sadece ultrasoniğe bak
    kameraEngelKullan = false;
    HareketSonuc s = git(KACINMA_YANA_MM, HIZ_NORMAL, true, true);
    kameraEngelKullan = true;
    if (s == ENGEL) {                // engel eğik duruyor: ondan biraz daha uzağa dön
      git(-geri, HIZ_NORMAL, false, false);
      sapma = min(sapma + 0.45, 2.6);
    } else if (s == CIZGI) {         // bu tarafta saha bitti: öbür tarafı dene
      git(-geri, HIZ_NORMAL, false, false);
      solaDon = !solaDon;
      sapma = HALF_PI;
    }
    don(aciNormalize(eskiYon - odoTeta) * RAD_TO_DEG, HIZ_DONUS);
    bekle(TARAMA_BEKLEME_MS);
    kameraGuncelle();
    if (!yolKapaliMi()) {
      s = git(KACINMA_ILERI_MM, HIZ_NORMAL, true, true);
      if (s == TAMAM) break;
      if (s == CIZGI) {
        cizgidenKac();
        break;
      }
      git(-geri, HIZ_NORMAL, false, false);
    }
    if (sureDoldu()) break;
  }
  sonKacinmaSola = solaDon;
  sonKacinmaMs = millis();
}

// Dururken iki ultrasoniği de taze ölç
bool yolKapaliMi() {
  bekle(35);
  usGuncelle();
  bekle(35);
  return engelVarMi();
}
