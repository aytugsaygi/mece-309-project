// =====================================================================
//  JİROSKOP: MPU6050 (GY-521), sadece Z ekseni (robotun dönüşü)
//  Enkoder teker kaymasını göremez, jiroskop görür. Okunamazsa kod
//  dönüş açısını kendiliğinden enkoderden hesaplar.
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
#if JIROSKOP_VAR
  if (!mpuYaz(0x6B, 0x01) || !mpuYaz(0x1A, 0x03) || !mpuYaz(0x1B, 0x08)) {
    Serial.println(F("MPU6050 bulunamadi, donus acisi enkoderden hesaplanacak"));
    return;
  }
  delay(100);
  for (int deneme = 0; deneme < 5; deneme++) {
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
      Serial.println(F("Robotu kipirdatmayin, jiroskop tekrar olcuyor"));
      continue;
    }
    jiroSifir = (float)toplam / adet;
    jiroSonUs = micros();
    jiroSonHiz = 0;
    jiroHazir = true;
    Serial.print(F("Jiroskop hazir, sifir="));
    Serial.println(jiroSifir, 1);
    return;
  }
  Serial.println(F("Jiroskop kalibre edilemedi, enkoder kullanilacak"));
#endif
}

// Son okumadan bu yana dönülen açı (radyan). Okunamazsa false.
bool jiroFark(float &dTeta) {
  dTeta = 0;
  if (!jiroHazir) return false;
  unsigned long simdi = micros();
  unsigned long dt = simdi - jiroSonUs;
  if (dt < 4000) return true;        // henüz yeni örnek yok, açı bir sonrakine eklenecek
  int16_t z;
  if (!mpuOkuZ(z)) {
    if (++jiroHata > 20) {           // kablo kopmuş olabilir: kalıcı olarak enkodere geç
      jiroHazir = false;
      Serial.println(F("MPU6050 cevap vermiyor, enkodere gecildi"));
    }
    return false;
  }
  jiroHata = 0;
  float hiz = (z - jiroSifir) / MPU_LSB_DERECE * JIRO_CARPAN * DEG_TO_RAD;
  if (JIRO_TERS) hiz = -hiz;
  dTeta = (hiz + jiroSonHiz) / 2.0 * (dt / 1e6);
  jiroSonHiz = hiz;
  jiroSonUs = simdi;
  return true;
}
