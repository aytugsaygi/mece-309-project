// =====================================================================
//  MECE-309 Otonom Forklift - ANA PROGRAM (Arduino Mega 2560)
//
//  Görev: sahadaki 3 kutuyu kamerayla (HuskyLens) bul, forkliftle al,
//  sahanın köşesindeki bırakma alanına bırak. Robot görev başında alanın
//  giriş kenarının önüne, sahaya bakacak şekilde konur; alanın yerini oradan bilir.
//
//  Dosyalar:
//    ayarlar.h        ayarlar tablosu, pinler, sabitler
//    otonom_arac.ino  değişkenler, setup, loop (bu dosya)
//    gorev.ino        görev akışı: kutu ara, kutuya git, al, alana git, bırak
//    surus.ino        motorlar, enkoder, konum takibi, düz git / dön
//    jiroskop.ino     MPU6050 ile dönüş açısı
//    sensorler.ino    çizgi sensörleri, ultrasonikler, engel kontrolü
//    kamera.ino       HuskyLens okuma, kutu seçimi, mesafe ve açı
//    forklift.ino     çatal servosu ve "kutu oturdu" anahtarı
//    haberlesme.ino   D1 mini ile seri hat, telefona bilgi ve günlük
//    manuel.ino       telefondan sürüş, komutlar, görev sırasında DURDUR
//    ayar_kayit.ino   telefondan değişen ayarların kalıcı kaydı
//    testler.ino      testler (telefondan ya da Seri Monitör'den)
//
//  Gerekli kütüphaneler: HUSKYLENS (DFRobot, V1), Servo, Wire, EEPROM
// =====================================================================
#include <Wire.h>
#include <Servo.h>
#include <EEPROM.h>
#include <setjmp.h>
#include "HUSKYLENS.h"
#include "ayarlar.h"

// ---------------------------- Genel ----------------------------------
HUSKYLENS huskylens;
Servo catal;
int16_t ayar[AYAR_SAYISI];
bool ayarKayitli = false;          // telefondan kaydedilmiş ayar var
int catalAci = 70;

// ---------------------------- Görev ----------------------------------
Durum durum = BEKLIYOR;
bool gorevBasladi = false;
bool duraklatildi = false;         // görev sırasında telefondan durduruldu, kontrol telefonda
unsigned long gorevBaslangicMs = 0;
uint8_t birakilan = 0;             // alana bırakılan kutu sayısı
uint8_t birakilanMaske = 0;        // hangi kutular bırakıldı: A=1, B=2, C=4
uint8_t tasinanKutu = 0;           // çataldaki kutu: 0 yok, 1-3 A-C, 9 hangisi bilinmiyor (renk modu)
uint8_t hedefKutu = 0;             // peşinde olunan kutu: 1-3 A-C, 9 renk modu
uint8_t atlananKutu = 0;           // alınamayan kutu bir süre aranmaz
unsigned long atlamaMs = 0;
uint8_t almaDenemesi = 0;
uint8_t kesifSira = 0;             // sıradaki keşif noktası
int8_t taramaYonu = 1;             // +1 sola, -1 sağa
unsigned long sonGorulmeMs = 0;
int sonHataPx = 0;                 // hedef en son görüntünün neresindeydi (+ sağ)
float sonKutuMesafe = 0;           // hedef en son ne kadar uzaktaydı (mm)

// Uzun bir hareket telefondan her an kesilebilsin diye: kesme gelince program
// nerede olursa olsun loop() başına döner (bkz. manuel.ino: kontroluAl)
jmp_buf kesmeNoktasi;
bool kesilebilir = false;
unsigned long sonHareketMs = 0;

// ---------------------------- Enkoder ve konum ------------------------
volatile long solSayac = 0, sagSayac = 0;
volatile int8_t solYon = 1, sagYon = 1;
volatile unsigned long solSonKesme = 0, sagSonKesme = 0;
bool enkSolCalisti = false, enkSagCalisti = false;
bool enkoderYok = false;           // enkoder sayım vermezse mesafe süreden tahmin edilir
unsigned long enkBosMs = 0;
// Konum: başlangıç yeri (0, 0), başlangıç yönü 0 (sahaya bakış), sola dönüş +, birim mm
float odoX = 0, odoY = 0, odoTeta = 0;
float odoYol = 0, odoDonus = 0;    // toplam yol ve toplam dönüş
long oncekiSol = 0, oncekiSag = 0;
unsigned long oncekiOdoMs = 0;
float donPay = 0;                  // dönüşte frenin kaydırdığı açı (kendiliğinden öğrenilir)
int solKomut = 0, sagKomut = 0;

// ---------------------------- Jiroskop --------------------------------
bool jiroHazir = false;
float jiroSifir = 0, jiroSonHiz = 0;
unsigned long jiroSonUs = 0;
uint8_t jiroHata = 0;

// ---------------------------- Sensörler -------------------------------
int irZeminSol = 0, irZeminSag = 0, irZeminArka = 0;
bool irArkaVar = true;             // açılışta bağlı olmadığı anlaşılırsa kapanır
bool arkaCizgiYoksay = false;      // alanın içinden geri çıkarken bantta durma
bool sonCizgiSol = false, sonCizgiSag = false;
int usSolCm = 999, usSagCm = 999, usArkaCm = 999;
unsigned long usSonOlcumMs = 0, usArkaMs = 0;
unsigned long usSolMs = 0, usSagMs = 0;     // ön sensörlerin son ölçüm zamanı
bool usSiradakiSol = true;

// ---------------------------- Kamera ----------------------------------
const uint8_t MAKS_NESNE = 8;
Nesne nesneler[MAKS_NESNE];
uint8_t nesneSayisi = 0;
unsigned long sonKameraMs = 0;
bool kameraVar = false;

// ---------------------------- Telefon ---------------------------------
unsigned long sonManuelMs = 0, sonTelemetriMs = 0;
uint8_t telemetriSira = 0, ayarSira = 0;
int sonSiraNo = -1;

// ---------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  ayarYukle();
  catalAci = AYAR(CATAL_UST_ACI);

  motorBaslat();
  enkoderBaslat();
  sensorBaslat();
  catalBaslat();
  hatBaslat();

  Wire.begin();
  Wire.setWireTimeout(25000, true);   // kablo parazitinde program kilitlenmesin
  for (uint8_t i = 0; i < 10; i++) {
    kameraVar = huskylens.begin(Wire);
    if (kameraVar) break;
    digitalWrite(PIN_LED, !digitalRead(PIN_LED));
    delay(300);
  }
  if (kameraVar) kameraModunuAyarla();
  digitalWrite(PIN_LED, LOW);

  delay(500);        // robot kıpırdamasın: zemin ve jiroskop ölçülüyor
  irKalibre();
  jiroBaslat();
  gunluk(kameraVar ? F("Robot hazir") : F("Robot hazir, HuskyLens bulunamadi"));
  testMenusu();
}

void loop() {
  if (setjmp(kesmeNoktasi) != 0) return;   // telefon hareketi kesti, motorlar zaten durdu
  if (gorevBasladi && !duraklatildi) {
    kesilebilir = true;
    hatIsle();
    gorevAdimi();
    kesilebilir = false;
  } else {
    manuelDongusu();
  }
}
