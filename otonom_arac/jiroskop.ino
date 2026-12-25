// =====================================================================
//  JİROSKOP: MPU6050 (GY-521), yalnız Z ekseni (robotun dönüşü)
//  Enkoder teker kaymasını göremez, jiroskop görür. Okunamazsa kod
//  dönüş açısını kendiliğinden tekerlerden hesaplar.
// =====================================================================
const uint8_t MPU_ADRES = 0x68;
const float MPU_LSB_DERECE = 65.5;   // +-500 derece/s aralığı

bool mpuYaz(uint8_t yazmac, uint8_t deger) {
  Wire.beginTransmission(MPU_ADRES);
  Wire.write(yazmac);
  Wire.write(deger);
  return Wire.endTransmission() == 0;
}

bool mpuOkuZ(int16_t &z) {
  Wire.beginTransmission(MPU_ADRES);
  Wire.write((uint8_t)0x47);         // GYRO_ZOUT_H
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(MPU_ADRES, (uint8_t)2) != 2) return false;
  uint8_t ust = Wire.read();
  uint8_t alt = Wire.read();
  z = (int16_t)(((uint16_t)ust << 8) | alt);
  return true;
}

// Robot hareketsizken çağrılır: jiroskobun sıfır noktasını ölçer
void jiroBaslat() {
  jiroHazir = false;
  if (!mpuYaz(0x6B, 0x01) || !mpuYaz(0x1A, 0x03) || !mpuYaz(0x1B, 0x08)) {
    gunluk(F("Jiroskop bulunamadi, donus tekerlerden"));
    return;
  }
  delay(100);
  for (uint8_t deneme = 0; deneme < 5; deneme++) {
    long toplam = 0;
    int enAz = 32767, enCok = -32768, adet = 0;
    for (int i = 0; i < 200; i++) {
      int16_t z;
      if (mpuOkuZ(z)) {
        toplam += z;
        enAz = min(enAz, (int)z);
        enCok = max(enCok, (int)z);
        adet++;
      }
      delay(5);
    }
    if (adet < 150) continue;
    if (enCok - enAz > 200) {        // ~3 derece/s: robot kıpırdadı
      gunluk(F("Robotu kipirdatmayin, jiroskop olcuyor"));
      continue;
    }
    jiroSifir = (float)toplam / adet;
    jiroSonUs = micros();
    jiroSonHiz = 0;
    jiroHazir = true;
    gunluk(F("Jiroskop hazir"));
    return;
  }
  gunluk(F("Jiroskop olculemedi, donus tekerlerden"));
}

// Son okumadan bu yana dönülen açı (radyan). Okunamazsa false.
bool jiroFark(float &dTeta) {
  dTeta = 0;
  if (!jiroHazir) return false;
  unsigned long simdi = micros();
  unsigned long dt = simdi - jiroSonUs;
  if (dt < 4000) return true;        // henüz yeni örnek yok
  int16_t z;
  if (!mpuOkuZ(z)) {
    if (++jiroHata > 20) {           // kablo kopmuş olabilir: tekerlere geç
      jiroHazir = false;
      gunluk(F("Jiroskop cevap vermiyor, tekerlere gecildi"));
    }
    return false;
  }
  jiroHata = 0;
  float hiz = (z - jiroSifir) / MPU_LSB_DERECE * (AYAR(JIRO_CARPANI) / 1000.0) * DEG_TO_RAD;
  if (AYAR(JIRO_TERS)) hiz = -hiz;
  dTeta = (hiz + jiroSonHiz) / 2.0 * (dt / 1e6);
  jiroSonHiz = hiz;
  jiroSonUs = simdi;
  return true;
}
