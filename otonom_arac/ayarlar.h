// =====================================================================
//  MECE-309 Otonom Araç - AYARLAR (Arduino Mega 2560)
//  Pinler, hızlar, eşikler ve kalibrasyon sabitleri bu dosyada.
//  Robota özel değerler (çatal açıları, eşikler, ID'ler...) aşağıdaki AYAR_TANIM tablosunda.
//  Bunlar telefondan değiştirilir ve robotun hafızasında kalır, kodu yeniden atmak gerekmez.
// =====================================================================
#pragma once
#include <Arduino.h>

// ---------------------------------------------------------------------
// BAŞLAMA
//   0: robot açılınca bekler. Sürüş, haritalama, testler, ayarlar ve görevi başlatma
//      telefondan yapılır. USB takılıysa Seri Monitör menüsü de çalışır.
//   1: pil açılınca görev kendiliğinden başlar (telefon yoksa)
// ---------------------------------------------------------------------
#ifndef OTOMATIK_BASLA
#define OTOMATIK_BASLA 0
#endif

// ---------------------------------------------------------------------
// TELEFONDAN DEĞİŞTİRİLEN AYARLAR
// Buradaki ilk sayı varsayılandır. Telefondan bir ayar değiştirilince hepsi robotun hafızasına
// (EEPROM) yazılır ve artık ORADAKİLER kullanılır. "Varsayılana dön" bu tabloya döner.
// Sırayı değiştirmeyin: telefon sayfası (sayfa.h) aynı sırayı kullanır.
// ---------------------------------------------------------------------
enum AyarNo {
  AY_CATAL_ALT, AY_CATAL_UST, AY_CIZGI_ESIK, AY_SOL_TERS, AY_SAG_TERS, AY_JIRO_TERS,
  AY_SAG_TRIM, AY_TEKER_CAP, AY_TEKER_ARASI, AY_JIRO_CARPAN, AY_TAM_HIZ, AY_PWM_MIN,
  AY_KUTU_YAKIN, AY_SON_ITIS, AY_ENGEL_ALT_Y, AY_KART_YAKIN, AY_KUTU_K, AY_KART_K,
  AY_KART_YK, AY_HIZ_MANUEL, AY_ID_KUTU, AY_ID_ENGEL, AY_ID_KART, AY_ID_KUTU2,
  AYAR_SAYISI
};

struct AyarTanim {
  int16_t varsayilan, enAz, enCok;
};

const AyarTanim AYAR_TANIM[AYAR_SAYISI] = {
  {20, 0, 180},       // çatal alt açısı (derece)
  {70, 0, 180},       // çatal üst açısı (derece)
  {150, 20, 600},     // çizgi eşiği
  {0, 0, 1},          // sol motor ters
  {1, 0, 1},          // sağ motor ters
  {0, 0, 1},          // jiroskop ters
  {100, 70, 130},     // sağ motor çarpanı (%)
  {650, 400, 1000},   // teker çapı (0.1 mm)
  {1500, 800, 3000},  // tekerler arası (0.1 mm)
  {1000, 800, 1200},  // jiroskop çarpanı (binde)
  {450, 100, 1500},   // %100 komutta teker hızı (mm/s): enkodersizken mesafe, hep zaman aşımı hesabı
  {90, 40, 180},      // tekerin dönmeye başladığı PWM
  {110, 40, 250},     // kutu bu genişlikteyken son yaklaşmaya geç (piksel)
  {130, 0, 300},      // çatalı kutunun altına sokan son ilerleme (mm)
  {195, 60, 240},     // engelin yakın sayıldığı alt kenar. Engelin tamamı öğretildiyse ~195, yalnız şerit ~125
  {55, 20, 150},      // alan çizgisindeyken kart genişliğinin ~%80'i (piksel)
  {270, 50, 900},     // kutu mesafe sabiti (genişlik_px * mm / 100)
  {410, 50, 1500},    // kart mesafe sabiti (genişlik_px * mm / 100)
  {270, 50, 900},     // kart yükseklik sabiti (yükseklik_px * mm / 100)
  {60, 30, 100},      // telefondan sürüşte en yüksek hız (%)
  {1, 0, 20},         // HuskyLens ID: kutu
  {2, 0, 20},         // HuskyLens ID: engel
  {3, 0, 20},         // HuskyLens ID: bırakma alanı kartı
  {4, 0, 20},         // HuskyLens ID: farklı renkli kutu (0: yok)
};

extern int16_t ayar[AYAR_SAYISI];

// Enkoder (LM393 + 20 delikli disk): 1 takılı, 0 yok (mesafe süreden tahmin edilir)
#ifndef ENKODER_VAR
#define ENKODER_VAR 1
#endif

// MPU6050 jiroskop: 1 takılı, 0 yok (dönüş açısı enkoderden hesaplanır)
#ifndef JIROSKOP_VAR
#define JIROSKOP_VAR 1
#endif

// Arka sensörler (geri giderken çizgi ve engel görmek için): 1 takılı, 0 yok
#ifndef ARKA_SENSOR_VAR
#define ARKA_SENSOR_VAR 1
#endif

// ---------------------------------------------------------------------
// PİNLER (Arduino Mega 2560)
// ---------------------------------------------------------------------
// Enkoder (kesme pinleri)
const uint8_t PIN_ENK_SOL = 2;
const uint8_t PIN_ENK_SAG = 3;

// L298N: kart üzerindeki sırayla yan yana (ENA/ENB jumper'larını çıkarın!)
const uint8_t PIN_SOL_PWM = 5;   // ENA
const uint8_t PIN_SOL_IN1 = 6;   // IN1
const uint8_t PIN_SOL_IN2 = 7;   // IN2
const uint8_t PIN_SAG_IN3 = 8;   // IN3
const uint8_t PIN_SAG_IN4 = 9;   // IN4
const uint8_t PIN_SAG_PWM = 10;  // ENB

// Forklift servosu (MG996R). D12 kamera servosu için boş bırakıldı (kodu yok).
const uint8_t PIN_SERVO = 11;

// Durum LED'i (kart üstündeki LED): kutu taşınırken yanar
const uint8_t PIN_DURUM_LED = 13;

// HC-SR04 ultrasonik sensörler (ön sol ve ön sağ köşe)
const uint8_t PIN_US_SOL_TRIG = 22;
const uint8_t PIN_US_SOL_ECHO = 23;
const uint8_t PIN_US_SAG_TRIG = 24;
const uint8_t PIN_US_SAG_ECHO = 25;

// Arka HC-SR04 (ortada, geriye bakar)
const uint8_t PIN_US_ARKA_TRIG = 26;
const uint8_t PIN_US_ARKA_ECHO = 27;

// TCRT5000 çizgi sensörleri - modülün AO (analog) çıkışı
const uint8_t PIN_IR_SOL = A0;
const uint8_t PIN_IR_SAG = A1;
const uint8_t PIN_IR_ARKA = A2;  // arkada, ortada

// D1 mini:            Serial1 -> D18 (TX1), D19 (RX1)
// HuskyLens, MPU6050: I2C     -> D20 (SDA), D21 (SCL)

// ---------------------------------------------------------------------
// MOTORLAR
// ---------------------------------------------------------------------
#define SOL_MOTOR_TERS (ayar[AY_SOL_TERS] != 0)
#define SAG_MOTOR_TERS (ayar[AY_SAG_TERS] != 0)
#define PWM_MIN (ayar[AY_PWM_MIN])                  // tekerin dönmeye başladığı PWM
const int  PWM_MAX = 255;           // 2S pil (7.4 V) için 255
#define SAG_TRIM (ayar[AY_SAG_TRIM] / 100.0)         // robot düz gitmiyorsa sağ motor çarpanı

// Hızlar yüzde olarak (0-100)
const int HIZ_NORMAL = 70;
const int HIZ_YAVAS  = 45;
const int HIZ_INCE   = 35;   // ince hizalama ve çizgiye hizalanma
const int HIZ_DONUS  = 55;
const int HIZ_TARAMA = 50;
#define HIZ_MANUEL (ayar[AY_HIZ_MANUEL])             // telefondan sürüşte en yüksek hız

// Düz giderken yön tutma kazancı (radyan hata -> % hız farkı)
const float KP_DUZ = 150.0;

// ---------------------------------------------------------------------
// GEOMETRİ VE ENKODER
// ---------------------------------------------------------------------
#define TEKER_CAP_MM (ayar[AY_TEKER_CAP] / 10.0)
#define TEKER_ARASI_MM (ayar[AY_TEKER_ARASI] / 10.0) // tekerlerin yere değdiği noktalar arası
const float CIZGI_ONDE_MM  = 90.0;   // ÖLÇÜN: teker ekseninden çizgi sensörlerine
const float US_ONDE_MM     = 80.0;   // ÖLÇÜN: teker ekseninden ön ultrasoniklere
const float US_YANDA_MM    = 95.0;   // ÖLÇÜN: orta eksenden ön ultrasoniklere
const int   US_ACI_DERECE  = 15;     // ön ultrasoniklerin dışa açısı
const float KAMERA_ONDE_MM = 40.0;   // ÖLÇÜN: teker ekseninden kameraya (öndeyse +)
const int   ENK_DELIK      = 20;
// CHANGE kesmesiyle her delik 2 sayım verir -> tur başına 40 sayım (~5 mm)
#define MM_PER_SAYIM ((PI * TEKER_CAP_MM) / (ENK_DELIK * 2))
const unsigned long ENK_DEBOUNCE_US = 1500;

// %100 komutta tekerin hızı (mm/s). Enkoderli modda sadece zaman aşımı hesabında,
// enkodersiz modda mesafe tahmininde kullanılır.
#define TAM_HIZ_MM_S ((float)ayar[AY_TAM_HIZ])

// ---------------------------------------------------------------------
// JİROSKOP (MPU6050)
// ---------------------------------------------------------------------
#define JIRO_TERS (ayar[AY_JIRO_TERS] != 0)            // sola dönünce açı azalıyorsa 1
#define JIRO_CARPAN (ayar[AY_JIRO_CARPAN] / 1000.0)

// ---------------------------------------------------------------------
// FORKLIFT (servo açıları)
// ---------------------------------------------------------------------
#define FORK_ALT_DERECE (ayar[AY_CATAL_ALT])   // çatal yere yakın, kutu kanalına girebilir
#define FORK_UST_DERECE (ayar[AY_CATAL_UST])   // kutu yerden 1-2 cm kalkmış
const int FORK_ADIM_MS    = 8;    // her derece arası bekleme (yumuşak kaldırma)

// ---------------------------------------------------------------------
// ÇİZGİ SENSÖRLERİ
// Açılışta zemin okunur. Okuma zeminden bu kadar saparsa çizgi sayılır.
// ---------------------------------------------------------------------
#define IR_ESIK_FARK (ayar[AY_CIZGI_ESIK])     // 0-1023 ölçeğinde

// ---------------------------------------------------------------------
// ULTRASONİK
// ---------------------------------------------------------------------
const int ENGEL_MESAFE_CM = 32;            // bundan yakın = engel (çataldaki kutu sensörden ~17 cm öndedir)
const int ENGEL_HARITALI_CM = 18;          // engelin yeri haritadaysa bu yeter (duvarlara takılmayalım)
const int ENGEL_HARITALI_DOLU_CM = 25;     // kutu taşırken (çataldaki kutu sensörden ~17 cm önde)
const int ENGEL_ACIL_CM   = 13;            // bu kadar yakınsa haritaya bakmadan dur
const int ARKA_MESAFE_CM  = 10;            // geri giderken bundan yakın = dur
const int TASIMA_KOR_CM   = 12;            // kutu taşırken bundan yakını yoksay (kutunun yankısı)
const unsigned long US_ZAMAN_ASIMI_US = 6000;  // ~1 m

// ---------------------------------------------------------------------
// HUSKYLENS ("Learn Multiple" açık)
// ---------------------------------------------------------------------
// Robot açılışta kamerayı bu moda alır. Öğretilen ID'ler moda özeldir: hangi modda öğrettiyseniz onu yazın.
//   ALGORITHM_OBJECT_RECOGNITION : Object Recognition
//   ALGORITHM_COLOR_RECOGNITION  : Color Recognition
#define HUSKY_MOD ALGORITHM_COLOR_RECOGNITION

#define KUTU_ID_A (ayar[AY_ID_KUTU])       // alınacak kutu
#define ENGEL_ID (ayar[AY_ID_ENGEL])       // engel
#define ISARET_ID (ayar[AY_ID_KART])       // bırakma alanındaki kart
#define KUTU_ID_B (ayar[AY_ID_KUTU2])      // farklı renkli kutu (o da birinci ID'de görünüyorsa 0 yapın)
const uint8_t UC_ID     = 5;     // ID5 = engelin iki ucundaki silindirler (isteğe bağlı)
const int KAMERA_ORTA_X = 160;   // görüntü 320x240

// Engel bloğunun alt kenarı görüntüde bu y değerinden aşağıdaysa engel yakın sayılır.
// Engelin TAMAMI öğretildiyse alt kenar yerdedir: 195 civarı. Yalnız üstündeki ŞERİT öğretildiyse 125 civarı.
// Küçük seçilirse robot uzaktaki engelden kaçıp kutuya hiç gidemez. Emin değilseniz büyük bırakın,
// yakındaki engeli ultrasonikler zaten görür.
#define ENGEL_YAKIN_ALT_Y (ayar[AY_ENGEL_ALT_Y])  // engel, taşınan kutunun 15 cm önündeyken bloğun alt kenarı
const int ENGEL_YOL_YARIM_PX = 115;     // görüntü ortasında robotun yolu sayılan bölgenin yarısı
const unsigned long KAMERA_ENGEL_GECERLILIK_MS = 300;  // bundan eski kamera verisi kullanılmaz

const int KUTU_MIN_GENISLIK      = 12;   // daha küçük kırmızı lekeler gürültü sayılır
#define KUTU_YAKIN_GENISLIK (ayar[AY_KUTU_YAKIN])  // kutu bu genişlikteyken son yaklaşmaya geç
const int KUTU_US_KAPAT_GENISLIK = 60;   // kutu bu kadar büyükse ultrasoniği yoksay (kutunun kendisi)
#define ISARET_YAKIN_GENISLIK (ayar[AY_KART_YAKIN])  // alan çizgisindeyken kart genişliğinin ~%80'i

const float KP_HIZALAMA = 0.25;          // piksel hatası -> % hız farkı
const int HIZALAMA_TOLERANS_PX = 10;
const unsigned long HEDEF_KAYIP_MS = 400;

// Mesafe tahmini: mesafe_mm = K / genislik_px
// KALİBRE: nesneyi bilinen mesafeye koyun, K = genislik_px * mesafe_mm
#define KUTU_MESAFE_K (ayar[AY_KUTU_K] * 100.0)
#define ISARET_MESAFE_K (ayar[AY_KART_K] * 100.0)
#define ISARET_YUKSEK_K (ayar[AY_KART_YK] * 100.0)    // kartın yükseklik_px * mesafe_mm (çapraz bakışta da doğru)
const float UC_YUKSEK_K     = 27000.0;    // KALİBRE: silindirin yükseklik_px * mesafe_mm
const float ISARET_GENISLIK_MM = 150.0;   // mavi kartın gerçek genişliği
const float KAMERA_DERECE_PIKSEL = 0.19;  // KALİBRE: yatay görüş açısı / 320

// ---------------------------------------------------------------------
// GÖREV MANEVRALARI
// ---------------------------------------------------------------------
const int KUTU_SAYISI = 3;
#define SON_ITIS_MM (ayar[AY_SON_ITIS])          // çatal kutunun altına tam girene kadar ileri
const int ALMA_SONRASI_GERI_MM = 150; // kutuyu kaldırınca geri çekil (duvara çarpmadan dönmek için)
const bool ALMA_KONTROL = true;       // geri çekilince kutu yerde kaldıysa tekrar dene
// Kutu merkezleri arası: 10 cm kutu + 4 cm boşluk. Kural: boşluk 1-7 cm -> 110-170 arası,
// ortadaki 140 iki yönde de 3 cm hata payı bırakır.
const int BIRAKMA_ARALIK_MM = 140;
const int BIRAKMA_ILERI_EK_MM = 0;    // kutuyu alanın daha içine itmek için ek ileri
const int BIRAKMA_SONRASI_GERI_MM = 250;
// Bırakma sırası: +1 sağ, 0 orta, -1 sol. Yan yana gidilir ki taşınan kutunun
// hep bir tarafı boş olsun.
const int8_t BIRAKMA_SIRASI[KUTU_SAYISI] = {1, 0, -1};
const float SERIT_TOLERANS_MM = 8 ;   // şeritten bu kadar sapma kabul, fazlası düzeltilir

// Engelin yanından geçmek için geniş dönüş ve uzun ilerleme
const int KACINMA_GERI_MM  = 120;
const int KACINMA_GERI_DOLU_MM = 220; // kutu taşırken
const int KACINMA_YANA_MM  = 350;     // engelin yanına doğru her adım
const int KACINMA_ILERI_MM = 450;     // yol açılınca engeli geçmek için ileri
const int KACINMA_DENEME   = 8;
const unsigned long KACINMA_TARAF_MS = 12000;  // bu süre boyunca hep aynı tarafa kaç (gidip gelme olmasın)
const int KESIF_ILERI_MM   = 700;     // tarama sonuç vermezse bu kadar ileri git
const uint8_t KESIF_HAFIZA = 16;
const int TARAMA_ADIM_DERECE = 30;
const int TARAMA_BEKLEME_MS  = 150;   // her adımdan sonra kameranın yeni kare alması için

const unsigned long GOREV_SURESI_MS = 600000UL;  // 10 dakika

// ---------------------------------------------------------------------
// HARİTA
// ---------------------------------------------------------------------
const int ALAN_DERINLIK_MM   = 500;   // bırakma alanının ön çizgiden arkaya uzunluğu
const int ALAN_YARI_GENISLIK_MM = 250;
const int ALAN_PAY_MM        = 120;   // alana bu kadar yakın kırmızılar "bırakılmış kutu" sayılır
const int ALAN_BEKLEME_MM    = 320;   // alana yaklaşmadan önce durulan nokta (çizgiden uzaklık)
const int KART_KARSI_MM      = 850;   // ilk gelişte karta bu kadar kala karşısına geç
const int KUTU_BEKLEME_MM    = 450;   // haritadaki kutuya bu kadar kala kamerayla ara
const int ENGEL_KAYIT_ONDE_MM = 250;  // engel ucu kaydedilirken uç, teker ekseninin bu kadar önünde
const int DONUS_YARICAP_MM   = 225;   // boşken dönmek için engelden gereken uzaklık (teker ekseninden)
const int DONUS_YARICAP_DOLU_MM = 370; // kutu taşırken
const int ENGEL_PAY_MM       = 290;   // boşken engelden uzak durulacak mesafe (teker ekseninden)
const int ENGEL_PAY_DOLU_MM  = 430;   // kutu taşırken (çataldaki kutu dönerken geniş yer tarar)
const int CISIM_PAY_MM       = 240;   // kutu gibi küçük cisimlerden uzak durulacak mesafe
const int CISIM_PAY_DOLU_MM  = 310;   // kutu taşırken
const int US_CISIM_PAY_MM    = 170;   // ultrasoniğin gördüğü nokta ve sınır için (boş / dolu)
const int US_CISIM_PAY_DOLU_MM = 215;
const int ALAN_CEMBER_MM     = 470;   // bırakma alanının ortasından uzak durulacak mesafe
const uint8_t CISIM_HAFIZA   = 6;     // ultrasoniğin gördüğü, haritada olmayan cisimler
const unsigned long CISIM_OMUR_MS = 45000;
const uint8_t HARITA_KUTU    = 6;     // hatırlanan en fazla kutu
const int UC_MIN_YUKSEKLIK   = 13;    // daha küçük görünen silindirin mesafesi güvenilmez (piksel)
const float DUZELT_KONUM     = 0.06;  // bilinen işaretleri gördükçe odometriyi düzeltme oranı
const float DUZELT_ACI       = 0.06;
const int NOKTA_TOLERANS_MM  = 100;

// ---------------------------------------------------------------------
// TELEFON (D1 mini ile seri hat)
// ---------------------------------------------------------------------
const unsigned long HAT_BAUD = 38400;
const unsigned long MANUEL_ZAMAN_ASIMI_MS = 400;  // telefondan sürerken komut gelmezse dur (görevi etkilemez)

// ---------------------------------------------------------------------
// TİPLER
// ---------------------------------------------------------------------
struct Blok {
  bool var;
  uint8_t id;
  int16_t x, y, w, h;
};

struct HaritaKutu {
  float x, y;
  bool bakildi;
};

enum Durum {
  BASLANGIC,
  KUTU_ARA,
  KUTUYA_YAKLAS,
  KUTU_AL,
  ALAN_ARA,
  ALANA_YAKLAS,
  ALAN_HIZALAN,
  KUTU_BIRAK,
  BITTI
};

enum HareketSonuc { TAMAM, CIZGI, ENGEL };
