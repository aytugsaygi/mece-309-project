// =====================================================================
//  HABERLEŞME: D1 mini ile seri hat (Serial1: D18 TX1, D19 RX1)
//  Satır biçimi: $icerik*HH   (HH = içeriğin XOR sağlaması, onaltılık)
//  Bozulan satırlar sağlama tutmadığı için atılır.
// =====================================================================
char hatTampon[40];
uint8_t hatUzunluk = 0;
bool hatBasladi = false;

void hatBaslat() {
  Serial1.begin(HAT_BAUD);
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

// Telefona durum bilgisi: T, U ve H satırları sırayla gönderilir
void telemetriGonder() {
  if (millis() - sonTelemetriMs < 100) return;
  char s[56];
  if (telemetriSira == 0) {
    snprintf(s, sizeof(s), "T,%d,%d,%d,%d,%d,%d,%d,%d", (int)durum, (int)odoX, (int)odoY,
             (int)(odoTeta * RAD_TO_DEG), jiroHazir + (enkoderYok ? 2 : enkSolCalisti && enkSagCalisti ? 4 : 0), birakilanKutu, (int)kutuTasiniyor,
             gorevBasladi ? (duraklatildi ? 2 : 1) : 0);
  } else if (telemetriSira == 1) {
    int kutuW = 0;
    for (uint8_t i = 0; i < kutuAdedi; i++) kutuW = max(kutuW, (int)kutular[i].w);
    int harita = (alanHizali ? 1 : 0) + (engelUcVar[0] ? 2 : 0) + (engelUcVar[1] ? 4 : 0) + (haritaKayitli ? 8 : 0);
    snprintf(s, sizeof(s), "U,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d", sonSiraNo, usSolCm, usSagCm,
             (int)solCizgide(), (int)sagCizgide(), kutuW, isaret.var ? isaret.w : 0,
             engelBlok.var ? engelBlok.w : 0, harita, (int)haritaKutuAdedi);
  } else {
    haritaSatiri(s, sizeof(s));
  }
  if (hatGonder(s)) {
    sonTelemetriMs = millis();
    telemetriSira = (telemetriSira + 1) % 3;
    if (telemetriSira == 0) haritaSira = (haritaSira + 1) % (HARITA_KUTU + 3);
  }
}

// H,sira,var,x,y,aci: telefondaki çizim için haritadaki bir öge.
// sira 0..5 kutu (var 2 = bakıldı), 6 ve 7 engelin uçları, 8 bırakma alanı (var 2 = yalnız kart görüldü)
void haritaSatiri(char *s, uint8_t boy) {
  uint8_t i = haritaSira;
  int var = 0, aci = 0;
  float x = 0, y = 0;
  if (i < HARITA_KUTU) {
    if (i < haritaKutuAdedi) {
      var = haritaKutu[i].bakildi ? 2 : 1;
      x = haritaKutu[i].x;
      y = haritaKutu[i].y;
    }
  } else if (i < HARITA_KUTU + 2) {
    uint8_t u = i - HARITA_KUTU;
    var = engelUcVar[u];
    x = engelX[u];
    y = engelY[u];
  } else if (alanHizali) {
    var = 1;
    x = alanOnX;
    y = alanOnY;
    aci = alanTeta * RAD_TO_DEG;
  } else if (alanBiliniyor) {
    var = 2;
    x = alanX;
    y = alanY;
  }
  snprintf(s, boy, "H,%d,%d,%d,%d,%d", (int)i, var, (int)x, (int)y, aci);
}
