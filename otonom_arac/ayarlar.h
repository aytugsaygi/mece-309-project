// =====================================================================
//  MECE-309 Otonom Araç - AYARLAR (Arduino Mega 2560)
//  Pinler, hızlar, eşikler ve kalibrasyon sabitleri bu dosyada.
//  "KALİBRE" yazan değerleri kalibrasyon modunda ölçüp güncelleyin.
// =====================================================================
#pragma once
#include <Arduino.h>

// ---------------------------------------------------------------------
// ÇALIŞMA MODU
//   0: Görev       - robot açılınca kutuları toplamaya başlar (telefondan durdurulabilir)
//   1: Kalibrasyon - Seri Monitör (115200 baud) üzerinden test komutları
//   2: Manuel      - telefondan sürüş ve haritalama (D1 mini gerekir),
//                    "Görevi başlat" ile otonom göreve geçer
// ---------------------------------------------------------------------
#ifndef CALISMA_MODU
#define CALISMA_MODU 1
#endif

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
const bool SOL_MOTOR_TERS = false;  // ileri komutunda geri dönüyorsa true yapın
const bool SAG_MOTOR_TERS = true;   // sağ motor ters bağlı, koddan çevrildi
const int  PWM_MIN = 90;            // KALİBRE: tekerin dönmeye başladığı PWM
const int  PWM_MAX = 255;           // 2S pil (7.4 V) için 255
const float SAG_TRIM = 1.00;        // robot düz gitmiyorsa sağ motor çarpanı

// Hızlar yüzde olarak (0-100)
const int HIZ_NORMAL = 70;
const int HIZ_YAVAS  = 45;
const int HIZ_INCE   = 35;   // ince hizalama ve çizgiye hizalanma
const int HIZ_DONUS  = 55;
const int HIZ_TARAMA = 50;
const int HIZ_MANUEL = 60;   // telefondan sürüşte en yüksek hız

// Düz giderken yön tutma kazancı (radyan hata -> % hız farkı)
const float KP_DUZ = 150.0;

// ---------------------------------------------------------------------
// GEOMETRİ VE ENKODER
// ---------------------------------------------------------------------
const float TEKER_CAP_MM   = 65.0;   // KALİBRE: 500 mm ileri testinde düzeltin
const float TEKER_ARASI_MM = 150.0;  // KALİBRE: tekerlerin yere değdiği noktalar arası
const float CIZGI_ONDE_MM  = 90.0;   // ÖLÇÜN: teker ekseninden çizgi sensörlerine
const float US_ONDE_MM     = 80.0;   // ÖLÇÜN: teker ekseninden ön ultrasoniklere
const float US_YANDA_MM    = 95.0;   // ÖLÇÜN: orta eksenden ön ultrasoniklere
const int   US_ACI_DERECE  = 15;     // ön ultrasoniklerin dışa açısı
const float KAMERA_ONDE_MM = 40.0;   // ÖLÇÜN: teker ekseninden kameraya (öndeyse +)
const int   ENK_DELIK      = 20;
// CHANGE kesmesiyle her delik 2 sayım verir -> tur başına 40 sayım (~5 mm)
const float MM_PER_SAYIM   = (PI * TEKER_CAP_MM) / (ENK_DELIK * 2);
const unsigned long ENK_DEBOUNCE_US = 1500;

// %100 komutta tekerin hızı (mm/s). Enkoderli modda sadece zaman aşımı hesabında,
// enkodersiz modda mesafe tahmininde kullanılır.
const float TAM_HIZ_MM_S   = 450.0;  // KALİBRE (enkodersiz modda, dolu pille)

// ---------------------------------------------------------------------
// JİROSKOP (MPU6050)
// ---------------------------------------------------------------------
const bool  JIRO_TERS   = false;     // KALİBRE: sola dönünce açı azalıyorsa true
const float JIRO_CARPAN = 1.000;     // KALİBRE: 360 derece testinde düzeltin

// ---------------------------------------------------------------------
// FORKLIFT (servo açıları)
// ---------------------------------------------------------------------
const int FORK_ALT_DERECE = 20;   // KALİBRE: çatal yere yakın, kutu kanalına girebilir
const int FORK_UST_DERECE = 70;   // KALİBRE: kutu yerden 1-2 cm kalkmış
const int FORK_ADIM_MS    = 8;    // her derece arası bekleme (yumuşak kaldırma)

// ---------------------------------------------------------------------
// ÇİZGİ SENSÖRLERİ
// Açılışta zemin okunur. Okuma zeminden bu kadar saparsa çizgi sayılır.
// ---------------------------------------------------------------------
const int IR_ESIK_FARK = 150;     // KALİBRE: 0-1023 ölçeğinde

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

const uint8_t KUTU_ID_A = 1;     // ID1 = alınacak kutu
const uint8_t ENGEL_ID  = 2;     // ID2 = engel
const uint8_t ISARET_ID = 3;     // ID3 = bırakma alanındaki kart (öğretilmezse robot alanı bulamaz)
const uint8_t KUTU_ID_B = 4;     // ID4 = farklı renkli kutu (o da ID1 görünüyorsa öğretmeyin)
const uint8_t UC_ID     = 5;     // ID5 = engelin iki ucundaki silindirler (isteğe bağlı)
const int KAMERA_ORTA_X = 160;   // görüntü 320x240

// Engel bloğunun alt kenarı görüntüde bu y değerinden aşağıdaysa engel yakın sayılır.
// Engelin TAMAMI öğretildiyse alt kenar yerdedir: 195 civarı. Yalnız üstündeki ŞERİT öğretildiyse 125 civarı.
// Küçük seçilirse robot uzaktaki engelden kaçıp kutuya hiç gidemez. Emin değilseniz büyük bırakın,
// yakındaki engeli ultrasonikler zaten görür.
const int ENGEL_YAKIN_ALT_Y = 195;      // KALİBRE: engel, taşınan kutunun 15 cm önündeyken "k" komutundaki alt_y
const int ENGEL_YOL_YARIM_PX = 115;     // görüntü ortasında robotun yolu sayılan bölgenin yarısı
const unsigned long KAMERA_ENGEL_GECERLILIK_MS = 300;  // bundan eski kamera verisi kullanılmaz

const int KUTU_MIN_GENISLIK      = 12;   // daha küçük kırmızı lekeler gürültü sayılır
const int KUTU_YAKIN_GENISLIK    = 110;  // KALİBRE: kutu bu genişlikteyken son yaklaşmaya geç
const int KUTU_US_KAPAT_GENISLIK = 60;   // kutu bu kadar büyükse ultrasoniği yoksay (kutunun kendisi)
const int ISARET_YAKIN_GENISLIK  = 55;   // KALİBRE: alan çizgisindeyken kart genişliğinin ~%80'i

const float KP_HIZALAMA = 0.25;          // piksel hatası -> % hız farkı
const int HIZALAMA_TOLERANS_PX = 10;
const unsigned long HEDEF_KAYIP_MS = 400;

// Mesafe tahmini: mesafe_mm = K / genislik_px
// KALİBRE: nesneyi bilinen mesafeye koyun, K = genislik_px * mesafe_mm
const float KUTU_MESAFE_K   = 27000.0;
const float ISARET_MESAFE_K = 41000.0;
const float ISARET_YUKSEK_K = 27000.0;    // KALİBRE: kartın yükseklik_px * mesafe_mm (çapraz bakışta da doğru)
const float UC_YUKSEK_K     = 27000.0;    // KALİBRE: silindirin yükseklik_px * mesafe_mm
const float ISARET_GENISLIK_MM = 150.0;   // mavi kartın gerçek genişliği
const float KAMERA_DERECE_PIKSEL = 0.19;  // KALİBRE: yatay görüş açısı / 320

// ---------------------------------------------------------------------
// GÖREV MANEVRALARI
// ---------------------------------------------------------------------
const int KUTU_SAYISI = 3;
const int SON_ITIS_MM = 130;          // KALİBRE: çatal kutunun altına tam girene kadar ileri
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
