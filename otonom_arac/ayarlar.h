// =====================================================================
//  MECE-309 Otonom Forklift - AYARLAR (Arduino Mega 2560)
//
//  1) AYARLAR TABLOSU (hemen aşağıda): robota özel değerler. Telefondaki "Ayarlar"
//     sekmesinde aynı sırayla görünür ve oradan değiştirilir.
//       - Telefondan değiştirilen değer anında geçerli olur ve robotun hafızasına yazılır.
//       - Bu tabloda bir değeri değiştirip kodu yüklerseniz o ayar için buradaki değer geçerli olur.
//       - Telefonda "Varsayılana dön" bütün ayarları bu tablodaki değerlere döndürür.
//     Değiştirmek için satırdaki İKİNCİ sayıyı (DEĞER) değiştirin. Satır sırasını değiştirmeyin:
//     telefon sayfası (wifi_kumanda/sayfa.h) aynı sırayı kullanıyor.
//
//  2) PİNLER ve SABİTLER (tablonun altında): kablolamaya göre, genelde değiştirilmez.
// =====================================================================
#pragma once
#include <Arduino.h>

#define AYARLAR(X) \
/*   ADI                  DEĞER  EN AZ  EN ÇOK     BİRİM       AÇIKLAMA                                                   */ \
/* ---- Çatal ----------------------------------------------------------------------------------------------------- */ \
  X( CATAL_ALT_ACI,          20,     0,   180) /* derece    Çatal aşağıda: yerden ~5 mm, kutunun altına girer           */ \
  X( CATAL_UST_ACI,          70,     0,   180) /* derece    Çatal yukarıda: kutu yerden 1-2 cm kalkmış                  */ \
  X( SON_ITIS,              150,     0,   400) /* mm        Hizalandıktan sonra çatalı kutunun altına sokan düz yol     */ \
  X( CATAL_ANAHTARI,          0,     0,     1) /* 0/1       Çatalın arkasında "kutu oturdu" anahtarı takılı mı (D4)     */ \
/* ---- Motorlar ve hızlar ---------------------------------------------------------------------------------------- */ \
  X( SOL_MOTOR_TERS,          0,     0,     1) /* 0/1       "İleri"de sol teker geri dönüyorsa 1                        */ \
  X( SAG_MOTOR_TERS,          1,     0,     1) /* 0/1       "İleri"de sağ teker geri dönüyorsa 1                        */ \
  X( SAG_MOTOR_GUCU,        100,    70,   130) /* %         Düz gitmiyorsa: sola kayıyorsa azalt, sağa kayıyorsa artır  */ \
  X( EN_DUSUK_GUC,           90,    40,   200) /* 0-255     Tekerin dönmeye başladığı güç                               */ \
  X( SURUS_HIZI,             60,    20,   100) /* %         Görevde normal ilerleme hızı                                */ \
  X( YAKLASMA_HIZI,          40,    15,   100) /* %         Kutuya ve alana yaklaşırken hız                             */ \
  X( DONUS_HIZI,             50,    20,   100) /* %         Yerinde dönme hızı                                          */ \
  X( TARAMA_HIZI,            20,    10,   100) /* %         Kutu ararken yavaş dönme hızı (kamera yetişsin)             */ \
/* ---- Robotun ölçüleri ------------------------------------------------------------------------------------------ */ \
  X( TEKER_CAPI,            650,   400,  1000) /* 0.1 mm    Teker çapı (650 = 65.0 mm). Düz gitme testiyle düzeltilir   */ \
  X( TEKER_ARASI,          1500,   800,  3000) /* 0.1 mm    İki tekerin yere değdiği noktalar arası                     */ \
  X( CIZGI_ONDE,             90,     0,   300) /* mm        Teker ekseninden ön çizgi sensörlerine                      */ \
  X( KUTU_ONDE,             200,    50,   400) /* mm        Kutu çatala tam oturunca kutunun ortası teker ekseninin önünde */ \
  X( KAMERA_ONDE,            40,  -100,   300) /* mm        Teker ekseninden kameraya (önde +)                          */ \
  X( JIRO_CARPANI,         1000,   800,  1200) /* binde     Jiroskop düzeltmesi. Dönüş testiyle düzeltilir              */ \
  X( JIRO_TERS,               0,     0,     1) /* 0/1       Sola dönünce açı azalıyorsa 1                               */ \
/* ---- Sensörler ------------------------------------------------------------------------------------------------- */ \
  X( CIZGI_ESIGI,           150,    20,   600) /* 0-1023    Okuma zeminden bu kadar farklıysa "bant" sayılır            */ \
  X( ENGEL_MESAFESI,         25,     8,    80) /* cm        Ön ultrasonik bundan yakın ölçerse engel                    */ \
/* ---- Kamera (HuskyLens) ---------------------------------------------------------------------------------------- */ \
  X( KAMERA_MODU,             0,     0,     1) /* 0/1       0: etiket (Tag Recognition), 1: renk (Color Recognition)    */ \
  X( ID_KUTU_A,               1,     0,    20) /* ID        Kutu 1'in etiketi. Renk modunda kutunun rengi               */ \
  X( ID_KUTU_B,               2,     0,    20) /* ID        Kutu 2'nin etiketi. Renk modunda 0                          */ \
  X( ID_KUTU_C,               3,     0,    20) /* ID        Kutu 3'ün etiketi. Renk modunda 0                           */ \
  X( ID_KOLON_D,              4,     0,    20) /* ID        Kolonun A kenarına bakan yüzündeki etiket (yoksa 0)         */ \
  X( ID_KOLON_E,              5,     0,    20) /* ID        Kolonun B kenarına bakan yüzündeki etiket (yoksa 0)         */ \
  X( ID_ENGEL,                6,     0,    20) /* ID        Engelin etiketi. Renk modunda engelin rengi                 */ \
  X( MESAFE_SABITI,         180,    20,  2000) /* px x 5    Kutu kameradan 50 cm uzaktayken etiketin eni x 5            */ \
  X( CATAL_ORTASI_X,        160,    60,   260) /* piksel    Kutu çatalın tam önündeyken etiketin görüntüdeki yeri       */ \
  X( DUZ_ORAN,              950,   500,  1300) /* binde     Kutu tam karşıdayken etiketin boyu / eni                    */ \
  X( CAPRAZ_SINIRI,          15,     3,    45) /* derece    Kutu bundan çok dönükse robot önce karşısına geçer          */ \
  X( SON_YAKLASMA,          300,   150,   800) /* mm        Kamera kutuya bu kadar yaklaşınca hizalanıp çatalı sokar    */ \
/* ---- Saha ve bırakma alanı ------------------------------------------------------------------------------------- */ \
  X( BASLANGIC_MESAFESI,    300,     0,  1500) /* mm        Başlangıçta teker ekseni ile A kenarının bandı arası        */ \
  X( ALAN_DERINLIGI,        500,   300,  1500) /* mm        Bırakma alanının A kenarından içeri derinliği               */ \
  X( ALAN_GENISLIGI,        500,   300,  1500) /* mm        Bırakma alanının A kenarı boyunca genişliği                 */ \
  X( SAHA_SAGDA,              1,     0,     1) /* 0/1       Başlangıçta kolon ve saha robotun sağında: 1, solunda: 0    */ \
  X( KOLON_ENI,             300,    50,  1000) /* mm        Kolonun bir yüzünün eni                                     */ \
  X( BIRAKMA_KAYMASI,       100,     0,   500) /* mm        Kutular alanın ortasından kolonun ters tarafına bu kadar kayık */

// Tablodan üretilenler (dokunmayın)
#define AYAR_NO_(ad, d, a, b) AY_##ad,
enum AyarNo { AYARLAR(AYAR_NO_) AYAR_SAYISI };
struct AyarTanim { int16_t varsayilan, enAz, enCok; };
#define AYAR_SATIR_(ad, d, a, b) {d, a, b},
const AyarTanim AYAR_TANIM[AYAR_SAYISI] = { AYARLAR(AYAR_SATIR_) };
extern int16_t ayar[AYAR_SAYISI];
#define AYAR(ad) (ayar[AY_##ad])       // kodda kullanım: AYAR(CATAL_ALT_ACI)

// ---------------------------------------------------------------------
// PİNLER (Arduino Mega 2560). R10 montaj kılavuzundaki bağlantılarla aynı.
// ---------------------------------------------------------------------
const uint8_t PIN_ENK_SOL = 2;           // sol enkoder (LM393 DO)
const uint8_t PIN_ENK_SAG = 3;           // sağ enkoder
const uint8_t PIN_CATAL_ANAHTAR = 4;     // "kutu oturdu" anahtarı: bir ucu D4, öbür ucu GND
// Motor sürücü. R10'da sol motor sürücünün B kanalında (D5->ENB, D6->IN3, D7->IN4),
// sağ motor A kanalında (D8->IN1, D9->IN2, D10->ENA). Kod için fark etmez.
const uint8_t PIN_SOL_PWM = 5;
const uint8_t PIN_SOL_IN1 = 6;
const uint8_t PIN_SOL_IN2 = 7;
const uint8_t PIN_SAG_IN3 = 8;
const uint8_t PIN_SAG_IN4 = 9;
const uint8_t PIN_SAG_PWM = 10;
const uint8_t PIN_SERVO = 11;            // çatal servosu (MG996R). D12 kamera servosuna ayrıldı (kodu yok)
const uint8_t PIN_LED = 13;              // kart üstündeki LED: çatalda kutu varken yanar
const uint8_t PIN_US_SOL_TRIG = 22, PIN_US_SOL_ECHO = 23;     // ön sol ultrasonik
const uint8_t PIN_US_SAG_TRIG = 24, PIN_US_SAG_ECHO = 25;     // ön sağ ultrasonik
const uint8_t PIN_US_ARKA_TRIG = 26, PIN_US_ARKA_ECHO = 27;   // arka ultrasonik
const uint8_t PIN_IR_SOL = A0, PIN_IR_SAG = A1, PIN_IR_ARKA = A2;   // çizgi sensörleri (AO ucu)
// D1 mini: Serial1 -> D18 (TX1), D19 (RX1).   HuskyLens ve MPU6050: I2C -> D20 (SDA), D21 (SCL)

// ---------------------------------------------------------------------
// SABİTLER
// ---------------------------------------------------------------------
const unsigned long GOREV_SURESI_MS = 600000UL;   // 10 dakika
const int KUTU_SAYISI = 3;

const int PWM_MAX = 255;
const int HIZ_INCE = 30;                 // % : ince hizalama ve banda hizalanma
const float KP_DUZ = 150.0;              // düz giderken yön tutma kazancı
const float TAM_HIZ_MM_S = 450.0;        // %100 komutta yaklaşık teker hızı: zaman aşımı ve enkodersiz tahmin
const int ENK_DELIK = 20;                // enkoder diskindeki delik sayısı
#define MM_PER_SAYIM ((PI * AYAR(TEKER_CAPI) / 10.0) / (ENK_DELIK * 2))
const unsigned long ENK_DEBOUNCE_US = 1500;
const int FORK_ADIM_MS = 8;              // çatal her derecede bu kadar bekler (yumuşak hareket)

const unsigned long US_ZAMAN_ASIMI_US = 6000;   // ~1 m
const int ARKA_MESAFE_CM = 10;           // geri giderken arkada bundan yakın bir şey varsa dur

const int KAMERA_ORTA_X = 160;           // görüntü 320 x 240 piksel
const float KAMERA_DERECE_PIKSEL = 0.19; // yatay görüş açısı / 320 (yaklaşık, ölçülmedi)
// Etiketlerin siyah karesinin kenarı (mm). Etiket boyunu değiştirirseniz bunları da değiştirin.
const float ETIKET_KUTU_MM = 60.0, ETIKET_KOLON_MM = 150.0, ETIKET_ENGEL_MM = 70.0;

const unsigned long HAT_BAUD = 38400;    // D1 mini ile seri hat
const unsigned long MANUEL_ZAMAN_ASIMI_MS = 400;   // telefondan sürerken komut gelmezse dur

// ---------------------------------------------------------------------
// TİPLER ve GÜNLÜK
// ---------------------------------------------------------------------
struct Nesne { uint8_t id; int16_t x, y, w, h; };   // kameranın gördüğü bir etiket ya da renk
enum Durum { BEKLIYOR, KUTU_ARA, KUTUYA_GIT, KUTU_AL, ALANA_GIT, BIRAK, BITTI };
enum Sonuc { TAMAM, CIZGI, ENGEL, ZAMAN, KUTU };

// Günlük: Seri Monitör'e ve telefondaki "Günlük" sekmesine yazılır (en fazla 48 karakter)
const uint8_t GUNLUK_BOY = 49;
void gunluk(const char *s);
void gunluk(const __FlashStringHelper *s);
#define GUNLUK(bicim, ...) do { char g_[GUNLUK_BOY]; snprintf_P(g_, sizeof(g_), PSTR(bicim), ##__VA_ARGS__); gunluk(g_); } while (0)
