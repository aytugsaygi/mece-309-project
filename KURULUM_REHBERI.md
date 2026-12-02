# MECE-309 Otonom Araç: Kurulum ve Kullanım Rehberi

> Adım adım anlatım [README.md](README.md) içinde. Bu dosya başvuru içindir: kurallar, malzemeler, pin özeti, ayar listesi, simülasyon sonuçları ve riskler.

Elinizde parçalar ve boş bir gövde varken başlayın, sırayla gidin. Sonunda robot görevi yapmaya hazır olur.

| # | Adım | Bölüm |
|---|---|---|
| 1 | Kuralları ve parçaları kontrol edin | [1](#1-görev-kuralları), [2](#2-malzemeler) |
| 2 | Bilgisayarı kurun, kodu derleyin (robot gerekmez) | [3](#3-bilgisayara-kurulacaklar), [4](#4-kodu-derleme-ve-yükleme) |
| 3 | Parçaları gövdeye yerleştirin | [5](#5-parçaların-yeri) |
| 4 | Gücü bağlayın, voltajları ölçün | [6](#6-güç-bağlantısı) |
| 5 | Kabloları bağlayın | [7](#7-kablo-bağlantıları) |
| 6 | Mavi kartı ve yeşil şeridi hazırlayın, HuskyLens'i eğitin | [8](#8-mavi-kart-yeşil-şerit-ve-sarı-silindirler), [9](#9-huskylens-eğitimi) |
| 7 | Kalibrasyonu yapın | [10](#10-kalibrasyon) |
| 8 | Telefondan sürün, isterseniz sahayı haritalayın | [11](#11-telefon-kumandası) |
| 9 | Görevi çalıştırın | [12](#12-görevi-çalıştırma) |

---

## 1. Görev kuralları

Hocanın son mailine göre:

- **Saha:** 3×3 ya da 4×4 m. Sınırı siyah bant ve binanın duvarı.
- **Bırakma alanı:** ~50×50 cm, siyah bantla çevrili.
- **Seçtiğimiz görev:** 3 kutuyu yan yana dizmek. Boşluk 1-7 cm, açı farkı en fazla 10°. Kutular alanın içinde ya da bandının üstünde olabilir.
- **Başlangıç:** robot da kutular da herhangi bir yerde olabilir.
- **Engel:** ortada tek engel, 1 m uzunluğunda, 5-10 cm genişliğinde.
- **Serbest olanlar:** engelin, kutuların ve alanın üstüne istediğimizi koymak; her kamera ve sensör; kablosuz ekipman.
- **Yasak olan:** çevreden robota kablo.

Önceki sözlü cevaplara göre süre 10 dakika, 3 deneme hakkı var.

**Uzaktan kontrol:** hoca sözlü olarak uzaktan kumandanın serbest olduğunu, yalnızca robota kablo bağlanamayacağını söyledi. Bu yüzden telefon **görev sırasında da açık**. (Dönem başındaki ilk proje tanımında kablosuz bağlantı da yasaktı; son mail ve hocanın sözü geçerli sayıldı.)

**Hocaya sorulacaklar:**
1. Manuel haritalama 10 dakikaya dahil mi? Kutular o sırada yerinde mi? Robot sonra başka yere taşınacak mı? **Taşınırsa harita geçersiz olur**, o zaman haritasız çalıştırılır.
2. Engelin yüksekliği ne? 19 Kasım tarihli Word dosyasında ölçü 1-2 m × 10-20 cm, mailde 1 m × 5-10 cm yazıyor. Hangisi geçerli?

---

## 2. Malzemeler

| Parça | Adet | Görevi |
|---|---|---|
| Arduino Mega 2560 | 1 | Ana kart |
| Wemos D1 mini (ESP8266) | 1 | Telefonla WiFi bağlantısı |
| L298N | 1 | Motor sürücü |
| TT motor + 65 mm teker | 2 | Sürüş |
| Sarhoş teker | 1 (gerekirse öne 1 daha) | Denge |
| LM393 hız sensörü + 20 delikli disk | 2 | Enkoder: gidilen mesafe |
| MPU6050 (GY-521) | 1 | Jiroskop: dönüş açısı |
| TCRT5000, 4 pinli (AO çıkışlı) | 3 (2 önde, 1 arkada) | Siyah bant |
| HC-SR04 | 3 (2 önde, 1 arkada) | Engel ve duvar |
| HuskyLens | 1 | Kutu, kart, engel şeridi ve silindirler |
| Sarı silindir (kâğıt rulo ya da bardak, ~8 cm çap, 10 cm boy) | 2 | Engelin iki ucu |
| MG996R | 1 | Çatal |
| XL4015, 5 A düşürücü | 1 | Servo beslemesi |
| LM2596 düşürücü | 1 | HuskyLens ve D1 mini beslemesi |
| 2S pil yatağı, 2S BMS, 18650 piller | 1 | Güç |
| 5 A sigorta, anahtar | 1 | Güvenlik |
| 1000 µF / 16 V kondansatör | 2 | Düşürücü çıkışları |
| 100 nF kondansatör | 4 | 2'si enkoder DO-GND arası, 2'si motor uçları |
| 1 kΩ ve 2 kΩ direnç | 1'er | Mega ile D1 mini arası |
| Mat mavi ve mat yeşil karton | | Alan kartı ve engel şeridi |

Uno artık kullanılmıyor, pinleri yetmiyor. Eldeki SG90 servolar şimdilik boşta: kamerayı döndürmek için D12 ayrıldı ama **bunun kodu yok**.

---

## 3. Bilgisayara kurulacaklar

### 3.1 Arduino IDE

1. https://www.arduino.cc/en/software adresinden **Arduino IDE 2.x** kurun.
2. **Kart Yöneticisi**'nde **"Arduino AVR Boards"** kurulu olsun (Mega için).
3. D1 mini için: **Dosya → Tercihler → Ek Kart Yöneticisi URL'leri** kutusuna şunu yapıştırın:
   ```
   https://arduino.esp8266.com/stable/package_esp8266com_index.json
   ```
   Sonra Kart Yöneticisi'nde **"esp8266"** aratıp kurun (ESP8266 Community). İndirme hata verirse birkaç kez tekrar deneyin.

### 3.2 USB sürücüsü

Klon Mega ve D1 mini genelde **CH340** çipi kullanır. Kartı takınca **Aygıt Yöneticisi → Bağlantı Noktaları** altında `USB-SERIAL CH340 (COMx)` görünmüyorsa https://www.wch-ic.com/downloads/CH341SER_EXE.html adresindeki sürücüyü kurun. D1 mini görünmüyorsa kablonuz sadece şarj kablosu olabilir, **veri kablosu** deneyin.

### 3.3 Kütüphaneler

- **Wire, SoftwareSerial, ESP8266WiFi:** kartlarla birlikte gelir.
- **Servo:** Kütüphane Yöneticisi'nden kurun.
- **HUSKYLENS:** Kütüphane Yöneticisi'ndeki **"DFRobot_HuskylensV2" bizim kameramıza uymaz.** Elle kurulur:
  1. https://github.com/HuskyLens/HUSKYLENSArduino → **Code → Download ZIP**, dosyayı açın.
  2. **Dosya → Tercihler**'deki **Sketchbook location** klasörünü bulun.
  3. ZIP'in **içindeki** `HUSKYLENS` klasörünü o klasörün altındaki `libraries` klasörüne kopyalayın. Sonuçta `libraries\HUSKYLENS\HUSKYLENS.h` yolu oluşmalı.
  4. IDE'yi yeniden başlatın. "Add .ZIP Library" menüsünü kullanmayın, bu kütüphanede çalışmaz.

---

## 4. Kodu derleme ve yükleme

İki ayrı kart için iki ayrı proje var. **Klasör adlarını değiştirmeyin.**

| Klasör | Yüklenecek kart | IDE'de seçilecek kart |
|---|---|---|
| `otonom_arac` | Arduino Mega 2560 | Arduino Mega or Mega 2560 |
| `wifi_kumanda` | Wemos D1 mini | LOLIN(WEMOS) D1 R2 & mini |

Her ikisi için: klasördeki `.ino` dosyasını açın, kartı ve portu seçin, **✓** ile derleyin, **→** ile yükleyin. HuskyLens kütüphanesinin sarı uyarıları normaldir.

**D1 mini'ye bir kez** yüklemek yeter. Yüklemeden önce `wifi_kumanda.ino` içindeki `AG_SIFRE` değerini değiştirin: depodaki şifreyi herkes görebilir.

> ⚠️ **Yüklerken robotun tekerleri havada ya da motor gücü kapalı olsun.** Görev modundaki kod yüklenir yüklenmez robot hareket eder.

### Çalışma modu

`otonom_arac/ayarlar.h` içindeki `CALISMA_MODU`:

| Değer | Mod | Ne yapar |
|---|---|---|
| `0` | Görev | Açılınca otonom göreve başlar, telefondan durdurulabilir |
| `1` | Kalibrasyon (**varsayılan**) | Seri Monitör'den test komutları |
| `2` | Manuel | Telefondan sürüş ve haritalama, sonra "Görevi başlat". **Gösterim için önerilen mod:** robot açılır açılmaz hareket etmez, siz başlatırsınız |

---

## 5. Parçaların yeri

![Parçaların yeri](gorseller/09-yerlesim.png)

- **Ön = çatalın olduğu taraf. Sol/sağ = robotun arkasından bakınca.**
- **Çatal paralel kol ya da rayla kalkmalı.** Servo koluna doğrudan bağlanırsa kalkarken döner, kutu eğilip düşer. Kalınlık 15 mm'den az, genişlik ~40 mm, ucu sivri olsun (kutunun kanalı 60 × 20 mm).
- **Robot yükle öne devrilmemeli.** Pilleri arkaya koyup kutuyla deneyin, devriliyorsa öne teker ekleyin.
- **HuskyLens** tam orta eksende, yerden en az 15 cm yukarıda, hafif aşağı bakar. Taşınan kutunun üstünden mavi kartı görebilmeli.
- **MPU6050** yatay ve sıkıca vidalı olsun.
- **Çizgi sensörleri** tekerleklerin önünde olsun.

---

## 6. Güç bağlantısı

![Güç bağlantısı](gorseller/01-guc.png)

Sırası önemli:

1. Pil yatağını **hiçbir şeye bağlamadan** ölçün: 7-8.4 V olmalı. 14-16 V ise bağlamayın.
2. Sigorta ve anahtarı (+) hattına takın.
3. XL4015 ve LM2596'nın **girişlerini** bağlayın, çıkışları boşken ikisini de **5.0 V**'a ayarlayın. HuskyLens en fazla 5 V kabul eder.
4. Anahtarı kapatın, çıkışları ve diğer her şeyi bağlayın.
5. Bütün GND'leri birleştirin. Ortak GND yoksa hiçbir şey doğru çalışmaz.
6. Açmadan önce (+) ile GND arasında kısa devre olmadığını multimetreyle kontrol edin.

- Arduino'yu **VIN pininden** besleyin. DC jaktaki diyot voltajı düşürür, 2S pilde 5 V hattı çökebilir.
- Servoyu Mega'dan beslemeyin.
- Piller boşalınca (6.4 V) çalıştırmayın.

---

## 7. Kablo bağlantıları

![Genel görünüm](gorseller/00-genel.png)

Her resimde soldaki renkli kutu kablonun **nereden geldiğini**, sağdaki kutu modülün **hangi pinine** gittiğini gösterir. En altta o pinlerin Mega üzerindeki yeri işaretli.

> Modüllerin pin sırası üreticiye göre değişir. **Sıraya değil, modülün üstünde yazan isme göre bağlayın.**

### 7.1 Motor sürücü ve motorlar
![L298N](gorseller/02-motor-surucu.png)

### 7.2 Enkoderler
![Enkoder](gorseller/03-enkoder.png)

### 7.3 Forklift servosu
![Servo](gorseller/04-servo.png)

### 7.4 Çizgi sensörleri
![TCRT5000](gorseller/05-cizgi-sensoru.png)

### 7.5 Ultrasonik sensörler
![HC-SR04](gorseller/06-ultrasonik.png)

### 7.6 HuskyLens ve MPU6050
![I2C](gorseller/07-kamera-jiroskop.png)

### 7.7 Wemos D1 mini
![D1 mini](gorseller/08-d1-mini.png)

### 7.8 Pin özeti

| Mega | Bağlanan | | Mega | Bağlanan |
|---|---|---|---|---|
| D2 | Sol enkoder DO | | D18 | D1 mini D5 (1k/2k ile) |
| D3 | Sağ enkoder DO | | D19 | D1 mini D6 |
| D5 | L298N ENA | | D20 | SDA: HuskyLens T, MPU6050 SDA |
| D6 | L298N IN1 | | D21 | SCL: HuskyLens R, MPU6050 SCL |
| D7 | L298N IN2 | | D22 / D23 | Sol HC-SR04 TRIG / ECHO |
| D8 | L298N IN3 | | D24 / D25 | Sağ HC-SR04 TRIG / ECHO |
| | | | D26 / D27 | Arka HC-SR04 TRIG / ECHO |
| D9 | L298N IN4 | | A0 | Sol TCRT5000 AO |
| D10 | L298N ENB | | A1 | Sağ TCRT5000 AO |
| | | | A2 | Arka TCRT5000 AO |
| D11 | MG996R sinyal | | VIN | Pil + |

Pin değiştirirseniz `ayarlar.h`'yi güncelleyin. Enkoderler kesme pininde (2, 3), ENA/ENB PWM pininde kalmalı. Görseller [`gorseller/kaynak/ciz.js`](gorseller/kaynak/ciz.js) ile üretilir.

---

## 8. Mavi kart, yeşil şerit ve sarı silindirler

![Alan, kart ve engel](gorseller/10-alan-ve-engel.png)

- **Mavi kart zorunlu.** Alanın bandı da sınır gibi siyah olduğu için robot ikisini kartla ayırır. Alanın yönünü kartın **en-boy oranından**, yana uzaklığını kartın görüntüdeki yerinden ölçer. Bu yüzden kart **15 × 10 cm, düz, dik ve arka kenarın tam ortasında** olmalı.
- **Kartın karşısındaki kenar ön kenardır** ve kartı hangi kenara koyacağınızı siz seçersiniz: ön kenarın önünde en az 1 m boşluk olsun.
- **Yeşil şerit** engelin üstünde olsun. Ultrasonik, ince ve eğik duran engeli kaçırabilir.
- **Sarı silindirler** engelin iki ucunda: robot engeli haritaya işleyip etrafından planlı geçer. Ayrıntı ve gerekçe README'de, 8. aşamada.

---

## 9. HuskyLens eğitimi

Ayrıntısı README'de: [8. HuskyLens'i eğitin](README.md#8-huskylensi-eğitin)

---

## 10. Kalibrasyon

Ayrıntısı README'de: [9. Kalibrasyon](README.md#9-kalibrasyon)

---

## 11. Telefon kumandası

Ayrıntısı README'de: [10. Telefonla ilk sürüş](README.md#10-telefonla-ilk-sürüş)

---

## 12. Görevi çalıştırma

Ayrıntısı README'de: [11. Görev denemeleri](README.md#11-görev-denemeleri)

---

## 13. Simülasyon sonuçları

Kod **gerçek robotta denenmedi**. Aynı kod bilgisayarda sanal bir sahada çalıştırıldı: teker kayması, jiroskop ve kamera gürültüsü, kameranın nesneleri %6 kaçırması, eğik yüzeyden yankı vermeyen ultrasonik, rastgele robot, kutu ve engel yerleşimi. Kartın, ön kenarın önü en açık kenara konduğu varsayıldı. Sonuçlar, ayar yaparken **hiç kullanılmamış** 500'er sahadan:

| Durum | Kusursuz (3 kutu kurallara uygun, çarpma ve sahadan çıkma yok) | Ortalama süre |
|---|---|---|
| 4×4 m, engelsiz | 495 / 500 | 1.8 dk |
| 4×4 m, 1 m engel, sarı silindirli | **483 / 500** | 2.3 dk |
| 4×4 m, 1 m engel, telefonla haritalanmış | 486 / 500 | 1.9 dk |
| 4×4 m, 1 m engel, silindirsiz | 414 / 500 | 4.6 dk |
| 4×4 m, 2 m engel | 367 / 500 | 4.1 dk |
| 3×3 m, engelsiz | 493 / 500 | 1.6 dk |
| 3×3 m, 1 m engel | **304 / 500** | 4.7 dk |
| 3×3 m, 2 m engel | 33 / 500 | |

**Bozulmuş koşullarda** (4×4 m, 1 m engel, 500 saha): kamera nesneleri %25 kaçırırsa 467, kalibrasyon ±%5 hatalıysa 451, ±%10 hatalıysa 414. Kalibrasyonu özenle yapmak önemli.

**3×3 m'de** başarıyı en çok ön kenarın önündeki boşluk belirliyor: 35 cm'den azsa neredeyse hiç başaramıyor, 45 cm'den fazlaysa çoğunlukla başarıyor. Kartı buna göre koyun.

**Mega'nın hız sınırı:** yol planlama bilgisayarda anında biter. Mega'da tek planlamanın tipik ~0.5 s, en fazla ~1 s süreceği tahmin ediliyor (bu sırada robot durur, DURDUR çalışır). 3×3 m'de görev başına toplam ~10 s eklenebilir.

**Uzaktan durdurma:** görevin rastgele anlarında 550 kez DURDUR denendi, 550'sinde de robot durdu. Komut Mega'ya ulaştıktan sonra motorların kesilmesi en fazla 35 ms sürdü. WiFi gecikmesi ve tekerlerin kayması buna dahil değil; kamera cevap vermiyorsa ~0.1 s eklenebilir. Gerçek robotta ölçülmeli.

**Zayıf nokta engel.** Sanal sahada ışık, parlama, eksik algılama, eğik yüzeyden dönmeyen ultrasonik ve kutuya takılan çatal **yok**. Gerçek başarı bundan düşük olabilir; bu sayılar bir garanti değil, kodun mantığının çalıştığının göstergesi.

---

## 14. Sık değiştirilen ayarlar (`ayarlar.h`)

| Ayar | Varsayılan | Ne zaman |
|---|---|---|
| `HIZ_NORMAL`, `HIZ_YAVAS`, `HIZ_INCE` | 70, 45, 35 | Güvenilir çalışınca artırın. Tekerler dönmüyorsa `PWM_MIN` ya da `HIZ_INCE`'yi artırın |
| `HIZ_MANUEL` | 60 | Telefondan sürüşte en yüksek hız |
| `BIRAKMA_ARALIK_MM` | 140 | Kutu merkezleri arası. 110-170 arasında kalmalı |
| `SERIT_TOLERANS_MM` | 8 | Robot çizgide çok tekrar yapıyorsa artırın |
| `ENGEL_MESAFE_CM` | 32 | Engelin yeri bilinmezken: engele çok yaklaşıyorsa artırın |
| `ENGEL_HARITALI_CM`, `ENGEL_HARITALI_DOLU_CM` | 18, 25 | Engelin yeri haritadayken (duvarlara takılmamak için daha kısa) |
| `KACINMA_YANA_MM`, `KACINMA_ILERI_MM` | 350, 450 | Engelin etrafından dolaşma adımları |
| `KACINMA_GERI_DOLU_MM` | 220 | Taşınan kutu dönerken engele değiyorsa artırın |
| `ENGEL_PAY_MM`, `ENGEL_PAY_DOLU_MM` | 290, 430 | Yol planlarken engelden uzak durulacak mesafe (boş / kutu taşırken). Dar yerde kod kendisi %30'a kadar küçültür |
| `DONUS_YARICAP_MM`, `DONUS_YARICAP_DOLU_MM` | 225, 370 | Dönmeden önce engelden en az bu kadar uzaklaşır. Robotunuz büyükse artırın |
| `ALAN_BEKLEME_MM` | 320 | Alana girmeden önce durulan noktanın çizgiye uzaklığı |
| `UC_YUKSEK_K` | 27000 | Sarı silindirin mesafe sabiti (kalibrasyon 16) |
| `ARKA_SENSOR_VAR` | 1 | Arka sensörleri takmadıysanız 0 |
| `ALAN_DERINLIK_MM`, `ALAN_YARI_GENISLIK_MM` | 500, 250 | Alan 50×50 cm değilse **ölçüp yazın** |
| `ISARET_GENISLIK_MM` | 150 | Kart 15 cm değilse |
| `KESIF_ILERI_MM` | 700 | Saha küçükse azaltın |
| `GOREV_SURESI_MS` | 600000 | Süre sınırı |

---

## 15. Sorun giderme

Ayrıntısı README'de: [Sorun giderme](README.md#sorun-giderme)

---

## 16. Bilinen riskler

- **Kod gerçek robotta denenmedi.** Kalibrasyon değerleri tahmini.
- **Engel ve dar saha** en zayıf nokta ([bölüm 13](#13-simülasyon-sonuçları)). 3×3 m'de başarı %61.
- **Mega'da yol planlama** bilgisayardakinden yavaş; gerçek süre ölçülmeli.
- **Döndürülmüş kutular:** kutu robota çapraz duruyorsa çatal ayaklara çarpabilir. Bu durum simülasyonda yok.
- **Duvar dibindeki kutular** zor alınır.
- **Kamera:** HuskyLens'in kartın enini ve boyunu ne kadar kararlı ölçtüğü gerçek kartla denenmeli; alan bulma buna dayanıyor.
- **Işık ve kırmızı nesneler:** gösterim odasında yeniden eğitin, saha çevresinde kırmızı eşya bırakmayın.
- **WiFi koparsa uzaktan durdurma çalışmaz**, görev sürer. Geriye güç anahtarı kalır.
- **Manuel haritalama** hocanın cevabına bağlı.
