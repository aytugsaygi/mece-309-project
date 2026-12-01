# MECE-309 Otonom Araç: Kurulum ve Kullanım Rehberi

Elinizde parçalar ve boş bir gövde varken başlayın, sırayla gidin. Sonunda robot görevi yapmaya hazır olur.

| # | Adım | Bölüm |
|---|---|---|
| 1 | Kuralları ve parçaları kontrol edin | [1](#1-görev-kuralları), [2](#2-malzemeler) |
| 2 | Bilgisayarı kurun, kodu derleyin (robot gerekmez) | [3](#3-bilgisayara-kurulacaklar), [4](#4-kodu-derleme-ve-yükleme) |
| 3 | Parçaları gövdeye yerleştirin | [5](#5-parçaların-yeri) |
| 4 | Gücü bağlayın, voltajları ölçün | [6](#6-güç-bağlantısı) |
| 5 | Kabloları bağlayın | [7](#7-kablo-bağlantıları) |
| 6 | Mavi kartı ve yeşil şeridi hazırlayın, HuskyLens'i eğitin | [8](#8-mavi-kart-ve-yeşil-şerit), [9](#9-huskylens-eğitimi) |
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
| TCRT5000, 4 pinli (AO çıkışlı) | 2 | Siyah bant |
| HC-SR04 | 2 | Engel ve duvar |
| HuskyLens | 1 | Kutu, kart ve engel şeridi |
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
| D9 | L298N IN4 | | A0 | Sol TCRT5000 AO |
| D10 | L298N ENB | | A1 | Sağ TCRT5000 AO |
| D11 | MG996R sinyal | | VIN | Pil + |

Pin değiştirirseniz `ayarlar.h`'yi güncelleyin. Enkoderler kesme pininde (2, 3), ENA/ENB PWM pininde kalmalı. Görseller [`gorseller/kaynak/ciz.js`](gorseller/kaynak/ciz.js) ile üretilir.

---

## 8. Mavi kart ve yeşil şerit

![Alan, kart ve engel](gorseller/10-alan-ve-engel.png)

- **Mavi kart zorunlu.** Alanın bandı da sınır gibi siyah olduğu için robot ikisini kartla ayırır. Alanın yönünü kartın **en-boy oranından**, yana uzaklığını kartın görüntüdeki yerinden ölçer. Bu yüzden kart **15 × 10 cm, düz, dik ve arka kenarın tam ortasında** olmalı.
- **Yeşil şerit** engelin üstünde boydan boya olsun. Ultrasonik, ince ve eğik duran engeli kaçırabilir.

---

## 9. HuskyLens eğitimi

1. **General Settings → Protocol Type → I2C**, sonra **Save & Return**.
2. **Color Recognition** moduna geçin, fonksiyon düğmesine uzun basıp **Learn Multiple**'ı açın, kaydedin.
3. Artıyı **kırmızı kutuya** tutup öğrenme düğmesini basılı tutun, bırakın → **ID1**. Geri sayım bitmeden öğrenme düğmesine kısa basın.
4. Aynı şekilde **mavi kart** → **ID2**, sonra **yeşil şerit** → **ID3**.
5. Fonksiyon düğmesine basıp bitirin. Kutu ID1, kart ID2, şerit ID3 görünmeli.

Düğme sırası ekrandaki yazılarla uyuşmazsa ekrandakini izleyin. Gösterim odasının ışığında eğitin; ışık değişirse yeniden eğitin.

---

## 10. Kalibrasyon

`CALISMA_MODU 1` ile yükleyin, Seri Monitör'ü **115200 baud** açın. Robotu düz zemine koyup açın ve **ilk 3 saniye dokunmayın** (zemin ve jiroskop ölçülür). "Jiroskop hazir" yazmalı.

| # | Komut | Ne yapılır | Değişecek ayar |
|---|---|---|---|
| 1 | `m` | Tekerler sırayla ileri/geri döner | Ters dönen için `SOL_/SAG_MOTOR_TERS = true` |
| 2 | `e` | Tekerleri elle çevirin, tur başına ~40 değişmeli. Artması ya da azalması önemli değil | Değişmiyorsa kablo ve disk |
| 3 | `j` | Robotu elle **sola** çevirin, açı artmalı | Azalıyorsa `JIRO_TERS = true` |
| 4 | `f` | 500 mm gider, metreyle ölçün | `TEKER_CAP_MM = eski × ölçülen / 500` |
| 5 | `d` | 360° döner, gerçek açıyı ölçün. İlk 2-3 dönüşte frenin kaymasını öğrenir, sonrakini ölçün | `JIRO_CARPAN = eski × gerçek / 360` |
| 6 | cetvel | Teker arası, çizgi sensörü ve kameranın teker eksenine uzaklığı | `TEKER_ARASI_MM`, `CIZGI_ONDE_MM`, `KAMERA_ONDE_MM` |
| 7 | `s20`, `s70` … | Servo açıları | `FORK_ALT_DERECE`, `FORK_UST_DERECE` |
| 8 | `i` | Sensörü zemine ve banda tutun | `IR_ESIK_FARK` = farkın yarısı |
| 9 | `u` | Çatalda kutu varken ölçün | Okunan değer `TASIMA_KOR_CM`'den küçük olmalı |
| 10 | `k` | Kutu tam karşıda, kameradan 50 cm | `KUTU_MESAFE_K = w × 500` |
| 11 | `k` | Kart tam karşıda, kameradan 100 cm | `ISARET_MESAFE_K = w × 1000`, `ISARET_YUKSEK_K = h × 1000` |
| 12 | `k` | Kutu 100 cm ileride ve 30 cm **sağda** | `KAMERA_DERECE_PIKSEL = 16.7 / (x − 160)` |
| 13 | `k` | Kutu çatal ucunun ~3 cm önünde | `KUTU_YAKIN_GENISLIK` = w. Çatalın tam girmesi için kalan yol `SON_ITIS_MM` |
| 14 | `k` | Çizgi sensörleri alanın ön çizgisinde | `ISARET_YAKIN_GENISLIK` = kart w × 0.8 |
| 15 | `k` | Çatalda kutu var, engel **kutunun 15 cm önünde** | `ENGEL_YAKIN_ALT_Y` = ENGEL satırındaki `alt_y` |

Her değişiklikten sonra kodu yeniden yükleyin. **11, 12 ve 6. adımlar boşluk hassasiyetini doğrudan etkiler**, özenle yapın.

**Yedek modlar:** enkoder bozulursa `ENKODER_VAR 0` (4. adımda `TAM_HIZ_MM_S = eski × ölçülen / 500`, dolu pille). Jiroskop bozulursa `JIROSKOP_VAR 0` (5. adımda `TEKER_ARASI_MM = eski × 360 / gerçek`). Jiroskop çalışırken koparsa kod kendiliğinden enkodere geçer.

---

## 11. Telefon kumandası

1. D1 mini'ye `wifi_kumanda`, Mega'ya `CALISMA_MODU 2` yükleyin.
2. Robotu düz zemine koyup açın, 3 saniye dokunmayın.
3. iPhone'da **Ayarlar → Wi-Fi → MECE309-Robot**. "İnternet bağlantısı yok" uyarısında bağlı kalın.
4. **Chrome**'da **http://192.168.4.1** açın (başında `http` olsun). Chrome "yerel ağdaki cihazlara bağlanmak istiyor" diye sorarsa **İzin Ver** deyin. Sormadıysa ve sayfa açılmıyorsa: **Ayarlar → Gizlilik ve Güvenlik → Yerel Ağ → Chrome**'u açın. Yine olmazsa hücresel veriyi kapatın.
5. **Ayarlar → Ekran ve Parlaklık → Otomatik Kilit → Hiçbir Zaman** yapın. Ekran kilitlenirse DURDUR'a basamazsınız.

Safari, Android ve bilgisayardaki Chrome da çalışır. Bilgisayarda **ok tuşları** sürer, **boşluk tuşu** DURDUR'dur.

### Görev sırasında kontrol

| Ne yaparsanız | Ne olur |
|---|---|
| **DURDUR** | Robot ne yapıyor olursa olsun hemen durur, kontrol size geçer. Bağlı **her** telefon basabilir |
| **Kolu oynatmak** | Aynı şekilde kontrol size geçer ve robot kolu izler |
| **Göreve devam et** | Onay sorar. Çatalda kutu varsa alana, yoksa yeni kutuya gider. Kaydedilen harita korunur |
| **Görevi bitir** | Manuel modda kalır |
| **Hiçbir şey yapmamak** | Robot durdurulduktan sonra kendiliğinden **asla** devam etmez |

Durdurduktan sonra robotu telefondan sürebilir, çatalı oynatabilirsiniz. Devam etmeden önce **"Çatalda kutu"** ve **"Bırakılan"** değerlerinin doğru olduğuna bakın, yanlışsa düğmeleriyle düzeltin. Robotu **elle kaldırıp taşımayın**, konumunu kaybeder. 10 dakikalık süre durdurulmuşken de işler.

### Bağlantı koparsa

| Durum | Ne olur | Neden |
|---|---|---|
| **Görev sürüyor** | Robot göreve **devam eder** | Kararları kendisi veriyor, telefona ihtiyacı yok |
| **Telefondan sürüyorsunuz** | Robot **durur** (~0.4-0.8 s) | Durmasa son komutu ("ileri") uygulamaya devam eder ve çarpar |

### Sahayı haritalama (hoca izin verirse)

| Düğme | Önce ne yapmalı |
|---|---|
| **Alanı kaydet** | Alanın **ön kenarına**, karta bakacak şekilde, çizgiye ~10 cm kala durun. Robot çizgiye hizalanır, kaydeder, geri çekilir |
| **Kutuyu kaydet** | Kutu kamerada görünsün, ~50 cm uzakta. Her kutu için tekrarlayın |
| **Engel 1. uç / 2. uç** | Engelin ucu, teker ekseninin **25 cm önünde** olacak şekilde durun |
| **Haritayı sil** | Baştan başlamak için |
| **Görevi başlat** | Robot haritayla otonom göreve geçer. DURDUR her an çalışır |

> Haritalamadan sonra robotu **elle taşımayın, kapatmayın.** Konumunu kaybeder, harita geçersiz olur.

---

## 12. Görevi çalıştırma

1. `CALISMA_MODU 2` yükleyin (ya da açılınca hemen başlasın isterseniz `0`), USB'yi çıkarın.
2. Robotu çizginin üstüne değil, düz zemine koyun.
3. Anahtarı açın, 3 saniye dokunmayın.
4. Chrome'da kumanda sayfasını açın, sensör değerlerinin geldiğini görün ve **DURDUR'u bir kez deneyin**.
5. Mod 2'de **Görevi başlat**'a basın. Telefonun ekranı açık, parmağınız DURDUR'un yanında olsun.
6. WiFi kopmuşsa tek çare güç anahtarı. Anahtarı gövdenin **arkasına, çataldan ve tekerlerden uzağa**, kolay basılacak yere takın.

**LED:** hızlı yanıp sönme = HuskyLens bekleniyor, sürekli = kutu taşıyor, yavaş yanıp sönme = görev bitti.

![Akış](gorseller/11-akis.png)

- **İlk kutuda** robot kartın karşısına geçer, ön çizgiye iki kez hizalanır ve alanın yerini öğrenir.
- **Her kutuda** şeridin karşısına geçer, çizgiye dik girer, yana sapmasını karttan ölçer, 8 mm'den fazlaysa geri çıkıp tekrar girer.
- **Çizgiye hizalanma:** bant geniş olduğu için iki sensörün de bantta olması yetmez (20°'ye kadar eğik kalabilir). Robot bandın ön kenarından geri çıkıp tekrar girer.
- **Engel:** yana çekilir, yol açılınca engeli geçer. Haritada varsa baştan dolaşır.
- **Çatal boş kaldıysa** (kutu yerde kaldıysa) görüntüden anlayıp tekrar dener.

---

## 13. Simülasyon sonuçları

Kod **gerçek robotta denenmedi**. Aynı kod bilgisayarda, 4×4 m sanal sahada çalıştırıldı (teker kayması, jiroskop ve kamera gürültüsüyle, 1 m engel, rastgele yerleşim). Ayar yaparken kullanılmayan 40 sahadaki sonuç:

| Durum | Kusursuz (3 kutu kurallara uygun, çarpma ve saha dışına çıkma yok) | 3 kutu alanda |
|---|---|---|
| Engelsiz, haritasız | 37 / 40 | 37 / 40 |
| Engelli, haritasız | **27 / 40** | 33 / 40 |
| Engelli, haritalı | **31 / 40** | 36 / 40 |

3 kutunun bırakıldığı denemelerde ortalama süre engelsiz ~2, engelli haritasız ~3.5, engelli haritalı ~3.3 dakika. Birkaç sahalık farklar rastlantı düzeyindedir.

**Uzaktan durdurma:** görevin rastgele anlarında 680 kez DURDUR denendi, 680'inde de robot durdu. Komut Mega'ya ulaştıktan sonra motorların kesilmesi en fazla 32 ms sürdü. WiFi gecikmesi ve tekerlerin kayması buna dahil değil; kamera cevap vermiyorsa ~0.1 s eklenebilir. Gerçek robotta ölçülmeli.

**Zayıf nokta engel.** Sanal sahada ışık, parlama, eksik algılama, eğik yüzeyden dönmeyen ultrasonik ve kutuya takılan çatal **yok**. Gerçek başarı bundan düşük olabilir; bu sayılar bir garanti değil, kodun mantığının çalıştığının göstergesi. 3×3 m saha denenmedi.

---

## 14. Sık değiştirilen ayarlar (`ayarlar.h`)

| Ayar | Varsayılan | Ne zaman |
|---|---|---|
| `HIZ_NORMAL`, `HIZ_YAVAS`, `HIZ_INCE` | 70, 45, 35 | Güvenilir çalışınca artırın. Tekerler dönmüyorsa `PWM_MIN` ya da `HIZ_INCE`'yi artırın |
| `HIZ_MANUEL` | 60 | Telefondan sürüşte en yüksek hız |
| `BIRAKMA_ARALIK_MM` | 140 | Kutu merkezleri arası. 110-170 arasında kalmalı |
| `SERIT_TOLERANS_MM` | 8 | Robot çizgide çok tekrar yapıyorsa artırın |
| `ENGEL_MESAFE_CM` | 32 | Engele çok yaklaşıyorsa artırın |
| `KACINMA_YANA_MM`, `KACINMA_ILERI_MM` | 350, 450 | Engelin etrafından dolaşma adımları |
| `KACINMA_GERI_DOLU_MM` | 220 | Taşınan kutu dönerken engele değiyorsa artırın |
| `ENGEL_PAY_MM` | 280 | Haritalı çalışırken engelin ucundan ne kadar açıktan geçilecek |
| `ALAN_DERINLIK_MM`, `ALAN_YARI_GENISLIK_MM` | 500, 250 | Alan 50×50 cm değilse **ölçüp yazın** |
| `ISARET_GENISLIK_MM` | 150 | Kart 15 cm değilse |
| `KESIF_ILERI_MM` | 700 | Saha küçükse azaltın |
| `GOREV_SURESI_MS` | 600000 | Süre sınırı |

---

## 15. Sorun giderme

| Belirti | Çözüm |
|---|---|
| `HUSKYLENS.h: No such file` | Bölüm 3.3. Klasör yolu doğru mu? |
| Yükleme hatası | Kart ve port seçimi, Seri Monitör'ü kapatın, CH340 sürücüsü |
| LED sürekli hızlı yanıp sönüyor | HuskyLens: I2C ayarı, D20/D21 (T ve R ters olabilir), LM2596 5.0 V mu |
| "MPU6050 bulunamadi" | D20/D21 ve VCC. Robot yine çalışır ama dönüşleri daha az hassas olur |
| "Robotu kipirdatmayin" | Açılışta robota dokunmayın |
| Motorlar hep tam hızda | ENA/ENB jumper'larını çıkarın |
| Robot yerinde dönüyor | Bir motor ters: kalibrasyon 1 |
| Robot yanlış açıyla dönüyor, kendi etrafında dönüp duruyor | `JIRO_TERS`, `JIRO_CARPAN`: kalibrasyon 3 ve 5 |
| Servo kalkınca Mega resetleniyor | Servo XL4015'ten mi besleniyor, kondansatör takılı mı, GND ortak mı |
| Enkoder teker dururken sayıyor | DO-GND arasına 100 nF, `ENK_DEBOUNCE_US`'i artırın |
| Boş zeminde çizgi görüyor | `IR_ESIK_FARK`'ı artırın, sensörü 3-8 mm'ye indirin |
| Sınırı geçiyor | `IR_ESIK_FARK`'ı azaltın, hızı düşürün. Robotun **arkasında sensör yok**, geri giderken çizgiyi göremez |
| "Bu cizgi alan kenari degil" deyip duruyor | Kart ortada ve dik mi, `ISARET_*` ve `ALAN_*` ölçüleri doğru mu |
| "Alanin yeri kayboldu" | Kart taşınan kutunun üstünden görünüyor mu? Kamerayı yükseltin |
| Boşluklar yanlış | Kalibrasyon 11, 12 ve 6 |
| Çatal kutuya çarpıyor | Kalibrasyon 13, kamera tam ortada mı |
| Bıraktığı kutuyu geri alıyor | `ALAN_*` ölçüleri, `ALAN_PAY_MM`'i artırın |
| Telefonda "Mega'dan veri gelmiyor" | Mega mod 0 ya da 2'de mi (mod 1'de telefon çalışmaz), D18-D5 ve D19-D6 kabloları, dirençler, GND |
| Chrome'da sayfa açılmıyor | iPhone: Ayarlar → Gizlilik ve Güvenlik → **Yerel Ağ → Chrome** açık mı? `http://` yazın, hücresel veriyi kapatın, doğru ağa bağlı mısınız |
| Görev kendiliğinden "DURDURULDU" oldu | Kola dokunulmuş. Kol oynayınca kontrol telefona geçer |
| Devam edince robot yanlış işe başlıyor | "Çatalda kutu" ve "Bırakılan" değerlerini düzeltip yeniden devam edin |

---

## 16. Bilinen riskler

- **Kod gerçek robotta denenmedi.** Kalibrasyon değerleri tahmini.
- **Engel** en zayıf nokta (bölüm 13).
- **Döndürülmüş kutular:** kutu robota çapraz duruyorsa çatal ayaklara çarpabilir. Bu durum simülasyonda yok.
- **Duvar dibindeki kutular** zor alınır.
- **Kamera:** HuskyLens'in kartın enini ve boyunu ne kadar kararlı ölçtüğü gerçek kartla denenmeli; alan bulma buna dayanıyor.
- **Işık ve kırmızı nesneler:** gösterim odasında yeniden eğitin, saha çevresinde kırmızı eşya bırakmayın.
- **WiFi koparsa uzaktan durdurma çalışmaz**, görev sürer. Geriye güç anahtarı kalır.
- **Manuel haritalama** hocanın cevabına bağlı.
