// =====================================================================
//  HABERLEŞME: D1 mini ile seri hat (Serial1: D18 TX1, D19 RX1)
//  Satır biçimi: $icerik*HH   (HH = içeriğin XOR sağlaması, onaltılık)
//  Bozulan satırlar sağlama tutmadığı için atılır.
//
//  Robottan telefona giden satırlar (sırayla, her biri en fazla ~58 karakter):
//    T  durum, konum, kutular, çatal, kalan süre
//    B  kameranın gördüğü en büyük 3 nesne
//    S  sensörlerin ham değerleri
//    A  ayarlar (6'şar)
//    L  günlük satırı
// =====================================================================
char hatTampon[48];
uint8_t hatUzunluk = 0;
bool hatBasladi = false;

// Günlük kuyruğu: telefona sırayla gönderilir
const uint8_t GUNLUK_KUYRUK = 6;
char gunlukKuyruk[GUNLUK_KUYRUK][GUNLUK_BOY];
uint8_t gunlukBas = 0, gunlukAdet = 0;
uint16_t gunlukNo = 0;

void hatBaslat() {
  Serial1.begin(HAT_BAUD);
}

void gunluk(const char *s) {
  Serial.println(s);
  uint8_t yer = (gunlukBas + gunlukAdet) % GUNLUK_KUYRUK;
  if (gunlukAdet == GUNLUK_KUYRUK) {   // doluysa en eskisini at
    gunlukBas = (gunlukBas + 1) % GUNLUK_KUYRUK;
    gunlukAdet--;
  }
  strncpy(gunlukKuyruk[yer], s, GUNLUK_BOY - 1);
  gunlukKuyruk[yer][GUNLUK_BOY - 1] = 0;
  for (char *p = gunlukKuyruk[yer]; *p; p++) if (*p == '$' || *p == '*' || *p == '\n') *p = ' ';
  gunlukAdet++;
}

void gunluk(const __FlashStringHelper *s) {
  char b[GUNLUK_BOY];
  strncpy_P(b, (PGM_P)s, GUNLUK_BOY - 1);
  b[GUNLUK_BOY - 1] = 0;
  gunluk(b);
}

uint8_t onaltilik(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  return 255;
}

// Tampon doluysa bekletmez, satırı atlar: sürüş döngüsü yavaşlamasın
bool hatGonder(const char *icerik) {
  uint8_t uzunluk = strlen(icerik);
  if (Serial1.availableForWrite() < uzunluk + 5) return false;
  uint8_t saglama = 0;
  for (uint8_t i = 0; i < uzunluk; i++) saglama ^= icerik[i];
  char son[6];
  snprintf(son, sizeof(son), "*%02X\n", saglama);
  Serial1.print('$');
  Serial1.print(icerik);
  Serial1.print(son);
  return true;
}

// Tam ve sağlaması doğru bir satır geldiyse true, içerik hatTampon'da
bool hatOku() {
  while (Serial1.available()) {
    char c = Serial1.read();
    if (c == '$') {
      hatBasladi = true;
      hatUzunluk = 0;
    } else if (!hatBasladi) {
      continue;
    } else if (c == '\n') {
      hatBasladi = false;
      if (hatUzunluk < 4 || hatTampon[hatUzunluk - 3] != '*') continue;
      uint8_t ust = onaltilik(hatTampon[hatUzunluk - 2]);
      uint8_t alt = onaltilik(hatTampon[hatUzunluk - 1]);
      if (ust > 15 || alt > 15) continue;
      uint8_t saglama = 0;
      for (uint8_t i = 0; i < hatUzunluk - 3; i++) saglama ^= hatTampon[i];
      if (saglama != ust * 16 + alt) continue;
      hatTampon[hatUzunluk - 3] = 0;
      return true;
    } else if (hatUzunluk < sizeof(hatTampon) - 1) {
      hatTampon[hatUzunluk++] = c;
    } else {
      hatBasladi = false;     // çok uzun, bozuk satır
    }
  }
  return false;
}

int kalanSaniye() {
  if (!gorevBasladi) return GOREV_SURESI_MS / 1000;
  long k = (long)(GOREV_SURESI_MS - (millis() - gorevBaslangicMs)) / 1000;
  return k > 0 ? (int)k : 0;
}

// T,durum,x,y,yön,bit,bırakılan,maske,taşınan,görev,sıra,çatal,anahtar,kalan
//   bit: 1 jiroskop hazır, 2 enkoder yok (süre), 4 iki enkoder de saydı, 8 kamera çalışıyor,
//        16 komut uygulanıyor, 32 telefondan kaydedilmiş ayar var
void durumSatiri(char *s, uint8_t boy) {
  bool gorevde = gorevBasladi && !duraklatildi;
  int bit = (jiroHazir ? 1 : 0) + (enkoderYok ? 2 : 0) + (enkSolCalisti && enkSagCalisti ? 4 : 0) +
            (sonKameraMs != 0 && millis() - sonKameraMs < 2000 ? 8 : 0) + (kesilebilir && !gorevde ? 16 : 0) +
            (ayarKayitli ? 32 : 0);
  snprintf(s, boy, "T,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d", (int)durum, (int)odoX, (int)odoY,
           (int)(odoTeta * RAD_TO_DEG), bit, birakilan, birakilanMaske, tasinanKutu,
           gorevBasladi ? (duraklatildi ? 2 : 1) : 0, sonSiraNo, catalAci, (int)anahtarBasili(), kalanSaniye());
}

// B,adet,(id,x,y,w,h) x en fazla 3: en geniş görünenler
void kameraSatiri(char *s, uint8_t boy) {
  bool taze = millis() - sonKameraMs < 600;
  uint8_t sec[3], adet = 0;
  for (uint8_t k = 0; taze && k < 3; k++) {
    int en = -1;
    for (uint8_t i = 0; i < nesneSayisi; i++) {
      bool secildi = false;
      for (uint8_t j = 0; j < adet; j++) if (sec[j] == i) secildi = true;
      if (!secildi && (en < 0 || nesneler[i].w > nesneler[en].w)) en = i;
    }
    if (en < 0) break;
    sec[adet++] = en;
  }
  char t[60];
  uint8_t n = 0, sigan = 0;
  t[0] = 0;
  for (uint8_t j = 0; j < adet; j++) {
    const Nesne &o = nesneler[sec[j]];
    char p[24];
    uint8_t u = snprintf(p, sizeof(p), ",%d,%d,%d,%d,%d", o.id, o.x, o.y, o.w, o.h);
    if (n + u > 54) break;             // satır seri hattın tamponuna sığsın
    strcpy(t + n, p);
    n += u;
    sigan++;
  }
  snprintf(s, boy, "B,%d%s", sigan, t);
}

// S,sol çizgi,sol zemin,sağ çizgi,sağ zemin,arka çizgi (-1 yok),arka zemin,us sol,us sağ,us arka,enk sol,enk sağ
void sensorSatiri(char *s, uint8_t boy) {
  if (!kesilebilir) usArkaCm = usOlc(PIN_US_ARKA_TRIG, PIN_US_ARKA_ECHO);
  snprintf(s, boy, "S,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d", analogRead(PIN_IR_SOL), irZeminSol, analogRead(PIN_IR_SAG),
           irZeminSag, irArkaVar ? analogRead(PIN_IR_ARKA) : -1, irZeminArka, usSolCm, usSagCm, usArkaCm,
           (int)(solSayac % 10000), (int)(sagSayac % 10000));
}

void ayarSatiri(char *s, uint8_t boy) {
  int n = snprintf(s, boy, "A,%d", (int)ayarSira);
  for (uint8_t i = ayarSira; i < ayarSira + 6 && i < AYAR_SAYISI; i++) n += snprintf(s + n, boy - n, ",%d", ayar[i]);
}

// Telefona bilgi gönder. Görev sürerken ayarlar gönderilmez ki sürüş döngüsü yavaşlamasın.
void telemetriGonder() {
  bool gorevde = gorevBasladi && !duraklatildi;
  if (millis() - sonTelemetriMs < (gorevde ? 70UL : 35UL)) return;
  char s[64];
  uint8_t tur = gorevde ? 4 : 5;
  for (uint8_t deneme = 0; deneme < tur; deneme++) {
    uint8_t sira = telemetriSira % tur;
    s[0] = 0;
    if (sira == 0) durumSatiri(s, sizeof(s));
    else if (sira == 1) kameraSatiri(s, sizeof(s));
    else if (sira == 2 && gunlukAdet) snprintf(s, sizeof(s), "L,%u,%s", gunlukNo, gunlukKuyruk[gunlukBas]);
    else if (sira == 3) sensorSatiri(s, sizeof(s));
    else if (sira == 4) ayarSatiri(s, sizeof(s));
    if (s[0] == 0) {                   // gönderilecek günlük yok: sıradakine geç
      telemetriSira++;
      continue;
    }
    if (!hatGonder(s)) return;         // hat dolu: sonra tekrar dene
    sonTelemetriMs = millis();
    if (sira == 2) {
      gunlukBas = (gunlukBas + 1) % GUNLUK_KUYRUK;
      gunlukAdet--;
      gunlukNo++;
    }
    if (sira == 4) ayarSira = ayarSira + 6 < AYAR_SAYISI ? ayarSira + 6 : 0;
    telemetriSira++;
    return;
  }
}
