# MECE-309 Otonom Araç

## 🚀 Hızlı kurulum: kodu karta yükleme

İki kart var: **Mega** robotu, **D1 mini** telefon bağlantısını çalıştırır. Her birine ayrı kod yüklenir. Resimli ve ayrıntılı anlatım aşağıdaki [Adım adım](#adım-adım) bölümünde.

### Kodu indirin

1. Bu sayfada yeşil **Code** → **Download ZIP**.
2. Zip'e sağ tıklayın → **Tümünü ayıkla**. Dosyaları zip'in içinden açmayın, klasör adlarını değiştirmeyin.

### Bilgisayarı hazırlayın (bir kez)

1. **Arduino IDE 2**'yi kurun: https://www.arduino.cc/en/software
2. Soldaki **Boards Manager**'dan **Arduino AVR Boards**'u kurun.
3. D1 mini için **File → Preferences → Additional boards manager URLs** kutusuna şunu yapıştırın, sonra Boards Manager'dan **esp8266**'yı kurun:
   ```
   https://arduino.esp8266.com/stable/package_esp8266com_index.json
   ```
4. **Library Manager**'dan **Servo**'yu kurun.
5. HuskyLens kütüphanesini elle kurun: https://github.com/HuskyLens/HUSKYLENSArduino → **Download ZIP** → ayıklayın. İçindeki `HUSKYLENS` klasörünü `Belgeler/Arduino/libraries` içine kopyalayın, IDE'yi kapatıp açın. Listedeki `HuskylensV2`'yi kurmayın.

### Mega'ya yükleyin

1. Pil anahtarı **kapalı**, Mega'yı USB ile takın.
2. `otonom_arac/otonom_arac.ino`'yu açın, üstteki **`ayarlar.h`** sekmesine geçin.
3. Robotun kendi değerlerini girin, **Ctrl+S** ile kaydedin. Repodaki değerler başlangıç değeridir:

   | Satır | Ne yazılacak |
   |---|---|
   | `CALISMA_MODU` | `1` test, `2` telefon, `0` açılınca görev |
   | `FORK_ALT_DERECE`, `FORK_UST_DERECE` | Çatalın alt ve üst açısı |
   | `IR_ESIK_FARK` | Çizgi sensörü eşiği |
   | `ENKODER_VAR`, `JIROSKOP_VAR`, `ARKA_SENSOR_VAR` | Takılıysa `1`, değilse `0` |

4. **Tools → Board → Arduino AVR Boards → Arduino Mega or Mega 2560**, sonra **Tools → Port**'tan Mega'nın portunu seçin.
5. **→** düğmesine basın, "Done uploading" yazmasını bekleyin.

> `CALISMA_MODU 0` yüklüyse robot pil açılınca birkaç saniye sonra **kendi başına yürür**. İlk yüklemede `1` kalsın.

### D1 mini'ye yükleyin

1. Pil kapalı, bu kez D1 mini'yi USB ile takın.
2. `wifi_kumanda/wifi_kumanda.ino`'yu açın, `AG_SIFRE` satırındaki şifreyi değiştirin (en az 8 karakter). Kendi şifrenizi GitHub'a göndermeyin.
3. Kart: **Tools → Board → esp8266 → LOLIN(WEMOS) D1 R2 & mini**. Portu seçin, **→** ile yükleyin.

### Kontrol edin

- **Mod 1:** Seri Monitör'ü **115200 baud** açın, kalibrasyon menüsü gelmeli.
- **Mod 2:** USB'yi çıkarın, pili açın. Telefonda `MECE309-Robot` ağına bağlanıp `http://192.168.4.1` adresini açın. Üstte "Manuel" yazmalı.

| Hata | Çözüm |
|---|---|
| `HUSKYLENS.h: No such file` | HuskyLens kütüphanesi yanlış klasörde, 5. adımı yeniden yapın |
| `cannot set com-state`, port görünmüyor | Mega'ya bağlı kabloları söküp başka USB kablosu ve girişi deneyin. Düzelmezse CH340 sürücüsünü eski sürüme alın |
| `timed out`, `not in sync` | Yanlış kart ya da port seçili |
| `Mega'dan veri gelmiyor` | Mega'da mod 2 yüklü mü, D1 mini kabloları ve ortak GND tamam mı |

---

## Proje

Robot rastgele bir noktadan başlar, 3 kırmızı kutuyu kamerayla bulur, forkliftle alır ve ~50×50 cm'lik bırakma alanına aralarında 1-7 cm boşlukla yan yana dizer. Ortadaki engelden ve saha sınırından kaçmaya çalışır. Telefondan sürülüp sahası haritalanabilir.

**Yeni başlıyorsanız [Adım adım](#adım-adım) bölümünden başlayıp sırayla inin.** Her adımda ne yapacağınız, ne görmeniz gerektiği ve olmazsa ne yapacağınız yazıyor.

**Önemli:** depo herkese açık. `wifi_kumanda.ino` içindeki WiFi şifresini yüklemeden önce değiştirin ve kendi şifrenizi GitHub'a göndermeyin.

## ✅ Yapmanız gerekenler

Hepsinin nasıl yapılacağı aşağıdaki [Adım adım](#adım-adım) bölümünde. Bu liste, hiçbir şeyi unutmamanız için.

**Hocaya sorun (cevaba göre nereye zaman harcayacağınız değişir)**
- [ ] Saha 3×3 m mi, 4×4 m mi? Bırakma alanı nerede duracak?
- [ ] Engelin ölçüsü ve yüksekliği ne? (Mail: 1 m × 5-10 cm. 19 Kasım tarihli Word dosyası: 1-2 m × 10-20 cm.)
- [ ] Telefonla manuel haritalama süreye dahil mi, robot sonra başka yere taşınacak mı?
- [ ] Uzaktan kumandanın serbest olduğunu mailde yazılı olarak teyit etsin.

**Hazırlayacaklarınız**
- [ ] Mat mavi kart, 15 × 10 cm, ayaklı: alanın arka kenarının ortasına, dik ([8. aşama](#8-huskylensi-eğitin))
- [ ] Mat yeşil şerit: engelin üstüne
- [ ] **İki sarı silindir** (~8 cm çap, 10 cm boy; sarı kâğıt sarılı rulo ya da bardak): engelin iki ucuna
- [ ] **Kartı, önündeki kenarda en az 1 m boşluk kalacak şekilde koyun.** Kartın karşısındaki kenar "ön kenar"dır ve robot kutuları oraya dizer. Ön kenar engele ya da duvara bakmasın.

**Robota yapacaklarınız**
- [ ] Pil yatağını ölçün: 7-8.4 V ([6. aşama](#6-gücü-hazırlayın))
- [ ] İki voltaj düşürücüyü hiçbir şey bağlamadan 5.0 V'a ayarlayın
- [ ] **Çatal kalkarken yatay kalmalı** (paralel kol ya da ray); servo koluna doğrudan bağlanırsa kutu düşer
- [ ] Robot kutuyla öne devrilmemeli: piller arkaya, gerekirse öne teker
- [ ] HuskyLens yerden en az 15 cm yukarıda, tam ortada
- [ ] **Arkaya ortaya bir çizgi sensörü (A2) ve bir ultrasonik (D26/D27) takın**, ikisi de elinizdeki yedeklerden. Takmayacaksanız `ayarlar.h`'de `ARKA_SENSOR_VAR 0` yapın
- [ ] Kabloları [7. aşamadaki](#7-parçaları-tek-tek-bağlayıp-deneyin) resimlere göre, **tek tek deneyerek** bağlayın

**Kod tarafında**
- [ ] Kodu GitHub'dan **yeniden indirin**: eski sürümde görev sırasında DURDUR yok
- [ ] `wifi_kumanda.ino`'daki WiFi şifresini değiştirin, kendi şifrenizi GitHub'a göndermeyin
- [ ] HuskyLens'e sırayla öğretin: ID1 kutu, ID2 engel, ID3 mavi kart, ID4 farklı renkli kutu, ID5 sarı silindir
- [ ] Kalibrasyonun 17 adımını yapın, bulduğunuz değerleri [tabloya](#değerlerinizi-buraya-not-edin) yazın
- [ ] Tekerler havadayken DURDUR'u 10 kez deneyin
- [ ] [Görev denemelerini](#11-görev-denemeleri) kolaydan zora yapın

---

## Sistem

![Sistemin genel görünümü](gorseller/00-genel.png)

## Durum (2 Aralık 2026)

| Konu | Durum |
|---|---|
| Parçalar | Alındı |
| Otonom görev (Mega) | Yazıldı, derleniyor, simülasyonda çalışıyor. **Gerçek robotta denenmedi** |
| Enkoder ve MPU6050 jiroskop | Kodda var |
| Telefon kumandası (D1 mini, WiFi, Chrome) | Yazıldı. Görev sırasında da açık: DURDUR, elle sürme, devam etme. **Gerçek kartta denenmedi** |
| Haritalama | Görev sırasında kendiliğinden: alan, görülen kutular, engelin uçları (sarı silindirlerden). Telefondan da yapılabilir, kalıcı kaydedilebilir, sayfada çizim olarak görünür |
| Yol planlama | Robot bilinen engelin, kutuların ve alanın etrafından planlı geçer |
| Arka sensörler | Kodda var (`ARKA_SENSOR_VAR 1`): yedek TCRT5000 ve HC-SR04 arkaya takılır |
| Kalibrasyon | **Yapılacak**, `ayarlar.h`'deki değerler tahmini |
| Kamera döndürme | Kodu yok, D12 ayrıldı |

Simülasyonda, hiç ayar yapılmamış 500'er sahada kusursuz tamamlama (3 kutu kurallara uygun, çarpma ve sahadan çıkma yok):

| Saha | Engelsiz | 1 m engel | 1 m engel, silindirsiz | 2 m engel |
|---|---|---|---|---|
| 4×4 m | %99 | **%97** | %83 | %73 |
| 3×3 m | %99 | **%61** | | |

3×3 m'de başarıyı belirleyen şey, alanın ön kenarının önündeki boşluk: 25 cm'den azsa robot kutuyla fiziken sığmıyor (bkz. [8. aşama](#8-huskylensi-eğitin)). Rastgele anlarda 550 uzaktan durdurmanın 550'si başarılı. Ayrıntılar ve sınırları: [Ek E](#ek-e-simülasyon-sonuçları).

**Hocaya sorulacak:** manuel haritalama süreye dahil mi, robot sonra taşınacak mı; engelin ölçüsü ve yüksekliği.

## Klasörler

| Klasör | İçerik |
|---|---|
| [`otonom_arac/`](otonom_arac/) | Arduino Mega kodu. Bütün ayarlar [`ayarlar.h`](otonom_arac/ayarlar.h) içinde |
| [`wifi_kumanda/`](wifi_kumanda/) | Wemos D1 mini kodu ve telefon sayfası |
| [`gorseller/`](gorseller/) | Bağlantı resimleri |

---

## Adım adım

Daha önce hiç Arduino kullanmadıysanız buradan başlayın. **Sırayı bozmayın:** her adımda tek bir şey ekleyip deniyoruz, böylece bir sorun çıktığında nerede olduğu belli oluyor. Bir adım çalışmadan sonrakine geçmeyin.

| Aşama | Ne yapacaksınız | Robot gerekli mi? |
|---|---|---|
| [1](#1-başlamadan-önce) | Temel bilgiler ve güvenlik | Hayır |
| [2](#2-kodu-githubdan-indirin) | Kodu indirin | Hayır |
| [3](#3-bilgisayarı-hazırlayın) | Bilgisayarı hazırlayın | Hayır |
| [4](#4-d1-miniyi-tek-başına-deneyin) | D1 mini ve telefon sayfası | Sadece D1 mini |
| [5](#5-megayı-tek-başına-deneyin) | Mega'ya kod yükleme | Sadece Mega |
| [6](#6-gücü-hazırlayın) | Pil ve voltaj düşürücüler | Güç parçaları |
| [7](#7-parçaları-tek-tek-bağlayıp-deneyin) | Parçaları tek tek bağlama | Evet |
| [8](#8-huskylensi-eğitin) | Kamerayı eğitme | Evet |
| [9](#9-kalibrasyon) | Kalibrasyon | Evet |
| [10](#10-telefonla-ilk-sürüş) | Telefonla ilk sürüş | Evet |
| [11](#11-görev-denemeleri) | Görev denemeleri | Evet |
| [12](#12-gösterim-günü) | Gösterim günü | Evet |

Kurallar, malzemeler, pin özeti, ayarlar, simülasyon sonuçları ve riskler sayfanın sonundaki [eklerde](#ek-a-görev-kuralları).

---

## 1. Başlamadan önce

### Sistem nasıl çalışıyor

(Resmi yukarıda, [Sistem](#sistem) bölümünde.)

- **Arduino Mega** robotun beyni. Sensörleri okur, motorları sürer, kararları verir.
- **D1 mini** telefonla Mega arasındaki tercüman. Kendi WiFi ağını yayar. **İnternet gerekmez**, ama telefonun robota yakın olması gerekir.
- **HuskyLens** kamera. Renkleri kendi içinde tanır, Mega'ya yalnızca "şu renk şurada" der.

### Küçük sözlük

| Kelime | Anlamı |
|---|---|
| **Pin** | Kartın kenarındaki, kablo takılan delik ya da iğne. Adı yanında yazar (`D5`, `A0`, `GND`) |
| **GND** | Eksi uç. **Bütün parçaların GND'si birbirine bağlı olmalı** |
| **VCC / 5V** | Parçanın artı besleme ucu |
| **VIN** | Mega'nın pilden beslenen giriş pini |
| **Derlemek** | Kodu kartın anlayacağı hâle çevirmek. IDE'de **✓** düğmesi |
| **Yüklemek** | Derlenen kodu karta göndermek. IDE'de **→** düğmesi |
| **Port (COM)** | Bilgisayarın karta verdiği numara, örneğin `COM5` |
| **Seri Monitör** | Kartın bilgisayara yazdığı mesajları gösteren pencere |
| **Jumper** | İki pimi birleştiren küçük plastik kapak |
| **Klemens** | Kabloları vidayla birleştirmeye yarayan parça |

### Multimetre ile gerilim ölçmek

1. Siyah prob **COM** deliğine, kırmızı prob **V** deliğine.
2. Düğmeyi **DC gerilim**e çevirin (V⎓), 20 V kademesine.
3. Kırmızıyı artıya, siyahı eksiye değdirin. Ekranda eksi sayı çıkarsa problar terstir.
4. Probların ucunu **birbirine değdirmeyin**, kısa devre olur.

### Güvenlik kuralları

- **Kablo takıp çıkarırken güç kapalı olsun:** hem anahtar kapalı hem USB çıkık.
- **Pilin artısı ile eksisini asla birbirine değdirmeyin.** Li-ion pil yanabilir.
- Duman, koku ya da ısınma olursa **hemen anahtarı kapatın**.
- Kod yüklerken ve ilk denemelerde **tekerler havada** olsun. Robotun altına kutu ya da kitap koyun.
- Pilleri yalnızca **2S Li-ion şarj aletiyle** şarj edin, şarjda başından ayrılmayın.

---

## 2. Kodu GitHub'dan indirin

1. https://github.com/aytugsaygi/mece-309-project adresini açın.
2. Yeşil **Code** düğmesi → **Download ZIP**.
3. İnen dosyaya sağ tıklayıp **Tümünü ayıkla** deyin. ZIP'in içindeyken dosya açmayın, çalışmaz.
4. Klasörde `otonom_arac` ve `wifi_kumanda` klasörlerini görmelisiniz. **Adlarını değiştirmeyin.**

> ⚠️ **Kod güncellenince:** ZIP'i yeniden indirirseniz `ayarlar.h` içindeki kalibrasyon değerleriniz **silinir**. Bulduğunuz değerleri [9. aşamadaki tabloya](#değerlerinizi-buraya-not-edin) not edin ve yeni dosyaya elle yazın. Eski `ayarlar.h` dosyasını yenisinin üstüne kopyalamayın, yeni ayarlar eksik kalır.

---

## 3. Bilgisayarı hazırlayın

### 3.1 Arduino IDE

1. https://www.arduino.cc/en/software → **Arduino IDE 2** → Windows sürümünü indirip kurun. Sürücü sorularına **Yükle** deyin.
2. Menüler İngilizceyse: **File → Preferences → Language → Türkçe**. Aşağıda iki adı da yazıyoruz.

### 3.2 Mega desteği

1. Soldaki **Kart Yöneticisi** (Boards Manager) simgesine basın.
2. **Arduino AVR Boards** yazın, **Yükle** (Install).

### 3.3 D1 mini desteği

1. **Dosya → Tercihler** (File → Preferences).
2. **Ek Kart Yöneticisi URL'leri** (Additional boards manager URLs) kutusuna yapıştırın, **Tamam** deyin:
   ```
   https://arduino.esp8266.com/stable/package_esp8266com_index.json
   ```
3. Kart Yöneticisi'nde **esp8266** yazın, **ESP8266 Community** olanı yükleyin. İndirme hata verirse birkaç kez daha deneyin.

### 3.4 Kütüphaneler

1. Soldaki **Kütüphane Yöneticisi** (Library Manager) → **Servo** → Arduino'nunkini yükleyin.
2. HuskyLens kütüphanesi elle kurulur. Listedeki **DFRobot_HuskylensV2'yi kurmayın**, bizim kamera için değil.
   1. https://github.com/HuskyLens/HUSKYLENSArduino → **Code → Download ZIP** → ayıklayın.
   2. Arduino IDE'de **Dosya → Tercihler**'i açın, **Sketchbook location** satırındaki klasöre gidin.
   3. İçinde `libraries` klasörü yoksa oluşturun.
   4. Ayıkladığınız klasörün **içindeki** `HUSKYLENS` klasörünü `libraries` içine kopyalayın.
   5. `libraries → HUSKYLENS → HUSKYLENS.h` dosyasını görüyorsanız doğru. Arduino IDE'yi kapatıp açın.

### 3.5 USB sürücüsü

Mega'yı USB ile takın. **Aygıt Yöneticisi → Bağlantı Noktaları (COM ve LPT)** altında yeni bir satır çıkmalı (çoğunlukla `USB-SERIAL CH340`). Çıkmıyorsa https://www.wch-ic.com/downloads/CH341SER_EXE.html adresindeki sürücüyü kurun.

---

## 4. D1 mini'yi tek başına deneyin

Robot gerekmez. D1 mini'yi **hiçbir kablo bağlı değilken** USB ile bilgisayara takın.

1. Arduino IDE → **Dosya → Aç** (File → Open) → `wifi_kumanda/wifi_kumanda.ino`.
2. **Şifreyi değiştirin.** Depo herkese açık, yazılı şifreyi herkes görebilir. Şu satırı bulup tırnak içini değiştirin (en az 8 karakter, Türkçe harf kullanmayın):
   ```cpp
   const char *AG_SIFRE = "robot309!";
   ```
3. **Araçlar → Kart → esp8266 → LOLIN(WEMOS) D1 R2 & mini**.
4. **Araçlar → Port** → D1 mini'nin portu. Hangisi olduğunu bilmiyorsanız kartı çıkarın, kaybolan port odur.
5. **✓** ile derleyin. İlk derleme birkaç dakika sürebilir.
6. **→** ile yükleyin. Sonunda `Hard resetting via RTS pin...` benzeri bir satır görürsünüz.
7. Telefonda **Ayarlar → Wi-Fi → MECE309-Robot**, belirlediğiniz şifre. "İnternet yok" uyarısında bağlı kalın.
8. Chrome'da **`http://192.168.4.1`** açın. iPhone'da Chrome yerel ağ izni isterse **İzin Ver** deyin.

✅ **Olması gereken:** siyah kumanda sayfası açılır, üstte **"Mega'dan veri gelmiyor"** yazar. Mega bağlı olmadığı için bu normaldir.

| Olmadıysa | Çözüm |
|---|---|
| Port görünmüyor | Kablo yalnızca şarj kablosu olabilir, başka kablo deneyin |
| `Failed to connect to ESP8266` | Kabloyu çıkarıp takın, portu yeniden seçin, tekrar yükleyin |
| Ağ listede yok | Yükleme bitti mi? D1 mini'nin reset düğmesine basın |
| Sayfa açılmıyor | iPhone: **Ayarlar → Gizlilik ve Güvenlik → Yerel Ağ → Chrome** açık mı? Adreste `http://` var mı? Hücresel veriyi kapatın |

---

## 5. Mega'yı tek başına deneyin

Mega'ya **hiçbir şey bağlı değilken** USB ile takın.

1. **Dosya → Aç** → `otonom_arac/otonom_arac.ino`. Üstte birçok sekme açılır, normaldir.
2. **Araçlar → Kart → Arduino AVR Boards → Arduino Mega or Mega 2560**, sonra portu seçin.
3. **✓** derleyin. `Sketch uses ... bytes` yazmalı. Sarı uyarılar HuskyLens kütüphanesindendir, önemsizdir.
4. **→** yükleyin.
5. **Araçlar → Seri Monitör** (Serial Monitor), sağ altta **115200 baud** seçin.

✅ **Olması gereken:** Birkaç kez `HuskyLens bekleniyor` yazar (kamera takılı değil). 10-15 saniye sonra vazgeçer, `MPU6050 bulunamadi` der ve menü gelir:

```
=== KALIBRASYON MENUSU ===
k : kamera bloklarini yazdir (5 s)
i : cizgi sensorleri (5 s)
u : ultrasonik (5 s)
...
```

Komut göndermek için üstteki kutuya harfi yazıp Enter'a basın. `h` menüyü tekrar gösterir.

| Olmadıysa | Çözüm |
|---|---|
| Anlamsız karakterler | Hız 115200 değil |
| `HUSKYLENS.h: No such file` | 3.4'ü yeniden yapın |
| `avrdude ... timed out / not in sync` | Yanlış kart ya da port |
| `access denied / port busy` | Seri Monitör'ü ya da öbür Arduino penceresini kapatın |

### Ayar değiştirmeyi öğrenin

Bütün ayarlar `ayarlar.h` sekmesinde. Örneğin çalışma modu:

```cpp
#define CALISMA_MODU 1
```

Sondaki sayıyı değiştirir, **Ctrl+S** ile kaydeder ve **yeniden yüklersiniz**. Yüklemeden değişiklik karta geçmez. `0` görev, `1` kalibrasyon, `2` telefon kumandası. **Şimdilik 1 kalsın.**

---

## 6. Gücü hazırlayın

![Güç](gorseller/01-guc.png)

Sırayla yapın ve her ölçümü not edin:

1. **Pil yatağı** (hiçbir yere bağlı değil): artı ile eksi arası **7-8.4 V** olmalı. 14-16 V çıkarsa **durun**, yatak pilleri 4S bağlıyordur.
2. **Sigorta ve anahtar:** pil (+) → sigorta → anahtar. Anahtar kapalıyken çıkış 0 V, açıkken pil gerilimi olmalı.
3. **XL4015:** yalnızca girişini bağlayın (IN+ ve IN−), çıkışı boş kalsın. Anahtarı açın, OUT+ ile OUT− arasını ölçerken vidayı çevirip **5.0 V**'a getirin. Ekranlı modelde ekrana değil multimetreye güvenin.
4. **LM2596:** aynısını yapın, **5.0 V**. Vidayı çok tur çevirmeniz gerekebilir.
5. Anahtarı **kapatın**. 1000 µF kondansatörleri iki düşürücünün çıkışına takın: **uzun bacak artıya, çizgili taraf eksiye**. Ters takılırsa patlar.
6. **Ortak GND:** pil −, L298N GND, Mega GND, XL4015 −, LM2596 − hepsi tek klemenste birleşsin.
7. **Mega:** pil (+) (anahtardan sonra) → **VIN pini**. DC jakı kullanmayın.
8. Kısa devre kontrolü: anahtar kapalıyken multimetreyi **bip** (süreklilik) kademesine alın, anahtardan sonraki artı hat ile GND arasına değdirin. **Sürekli ötüyorsa** kısa devre var, açmayın. Kondansatör yüzünden bir an ötüp susması normaldir.
9. Anahtarı açın. ✅ Mega'nın ışığı yanmalı, Mega'nın **5V** pini ile GND arası **4.8-5.2 V** olmalı.

---

## 7. Parçaları tek tek bağlayıp deneyin

Her parça için aynı sıra: **gücü kapat → resimdeki gibi bağla → kabloları ikinci kişi kontrol etsin → gücü aç → komutu gönder.** Modüllerin pin sırası değişebilir, **sıraya değil üstünde yazan isme** bakın.

Parçaları gövdeye nereye takacağınız:

![Yerleşim](gorseller/09-yerlesim.png)

- **Ön = çatalın olduğu taraf. Sol/sağ = robotun arkasından bakınca.**
- **Çatal paralel kol ya da rayla kalkmalı.** Servo koluna doğrudan bağlanırsa kalkarken döner, kutu eğilip düşer. Kalınlık 15 mm'den az, genişlik ~50 mm, ucu sivri olsun (kutunun kanalı 60 × 20 mm).
- **Robot yükle öne devrilmemeli.** Pilleri arkaya koyup kutuyla deneyin, devriliyorsa öne teker ekleyin.
- **HuskyLens** tam orta eksende, yerden en az 15 cm yukarıda, hafif aşağı bakar. Taşınan kutunun üstünden mavi kartı görebilmeli.
- **MPU6050** yatay ve sıkıca vidalı olsun.
- **Ön çizgi sensörleri** tekerleklerin önünde, aralarında ~10 cm, zeminden 3-8 mm yukarıda olsun.
- **Ön ultrasonikler** ön köşelerde, taşınan kutunun genişliğinin dışında, ~15° dışa dönük, yerden ~5 cm yukarıda olsun.
- **Arka çizgi sensörü ve arka ultrasonik** arkada, ortada, geriye bakacak şekilde.
- **Ölçün ve yazın:** teker ekseninden çizgi sensörüne, kameraya ve ön ultrasoniklere olan uzaklıklar ([9. aşama](#9-kalibrasyon), 6. ve 17. adım).

### 7.1 Motorlar

![Motor](gorseller/02-motor-surucu.png)

- L298N'de ENA ve ENB jumper'larını **çıkarın**, 5V-EN jumper'ı **kalsın**.
- **Tekerler havada.** Seri Monitör'den `m` gönderin.

✅ Sırayla `Sol ileri`, `Sol geri`, `Sag ileri`, `Sag geri` yazar ve o teker döner. "İleri" derken teker, robotu **çatal tarafına** götürecek yönde dönmeli.

| Olmadıysa | Çözüm |
|---|---|
| Ters dönüyor | Kabloya dokunmayın. `ayarlar.h`'de `SOL_MOTOR_TERS` ya da `SAG_MOTOR_TERS` → `true` |
| "Sol" derken sağ dönüyor | OUT1/OUT2 ile OUT3/OUT4 yer değiştirmiş |
| Hiç dönmüyor | Anahtar açık mı, L298N ışığı yanıyor mu, GND ortak mı, ENA/ENB doğru pimde mi |
| Vızıldıyor ama dönmüyor | Pil zayıf ya da `PWM_MIN` düşük (110 deneyin) |

> Bu modda (1) telefondan DURDUR **çalışmaz**. Durdurmak için anahtarı kapatın.

### 7.2 Enkoderler

![Enkoder](gorseller/03-enkoder.png)

`e` gönderin, tekerleri elle çevirin.

✅ `Enkoder sol=12 sag=0` gibi sayılar, çevirdiğiniz tekerin sayısı değişmeli. **Bir tam turda ~40.** Artması ya da azalması önemli değil.

| Olmadıysa | Çözüm |
|---|---|
| Hiç değişmiyor | Disk yuvanın içinden geçiyor mu, DO kablosu doğru pinde mi |
| Öbür teker sayıyor | D2 ile D3 yer değiştirmiş |
| Bir turda 40'tan çok fazla | DO ile GND arasına 100 nF kondansatör |

### 7.3 Jiroskop (MPU6050)

![I2C](gorseller/07-kamera-jiroskop.png)

Şimdilik yalnızca MPU6050'yi bağlayın. Mega'yı **kıpırdatmadan** yeniden başlatın (Mega'nın reset düğmesi).

✅ `Jiroskop hazir, sifir=31.6` benzeri bir satır (sayı farklı olabilir). Sonra `j` gönderip robotu elle **sola** çevirin: `Yon=` değeri **artmalı**.

| Olmadıysa | Çözüm |
|---|---|
| `MPU6050 bulunamadi` | SDA D20'de, SCL D21'de mi, VCC ve GND takılı mı, pinler lehimli mi |
| `Robotu kipirdatmayin` | Açılışta kıpırdadı, yeniden başlatın |
| Sola çevirince azalıyor | `JIRO_TERS` → `true` |

### 7.4 Çizgi sensörleri

![Çizgi](gorseller/05-cizgi-sensoru.png)

Üç sensör var: ikisi önde, biri arkada ortada (geri giderken çizgiyi görmek için). Arkayı yedek TCRT5000'inizle yapın.

`i` gönderin, sensörleri önce zemine, sonra siyah banda tutun.

✅ `IR sol=201 (zemin 198) sag=204 (zemin 198) arka=199 (zemin 197) cizgi: 0 0` gibi satırlar. Arka sensörü de banda tutunca `arka=` değeri değişmeli. Siyah bantta sayı **belirgin değişmeli** (en az 200-300) ve sondaki `0`, `1` olmalı. Parçayı bağladıktan sonra Mega'yı **sensörler zemindeyken** yeniden başlatın, zemin değeri o an ölçülür.

| Olmadıysa | Çözüm |
|---|---|
| Sayı hiç değişmiyor | DO'ya takılmış olabilir, **AO** olmalı |
| Çok az değişiyor | Sensörü zemine 3-8 mm yaklaştırın |
| Sol ile sağ ters | A0 ile A1 yer değiştirmiş |
| Arka sensör takmayacaksanız | `ayarlar.h`'de `ARKA_SENSOR_VAR 0` (arka ultrasonik için de geçerli). Robot geri giderken körleşir; simülasyonda sahadan çıkmalar artıyor |

### 7.5 Ultrasonik sensörler

![Ultrasonik](gorseller/06-ultrasonik.png)

Üç sensör: ön köşelerde iki, arkada ortada bir (elinizdeki 6 sensörden). `u` gönderin, elinizi önce öne, sonra arkaya 20 cm'ye koyun.

✅ `US sol=20 cm sag=999 cm arka=999 cm` gibi. **999 = 1 metreye kadar bir şey yok**, hata değil.

| Olmadıysa | Çözüm |
|---|---|
| Hep 999 | TRIG ile ECHO ters olabilir, VCC 5V'ta mı |
| Sol ile sağ ters | D22/D23 ile D24/D25 yer değiştirmiş |
| Arka hep 999 | D26 TRIG, D27 ECHO mu |

### 7.6 HuskyLens

Resim 7.3'teki ile aynı. **LM2596'nın 5.0 V olduğunu bir daha ölçün**, sonra bağlayın. Önce kamerada **General Settings → Protocol Type → I2C → Save & Return** yapın.

✅ Mega'yı yeniden başlatınca artık `HuskyLens bekleniyor` yazmamalı. `k` gönderince `(blok yok)` yazması normal, henüz eğitmediniz.

| Olmadıysa | Çözüm |
|---|---|
| `HuskyLens bekleniyor` sürüyor | Protokol I2C mi, yeşil D20'de mavi D21'de mi, GND ortak mı |
| Ekranı yanmıyor | Besleme yok, LM2596 çıkışını ölçün |

### 7.7 Çatal servosu

![Servo](gorseller/04-servo.png)

> ⚠️ Servo, güç gelince **70°'ye** gider. **Çatalı servoya henüz vidalamayın**, yoksa mekanizmayı zorlayabilir.

1. `s90`, sonra `s45` gönderin, servo dönmeli.
2. `s70` gönderip çatalı **yukarıda** olacak şekilde takın.
3. `s65`, `s60`, `s55` ... diye küçük adımlarla çatalın alt konumunu bulun.

✅ Servo titremeden gitmeli, Mega resetlenmemeli (menü yeniden yazılıyorsa resetlenmiştir: servo XL4015'ten mi besleniyor, kondansatör takılı mı).

### 7.8 D1 mini

![D1 mini](gorseller/08-d1-mini.png)

1. 1 kΩ ve 2 kΩ dirençleri resimdeki gibi bağlayın. Direnç renkleri: **1 kΩ** kahverengi-siyah-kırmızı, **2 kΩ** kırmızı-siyah-kırmızı (4 bantlı). 5 bantlıysa multimetreyle ölçün.
2. D1 mini'yi bağlamadan önce, Mega açıkken iki direncin birleştiği nokta ile GND arasını ölçün: **3.2-3.4 V** olmalı. 5 V ise bağlamayın, dirençler yanlıştır.
3. `ayarlar.h`'de `CALISMA_MODU 2` yapıp Mega'ya yükleyin.
4. Telefondan sayfayı açın.

✅ Üstte **"Manuel"** yazmalı ve sensör değerleri akmalı.

| Olmadıysa | Çözüm |
|---|---|
| `Mega'dan veri gelmiyor` | Mod 2 yüklü mü, D18 → D5 ve D6 → D19 doğru mu, GND ortak mı |
| Değerler geliyor ama düğmeler çalışmıyor | D18 → D5 hattı sağlam, D6 → D19 kablosu kopuk olabilir |

---

## 8. HuskyLens'i eğitin

Önce kartı, şeridi ve iki sarı silindiri hazırlayın:

![Alan ve engel](gorseller/10-alan-ve-engel.png)

- **Mavi kart (zorunlu):** alanın bandı da sınır gibi siyah olduğu için robot ikisini karttan ayırır, alanın yönünü ve ortasını da karttan ölçer. Kart **15 × 10 cm, düz, dik ve arka kenarın tam ortasında** olmalı.
- **Kartı hangi kenara koyacağınızı siz seçersiniz. Kartın karşısındaki kenar "ön kenar" olur ve robot kutuları oraya dizer.** Ön kenarın önünde **en az 1 m boşluk** olsun, engele ve duvara bakmasın. Simülasyonda en çok bu belirledi başarıyı: arada 25 cm'den az boşluk kalınca robot, kutuyla birlikte (~37 cm) fiziken sığmıyor.
- **Sarı silindirler (önerilir):** engelin iki ucuna birer tane. Çap ~8 cm, yükseklik 10 cm; sarı kâğıda sarılmış bir rulo ya da bardak olur. Silindir her yönden aynı göründüğü için kamera uçların yerini ölçer, robot engeli haritaya işler ve etrafından **planlı** geçer. Simülasyonda başarıyı %83'ten %97'ye çıkardı. Engelin rengi sarıya yakınsa başka bir renk seçin, kırmızı ve maviden uzak olsun.
- **Yeşil şerit:** engelin üstünde, silindirlerin arasında.

### Öğretme sırası

Sıra yanlış olursa baştan öğretin: **önce kutu, sonra engel, sonra alan kartı, sonra farklı renkli kutu, en son (varsa) silindir.**

| ID | Ne | `ayarlar.h` |
|---|---|---|
| 1 | Alınacak kutu | `KUTU_ID_A` |
| 2 | Engel | `ENGEL_ID` |
| 3 | Bırakma alanı kartı. **Öğretilmezse robot kutuyu nereye bırakacağını bulamaz** | `ISARET_ID` |
| 4 | Farklı renkli kutu. O da ID1 görünüyorsa öğretmeyin | `KUTU_ID_B` |
| 5 | Engelin uçlarındaki silindirler (isteğe bağlı) | `UC_ID` |

1. **General Settings → Protocol Type → I2C**, sonra **Save & Return**.
2. Kullanacağınız moda geçin, fonksiyon düğmesine uzun basıp **Learn Multiple**'ı açın, kaydedin.
3. Artıyı nesneye tutup öğrenme düğmesiyle öğretin, geri sayım bitmeden düğmeye tekrar basıp sıradakine geçin.
4. `ayarlar.h`'deki `HUSKY_MOD` satırı öğrettiğiniz modla **aynı** olsun. Robot açılışta kamerayı bu moda alır, öğretilen ID'ler moda özeldir.

**Hangi mod?** `ALGORITHM_COLOR_RECOGNITION` kullanıyoruz: kutuları renginden tanır, konumunu ve boyutunu verir. Object Recognition yalnızca kendi hazır listesindeki nesneleri tanır. Object Classification ise konum vermez, robot onunla kutuya gidemez.

**Hepsi ID1 çıkıyorsa** Learn Multiple kapalıdır ya da kaydedilmemiştir (**Save & Return → Yes**).

Gösterim odasının ışığında eğitin. Işık değişirse yeniden eğitin.

✅ Mod 1'de `n` gönderin: kameranın gördüğü her şey ID'siyle yazılır (`ID=1 x=160 y=120 w=59 h=59`). Her nesneyi farklı uzaklık ve açılardan tek tek gösterin, hep doğru ID gelmeli. Sonra `k` gönderin: kutular `KUTU id=1` ya da `KUTU id=4`, engel `ENGEL`, kart `ISARET` diye çıkmalı. `x` yatay yer (160 orta), `w` genişlik, `h` yükseklik.

---

## 9. Kalibrasyon

Adımları **sırayla** yapın. Tablodaki sol sütun adım numarası, ikinci sütun Seri Monitör'e yazacağınız harf.

`CALISMA_MODU 1` ile yükleyin, Seri Monitör'ü **115200 baud** açın. Robotu düz zemine koyup açın ve **ilk 3 saniye dokunmayın** (zemin ve jiroskop ölçülür). "Jiroskop hazir" yazmalı.

| # | Komut | Ne yapılır | Değişecek ayar |
|---|---|---|---|
| 1 | `m` | Tekerler sırayla ileri/geri döner | Ters dönen için `SOL_MOTOR_TERS` ya da `SAG_MOTOR_TERS` → `true` |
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
| 15 | `k` | Çatalda kutu var, engel **kutunun 15 cm önünde** | `ENGEL_YAKIN_ALT_Y` = ENGEL satırındaki `alt_y`. Engelin tamamı öğretildiyse ~195, yalnız şerit öğretildiyse ~125 |
| 16 | `k` | Sarı silindir tam karşıda, kameradan 100 cm | `UC_YUKSEK_K` = SILINDIR satırındaki `h` × 1000 |
| 17 | cetvel | Ön ultrasoniklerin teker eksenine göre yeri | `US_ONDE_MM` (ileri), `US_YANDA_MM` (orta eksenden yana) |

Her değişiklikten sonra kodu yeniden yükleyin. **11, 12 ve 6. adımlar boşluk hassasiyetini doğrudan etkiler**, özenle yapın.

**Yedek modlar:** enkoder bozulursa `ENKODER_VAR 0` (4. adımda `TAM_HIZ_MM_S = eski × ölçülen / 500`, dolu pille). Jiroskop bozulursa `JIROSKOP_VAR 0` (5. adımda `TEKER_ARASI_MM = eski × 360 / gerçek`). Jiroskop çalışırken koparsa kod kendiliğinden enkodere geçer.

### Yaparken

Yere bant yapıştırıp metreyle ölçün. USB kablosu yetmiyorsa komutu gönderip kabloyu elinizde taşıyın, **çıkarmayın** (pil bağlı olduğu için robot çalışmaya devam eder ama çıktıyı göremezsiniz).

### Örnek hesaplar

**Adım 4, mesafe.** `f` gönderdiniz, robot 500 mm yerine **520 mm** gitti. `TEKER_CAP_MM` 65.0 idi:
```
65.0 × 520 / 500 = 67.6   →   const float TEKER_CAP_MM = 67.6;
```

**Adım 5, dönüş.** `d` gönderdiniz, robot 360° yerine **350°** döndü. `JIRO_CARPAN` 1.000 idi:
```
1.000 × 350 / 360 = 0.972   →   const float JIRO_CARPAN = 0.972;
```

**Adım 8, çizgi.** Zeminde 200, bantta 800 okudunuz:
```
(800 − 200) / 2 = 300   →   const int IR_ESIK_FARK = 300;
```

**Adım 10, kutu mesafesi.** Kutu kameradan 50 cm uzakta, `w=54` okudunuz:
```
54 × 500 = 27000   →   const float KUTU_MESAFE_K = 27000.0;
```

Ondalıkta **nokta** kullanın (67.6), virgül değil. Satır sonundaki **noktalı virgülü** silmeyin.

### Değerlerinizi buraya not edin

| Ayar | Bulduğunuz değer | Ayar | Bulduğunuz değer |
|---|---|---|---|
| `SOL_MOTOR_TERS` | | `IR_ESIK_FARK` | |
| `SAG_MOTOR_TERS` | | `TASIMA_KOR_CM` | |
| `JIRO_TERS` | | `KUTU_MESAFE_K` | |
| `TEKER_CAP_MM` | | `ISARET_MESAFE_K` | |
| `JIRO_CARPAN` | | `ISARET_YUKSEK_K` | |
| `TEKER_ARASI_MM` | | `KAMERA_DERECE_PIKSEL` | |
| `CIZGI_ONDE_MM` | | `KUTU_YAKIN_GENISLIK` | |
| `KAMERA_ONDE_MM` | | `SON_ITIS_MM` | |
| `FORK_ALT_DERECE` | | `ISARET_YAKIN_GENISLIK` | |
| `FORK_UST_DERECE` | | `ENGEL_YAKIN_ALT_Y` | |
| `US_ONDE_MM` | | `UC_YUKSEK_K` | |
| `US_YANDA_MM` | | | |

---

## 10. Telefonla ilk sürüş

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
| **Haritayı kaydet** | Haritayı kalıcı hafızaya yazar, robot kapansa da silinmez. Robotun **o an durduğu yer ve yön** başlangıç noktası olur |
| **Kayıtlı haritayı yükle** | Robot başlangıç noktasında ve **aynı yöne bakarken** basın |

Kart kullanmıyorsanız **Alanı kaydet**'e basmadan önce robotu ön çizginin **tam ortasına** getirin. Kod kartı göremezse durduğu yeri ortası sayar.

**Haritayı kapanıp açılınca da kullanmak**

1. Yere bir başlangıç noktası işaretleyin: tekerlerin yeri ve robotun baktığı yön bantla belli olsun.
2. Robotu bu noktada açın, `CALISMA_MODU 2` yüklü olsun. Sürüp alanı, kutuları ve engelin iki ucunu kaydedin.
3. Robotu **sürerek** başlangıç noktasına geri getirin, aynı yöne baktırın, **Haritayı kaydet**'e basın.
4. Sonraki açılışta robotu işarete koyun, **Kayıtlı haritayı yükle**, sonra **Görevi başlat**.

> Robot nerede olduğunu kendi bulamaz. İşaretten 10 derece yanlış yöne bakarsa 2 m ötedeki kutunun yerini 35 cm şaşırır. Kutular ya da engel yer değiştirdiyse yeniden haritalayın. Harita yüklendikten sonra robotu elle taşımayın.

Robot önce kamerasına bakar: kutu önündeyse ona gider, görmüyorsa haritadaki yerine gider, orada da bulamazsa arar. Haritanın işe yaraması için **jiroskop ya da enkoder** çalışmalı. İkisi de yoksa konum birkaç dönüşte kayar.

### İlk deneme: tekerler havadayken

1. Kolu ileri itin, iki teker de ileri dönmeli. Sağa itin, sol teker ileri, sağ teker geri dönmeli.
2. Parmağınızı kaldırın, durmalı.
3. Kol ileriyken **telefonun WiFi'sini kapatın**. Bir saniye içinde durmalı.
4. **Görevi başlat**'a basın. Tekerler dönmeye başlayınca **DURDUR**'a basın, hemen durmalı.
5. 4. adımı **10 kez** tekrarlayın. Bir kere bile durmazsa yere koymayın.

**Yerde:** hızı 30'a alın, geniş bir alanda sürmeye alışın. Çatalı indirip kaldırın, bir kutuyu **elle sürerek** alın ve bırakın. Robot elle alamıyorsa otonom da alamaz: önce çatalı düzeltin.

---

## 11. Görev denemeleri

**Göreve geçmeden önce kutu takibini deneyin:** mod 1'de robotu yere, kutuyu 1 m önüne koyup `t` gönderin. Robot yalnız kamerayla kutuya dönüp yaklaşmalı. Kutudan **uzağa** dönüyorsa sol ve sağ motor yer değiştirmiştir (`m` ile bakın) ya da kamera ters takılmıştır.

Varsayılan olarak robot kutuyu gördüğü anda ona gider (`GORUNCE_GIT 1`, `otonom_arac.ino`'nun başında). Kalibrasyon bitince `0` yaparsanız önce tam tur atıp harita çıkarır. Enkoder ayarda açık olduğu halde sayım gelmiyorsa kod uyarı yazıp mesafeyi süreden tahmin eder.

24 Aralık'ta yeni ve daha basit bir simülasyonda, engelin **tamamı** ID2 öğretilmişken 4×4 m sahada kusursuz tamamlama: önceki kod %40, şimdiki kod haritasız %80, alan dahil haritalıyken %98 (150-200 deneme). Enkoder ve jiroskopun ikisi de yoksa %7'ye düşüyor. Gerçek robot değildir, karşılaştırma için kullanın.


### Görevi başlatma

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

### Deneme sırası

Her aşamayı **en az 3 kez üst üste** başarmadan sonrakine geçmeyin. Bir kişi sürekli telefonda, parmağı **DURDUR**'un üstünde olsun.

| # | Deneme | Amaç |
|---|---|---|
| 1 | Engelsiz, 1 kutu robotun 1 m önünde | Kutuyu buluyor ve alıyor mu |
| 2 | 1 kutu ve bırakma alanı, kart 2 m ötede tam karşıda | Alanı buluyor, çizgiye dik duruyor mu |
| 3 | 3 kutu, engelsiz | Boşluklar 1-7 cm mi, açılar düzgün mü (cetvelle ölçün) |
| 4 | Robot ve kutular rastgele yerde, engelsiz | Arama ve sınır |
| 5 | Engelli, sarı silindirlerle | Robot engelin uçlarını görüp etrafından planlı geçiyor mu |
| 6 | Engelli, silindirsiz | Silindirler bir şekilde görünmezse ne oluyor |

Her denemede ne olduğunu yazın: başlangıç yeri, ne yaptı, nerede takıldı, süre. **Aynı anda tek bir ayar değiştirin**, yoksa neyin işe yaradığını bilemezsiniz.

### Sorun giderme

"Kalibrasyon 5" gibi numaralar [9. aşamadaki](#9-kalibrasyon) adımlardır.

| Belirti | Çözüm |
|---|---|
| `HUSKYLENS.h: No such file` | [3.4](#34-kütüphaneler). Klasör yolu doğru mu? |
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
| Sınırı geçiyor | `IR_ESIK_FARK`'ı azaltın, hızı düşürün. Geri giderken geçiyorsa arka çizgi sensörü (A2) takılı mı, `ARKA_SENSOR_VAR 1` mi, kalibrasyon 8'de arka değeri de değişiyor mu |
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

## 12. Gösterim günü

**Bir gün önce**
- [ ] Piller dolu, yedek pil hazır
- [ ] Vidalar ve klemensler sıkı, sallanan kablo yok
- [ ] Çalışan kodun yedeği alınmış, son gün kod değiştirilmiyor
- [ ] Mavi kart, yeşil şerit, iki sarı silindir, bant, multimetre, tornavida, USB kabloları, bilgisayar çantada

**Salonda**
- [ ] HuskyLens salonun ışığında yeniden eğitildi (ID1-ID5)
- [ ] Zemin farklıysa `i` ile çizgi eşiği yeniden bakıldı
- [ ] Alan ölçüldü, 50×50 değilse `ALAN_DERINLIK_MM` ve `ALAN_YARI_GENISLIK_MM` düzeltildi
- [ ] Kart arka kenarın ortasında ve dik; **ön kenarın önünde en az 1 m boşluk var**
- [ ] Şerit engelin üstünde, sarı silindirler engelin iki ucunda
- [ ] `CALISMA_MODU 2` yüklü

**Her denemeden önce**
- [ ] Robot düz zeminde (çizgide değil) açıldı, 3 saniye dokunulmadı
- [ ] Telefonda **Jiroskop: hazır**, sensörler akıyor
- [ ] **DURDUR bir kez denendi**
- [ ] Otomatik kilit kapalı, telefon şarjlı
- [ ] "Bırakılan kutu" 0, "Çatalda kutu" yok
- [ ] **Görevi başlat**

---

## Takılırsanız

Yardım isterken şunları gönderin, sorun çok daha hızlı bulunur:

1. Hangi aşama ve adımdasınız
2. Ne yaptınız, ne bekliyordunuz, ne oldu
3. Derleme ya da yükleme hatasıysa **hata yazısının tamamı** (ekran fotoğrafı değil, kopyalanmış metin)
4. Seri Monitör çıktısı
5. Bağlantıların net bir fotoğrafı ve ölçtüğünüz voltajlar

> Kod bilgisayarda simülasyonla denendi, **gerçek robotta henüz denenmedi**. İlk denemelerde sorun çıkması beklenen bir şey. Vazgeçmeyin, adımı ve çıktıyı yazın.

---

# Ekler

## Ek A: Görev kuralları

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

## Ek B: Malzemeler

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

## Ek C: Pin özeti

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

Pin değiştirirseniz `ayarlar.h`'yi güncelleyin. Enkoderler kesme pininde (2, 3), ENA/ENB PWM pininde kalmalı.

Bağlantı resimleri [`gorseller/kaynak/ciz.js`](gorseller/kaynak/ciz.js) ile üretilir: pin değişirse oradaki tabloyu düzeltip `node gorseller/kaynak/ciz.js` çalıştırın.

## Ek D: Sık değiştirilen ayarlar (`ayarlar.h`)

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

## Ek E: Simülasyon sonuçları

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

**Zayıf nokta engel.** Sanal sahada ışık değişimi, parlama, çapraz duran kutu ve kutuya takılan çatal **yok**; kameranın nesneleri bazen kaçırması ve ultrasoniğin eğik yüzeyden yankı alamaması **var**. Gerçek başarı bundan düşük olabilir; bu sayılar bir garanti değil, kodun mantığının çalıştığının göstergesi.

## Ek F: Bilinen riskler

- **Kod gerçek robotta denenmedi.** Kalibrasyon değerleri tahmini.
- **Engel ve dar saha** en zayıf nokta ([Ek E](#ek-e-simülasyon-sonuçları)). 3×3 m'de başarı %61.
- **Mega'da yol planlama** bilgisayardakinden yavaş; gerçek süre ölçülmeli.
- **Döndürülmüş kutular:** kutu robota çapraz duruyorsa çatal ayaklara çarpabilir. Bu durum simülasyonda yok.
- **Duvar dibindeki kutular** zor alınır.
- **Kamera:** HuskyLens'in kartın enini ve boyunu ne kadar kararlı ölçtüğü gerçek kartla denenmeli; alan bulma buna dayanıyor.
- **Işık ve kırmızı nesneler:** gösterim odasında yeniden eğitin, saha çevresinde kırmızı eşya bırakmayın.
- **WiFi koparsa uzaktan durdurma çalışmaz**, görev sürer. Geriye güç anahtarı kalır.
- **Manuel haritalama** hocanın cevabına bağlı.
