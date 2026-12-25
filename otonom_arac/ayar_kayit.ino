// =====================================================================
//  AYAR KAYDI: telefondan değiştirilen ayarları robotun hafızasında (EEPROM) saklar.
//  Hafızada her ayarın değeri ve kaydedildiği andaki ayarlar.h değeri tutulur:
//    - ayarlar.h'deki değer değişmemişse telefondan kaydedilen değer geçerli
//    - ayarlar.h'de o ayarı değiştirip kodu yüklediyseniz ayarlar.h'deki değer geçerli
// =====================================================================
const int AYAR_ADRES = 0;
const uint16_t AYAR_IMZA = 0x3C00 + AYAR_SAYISI;   // kayıt biçimi ya da ayar sayısı değişirse eski kayıt geçersiz

uint8_t ayarSaglama(const int16_t *deger, const int16_t *varsayilan) {
  uint8_t x = 0x5A;
  for (uint8_t i = 0; i < AYAR_SAYISI; i++) {
    x = (x << 1 | x >> 7) ^ (uint8_t)deger[i] ^ (uint8_t)(deger[i] >> 8);
    x = (x << 1 | x >> 7) ^ (uint8_t)varsayilan[i] ^ (uint8_t)(varsayilan[i] >> 8);
  }
  return x;
}

void ayarVarsayilan() {
  for (uint8_t i = 0; i < AYAR_SAYISI; i++) ayar[i] = AYAR_TANIM[i].varsayilan;
}

void ayarYukle() {
  ayarVarsayilan();
  uint16_t imza;
  EEPROM.get(AYAR_ADRES, imza);
  if (imza != AYAR_IMZA) return;
  int16_t deger[AYAR_SAYISI], eskiVarsayilan[AYAR_SAYISI];
  uint8_t saglama;
  int adres = AYAR_ADRES + 2;
  EEPROM.get(adres, deger);
  adres += sizeof(deger);
  EEPROM.get(adres, eskiVarsayilan);
  adres += sizeof(eskiVarsayilan);
  EEPROM.get(adres, saglama);
  if (saglama != ayarSaglama(deger, eskiVarsayilan)) return;
  bool degisti = false;
  for (uint8_t i = 0; i < AYAR_SAYISI; i++) {
    if (eskiVarsayilan[i] != AYAR_TANIM[i].varsayilan) {
      degisti = true;                  // ayarlar.h'de değiştirilmiş: oradaki değer geçerli
      continue;
    }
    ayar[i] = constrain(deger[i], AYAR_TANIM[i].enAz, AYAR_TANIM[i].enCok);
  }
  ayarKayitli = true;
  if (degisti) ayarKaydet();
}

void ayarKaydet() {
  int16_t varsayilan[AYAR_SAYISI];
  for (uint8_t i = 0; i < AYAR_SAYISI; i++) varsayilan[i] = AYAR_TANIM[i].varsayilan;
  int adres = AYAR_ADRES;
  EEPROM.put(adres, AYAR_IMZA);
  adres += 2;
  EEPROM.put(adres, ayar);
  adres += sizeof(ayar);
  EEPROM.put(adres, varsayilan);
  adres += sizeof(varsayilan);
  EEPROM.put(adres, ayarSaglama(ayar, varsayilan));
  ayarKayitli = true;
}

void ayarDegistir(int no, int deger) {
  if (no < 0 || no >= AYAR_SAYISI) return;
  ayar[no] = constrain(deger, AYAR_TANIM[no].enAz, AYAR_TANIM[no].enCok);
  ayarKaydet();
  if (no == AY_CATAL_ALT_ACI || no == AY_CATAL_UST_ACI) catalGit(ayar[no]);   // sonucu hemen gör
  if (no == AY_KAMERA_MODU && kameraVar) kameraModunuAyarla();
}

void ayarSifirla() {
  ayarVarsayilan();
  EEPROM.put(AYAR_ADRES, (uint16_t)0);
  ayarKayitli = false;
}
