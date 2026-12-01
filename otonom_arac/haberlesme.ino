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

// Telefona durum bilgisi: iki satır sırayla gönderilir
void telemetriGonder() {
  if (millis() - sonTelemetriMs < 120) return;
  char s[56];
  if (telemetriSira == 0) {
    snprintf(s, sizeof(s), "T,%d,%d,%d,%d,%d,%d,%d,%d", (int)durum, (int)odoX, (int)odoY,
             (int)(odoTeta * RAD_TO_DEG), (int)jiroHazir, birakilanKutu, (int)kutuTasiniyor,
             gorevBasladi ? (duraklatildi ? 2 : 1) : 0);
  } else {
    int kutuW = 0;
    for (uint8_t i = 0; i < kutuAdedi; i++) kutuW = max(kutuW, (int)kutular[i].w);
    int harita = (alanHizali ? 1 : 0) + (engelUcVar[0] ? 2 : 0) + (engelUcVar[1] ? 4 : 0);
    snprintf(s, sizeof(s), "U,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d", sonSiraNo, usSolCm, usSagCm,
             (int)solCizgide(), (int)sagCizgide(), kutuW, isaret.var ? isaret.w : 0,
             engelBlok.var ? engelBlok.w : 0, harita, (int)haritaKutuAdedi);
  }
  if (hatGonder(s)) {
    sonTelemetriMs = millis();
    telemetriSira ^= 1;
  }
}
