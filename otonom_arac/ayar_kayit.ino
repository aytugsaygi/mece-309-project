// =====================================================================
//  AYAR KAYDI: telefondan değiştirilen ayarları EEPROM'da saklar
// =====================================================================
const int AYAR_ADRES = 256;            // harita kaydı 0. adreste, ondan sonra
const uint16_t AYAR_IMZA = 0x3B00 + AYAR_SAYISI;   // 0x3B: yeni gövde (R10), eski ayarlar geçersiz. Ayar sayısı değişirse de geçersiz olur

uint8_t ayarSaglama(const int16_t *a) {
  const uint8_t *p = (const uint8_t *)a;
  uint8_t x = 0xA5;
  for (uint8_t i = 0; i < AYAR_SAYISI * sizeof(int16_t); i++) x = (x << 1 | x >> 7) ^ p[i];
  return x;
}

void ayarVarsayilan() {
  for (uint8_t i = 0; i < AYAR_SAYISI; i++) ayar[i] = AYAR_TANIM[i].varsayilan;
}

void ayarYukle() {
  uint16_t imza;
  int16_t k[AYAR_SAYISI];
  uint8_t saglama;
  EEPROM.get(AYAR_ADRES, imza);
  EEPROM.get(AYAR_ADRES + 2, k);
  EEPROM.get(AYAR_ADRES + 2 + (int)sizeof(k), saglama);
  ayarVarsayilan();
  ayarKayitli = imza == AYAR_IMZA && saglama == ayarSaglama(k);
  if (!ayarKayitli) return;
  for (uint8_t i = 0; i < AYAR_SAYISI; i++) ayar[i] = constrain(k[i], AYAR_TANIM[i].enAz, AYAR_TANIM[i].enCok);
  Serial.println(F("Telefondan kaydedilen ayarlar kullaniliyor (varsayilana donmek icin v)"));
}

void ayarKaydet() {
  EEPROM.put(AYAR_ADRES, AYAR_IMZA);
  EEPROM.put(AYAR_ADRES + 2, ayar);
  EEPROM.put(AYAR_ADRES + 2 + (int)sizeof(ayar), ayarSaglama(ayar));
  ayarKayitli = true;
}

void ayarDegistir(int no, int deger) {
  if (no < 0 || no >= AYAR_SAYISI) return;
  ayar[no] = constrain(deger, AYAR_TANIM[no].enAz, AYAR_TANIM[no].enCok);
  ayarKaydet();
  if (no == AY_CATAL_ALT || no == AY_CATAL_UST) catalGit(ayar[no]);   // sonucu hemen gör
}

void ayarSifirla() {
  ayarVarsayilan();
  EEPROM.put(AYAR_ADRES, (uint16_t)0);
  ayarKayitli = false;
}
