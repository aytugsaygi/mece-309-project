// Haritanın EEPROM'daki kalıcı kaydı (bkz. harita.ino: haritaKaydet, haritaYukle).
// Ayrı dosyada, çünkü Arduino IDE fonksiyon bildirimlerini ana dosyanın başına koyar
// ve yapının ondan önce tanımlı olması gerekir.
#pragma once
#include "ayarlar.h"

struct HaritaKaydi {
  uint16_t imza;
  float robotX, robotY, robotTeta;
  uint8_t kutuAdet;
  float kutuX[HARITA_KUTU], kutuY[HARITA_KUTU];
  uint8_t bayrak;                      // 1: alan kesin, 2: kart görüldü, 4 ve 8: engelin uçları
  float aX, aY, aOnX, aOnY, aTeta;
  float eX[2], eY[2];
  uint8_t saglama;
};
const uint16_t HARITA_IMZA = 0x3092;   // yeni gövde (R10): eski gövdede kaydedilen harita geçersiz
