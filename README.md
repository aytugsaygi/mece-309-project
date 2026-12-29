# MECE-309 Otonom Araç

> **Projenin güncel durumu, verilen kararlar, yapılacaklar ve açık sorular:** [PROJE_DURUMU.md](PROJE_DURUMU.md). Projeye yeni katılan önce onu okusun.

## Hocanın sorabileceği sorular

**Robot ne yapıyor?**
Sahaya rastgele konmuş 3 kutuyu kendi başına bulur, forkliftle alır ve bırakma alanına götürür. Görevi telefondan başlatırız, sonrası tamamen otonom.

**Neden Arduino Mega ve D1 mini?**
Mega bütün sensörleri, motorları ve servoyu yönetiyor; pini ve kesme (interrupt) girişi yeterli. D1 mini (ESP8266) WiFi ağı kurup telefon arayüzünü sunuyor, Mega'yla seri hatla konuşuyor. Robota kablo bağlı değil.

**Kutuları nasıl buluyor ve birbirinden nasıl ayırıyor?**
HuskyLens kamera Tag Recognition modunda AprilTag etiketlerini okuyor. Üç kutu özdeş olduğu için her kutunun dört yüzüne kendi etiketini (A, B, C) yapıştırdık. Robot bıraktığı kutunun etiketini hatırlıyor, onu bir daha almıyor.

**Neden renk değil de etiket?**
Kutular aynı renkte, engel de zemin renginde. Etiket hem kimliği hem de görüntüdeki yeri ve boyutu veriyor: robot uzaklığı ve kutunun çapraz durup durmadığını buradan hesaplıyor.

**Robot sahada nerede olduğunu nasıl biliyor?**
Görev başında alanın giriş kenarının önüne konuyor, oradan itibaren yolunu tekerlerdeki enkoderler ve jiroskopla (MPU6050) takip ediyor. Biriken hatayı iki şey düzeltiyor: alanın arkasındaki kolonda D etiketi ve alanın giriş bandına dik hizalanma.

**Bırakma alanını nasıl buluyor?**
Alanın yerini başlangıçtan biliyor. Kutuyu alınca alanın önüne gidiyor, kolondaki D etiketine bakıp konumunu düzeltiyor, banda kadar düz gidiyor, iki çizgi sensörüyle banda dik hizalanıyor ve kutuları derinden sığa tek sıra bırakıyor.

**Saha sınırını nasıl anlıyor?**
Önde iki, arkada bir TCRT5000 çizgi sensörü koyu yeşil bandı zeminden ayırıyor. Robot bandı görünce geri çekilip dönüyor.

**Engelden nasıl kaçıyor?**
Önde iki ultrasonik sensör 25 cm'den yakın bir şey görürse ya da kamera engelin üstündeki F etiketini yakında görürse robot geri çekilip yana kaçıyor. Engel zemin renginde olduğu için yükseltildi ve uzun yüzlerine ve uçlarına F etiketi yapıştırıldı.

**Kutuyu nasıl alıyor?**
Kutunun etiketini kamerada çatalın ortasına getiriyor. Kutu çaprazsa önce karşısına geçiyor. Çatalı indirip kutunun altına sokuyor; çatalın arkasındaki sensör (TCRT5000) kutunun oturduğunu görünce MG996R servoyla kaldırıyor ve kutunun gerçekten çatalda olduğunu kontrol ediyor. Alamazsa 3 kez deniyor.

**Tamamen otonom mu?**
Evet. Telefon yalnızca görevi başlatmak ve güvenlik için DURDUR'a basmak için; taşıma sırasında robotu kimse sürmüyor.

**Neden harita çıkarmıyorsunuz?**
Kodu sade tutmak için. Alanın yeri başlangıçtan biliniyor, kutular için robot yerinde dönerek bakıyor, göremezse sahadaki keşif noktalarını sırayla geziyor.

**Nasıl test ettiniz?**
Mega kodunu bilgisayarda değiştirmeden çalıştıran bir simülasyon yaptık: sanal sahada motor, sensör ve kamera taklit ediliyor. Bu simülasyonda 100 rastgele yerleşimde ortalama 2,9 kutu taşındı, denemelerin %92'sinde üç kutu da alana girdi. Simülasyon tahmini ölçülere dayanıyor; asıl sonuç robotla yapılan denemeler ([PROJE_DURUMU.md](PROJE_DURUMU.md)).

**10 dakikaya yetiyor mu?**
Kod 10 dakikada kendini durduruyor. Simülasyonda üç kutu ortalama 4-5 dakikada bitti.

**Ayarlar ve kalibrasyon nasıl yapılıyor?**
Telefondaki Ayarlar ve Testler panellerinden; değerler robotun hafızasında (EEPROM) kalıyor, kod yeniden yüklenince silinmiyor.

**Güvenlik için ne yaptınız?**
DURDUR her an çalışıyor ve robotu hemen durduruyor; güç anahtarı kolay erişilen yerde. Pil paketinde koruma olmadığı için pili her çalıştırmadan önce ve sonra ölçüyoruz, 6,4 V'ta duruyoruz.

---

## Kod atma kılavuzu

| Hangi kart | Hangi dosya | Arduino IDE'de seçilecek kart |
|---|---|---|
| **Arduino Mega** (robotun beyni) | `otonom_arac/otonom_arac.ino` | Arduino AVR Boards → **Arduino Mega or Mega 2560** |
| **D1 mini** (telefon bağlantısı) | `wifi_kumanda/wifi_kumanda.ino` | esp8266 → **LOLIN(WEMOS) D1 R2 & mini** |

Önce bu sayfada **Code → Download ZIP** deyip inen dosyayı **Tümünü ayıkla** ile açın. Klasör adlarını değiştirmeyin. **Kod değiştiğinde iki karta da yeniden yükleyin**: Mega kodu ile telefon arayüzü birlikte değişiyor.

### Mega'ya kod atma

1. Robotun **pil anahtarını kapatın**, tekerler havada olsun.
2. USB kablosunun bir ucunu **Mega'ya**, öbür ucunu bilgisayara takın. Robotun diğer kabloları takılı kalabilir.
3. `otonom_arac.ino`'yu açın. Değiştirmeniz gereken bir şey yok.
4. **Tools → Board**'dan Mega'yı, **Tools → Port**'tan portunu seçin. Hangi port olduğunu bilmiyorsanız USB'yi çekin, listeden kaybolan odur.
5. **→** düğmesine basın, "Done uploading" yazmasını bekleyin.
6. USB'yi çıkarın, robotu düz zemine koyun (bandın üstüne değil), pili açın.

> Robot açılınca **bekler**, görevi siz telefondan başlatırsınız. Robota özel değerler (çatal açıları, eşikler, ölçüler, kamera ayarları) telefondan değişir ve robotta kalır, kod yeniden atılınca silinmez.

### D1 mini'ye kod atma

1. Pil **kapalı** olsun. D1 mini'nin **5V kablosunu çıkarın** ki bilgisayar robotun diğer parçalarını beslemeye çalışmasın.
2. USB kablosunu bu kez **D1 mini'ye** takın.
3. `wifi_kumanda.ino`'yu açın, `AG_SIFRE` satırındaki şifreyi değiştirin (en az 8 karakter). Kendi şifrenizi GitHub'a göndermeyin.
4. Kart olarak **LOLIN(WEMOS) D1 R2 & mini**'yi, sonra portunu seçin.
5. **→** düğmesine basın, yükleme bitince USB'yi çıkarıp 5V kablosunu geri takın.

### Çalıştığını kontrol etme

1. Robotu düz zemine koyup pili açın, 3 saniye dokunmayın.
2. Telefonda `MECE309-Robot` ağına bağlanıp Chrome'da `http://192.168.4.1` adresini açın. Üstte **"Hazır, kontrol sende"** yazmalı.

Her şey tek ekranda. Laptopta üç sütun, telefonda alt alta:

| Panel | Ne var |
|---|---|
| **Kameranın gördüğü** | Kameranın gördüğü etiketler, adları ve tahmini uzaklıklarıyla; sarı kesikli çizgi çatalın ortası |
| **Görev** | Görevi başlatma, devam, bitirme; hangi kutuların alanda olduğu |
| **Sürüş** | Joystick ya da ok tuşları, hız, çatalı kaldır / indir |
| **Sensörler** | Çizgi, ultrasonik, enkoder, yön, konum, çatal: hepsi canlı |
| **Günlük** | Robotun ne yaptığı ve neden yaptığı, satır satır |
| **Testler** (üstteki düğme) | Sağdan açılan panel: hareket testleri ve ölçerek ayarlama |
| **Ayarlar** (üstteki düğme) | Sağdan açılan panel: robotun bütün ayarları, −/+ ve kaydırma çubuğu |

Testler ve Ayarlar panelleri açıkken laptopta kamera ve sensörler solda görünmeye devam eder. Her düğmenin ve ayarın yanındaki **i** ne işe yaradığını anlatır. **DURDUR** hep görünür: laptopta sağ üstte, telefonda altta. Laptopta **W A S D** ya da ok tuşları robotu sürer, **boşluk** tuşu DURDUR'dur, **Esc** açık paneli kapatır. **i**'ye basınca açıklama açılır, bir daha basınca kapanır.

| Hata | Çözüm |
|---|---|
| `cannot set com-state`, port görünmüyor | Mega'ya bağlı kabloları söküp yeniden deneyin, sonra başka USB kablosu ve girişi deneyin |
| `timed out`, `not in sync` | Yanlış kart ya da port seçili |
| `HUSKYLENS.h: No such file` | HuskyLens kütüphanesi kurulu değil, [3. aşamaya](#3-bilgisayarı-hazırlayın) bakın |

---

## Proje

Sahaya rastgele konmuş 3 özdeş kutuyu robot kendi başına bulur, forkliftle alır ve sahanın köşesindeki bırakma alanına bırakır. Robot görev başında alanın önüne konur ve alanın yerini oradan bilir. Kutular, kolon (alanın işareti) ve engel kameranın tanıyacağı etiketlerle işaretlenir. Şu anki hedef kutuları alanın içine bırakmak; kurallara uygun sıraya dizmek sonraki aşama.

**Yeni başlıyorsanız [Adım adım](#adım-adım) bölümünden başlayıp sırayla inin.**

**Önemli:** depo herkese açık. `wifi_kumanda.ino` içindeki WiFi şifresini yüklemeden önce değiştirin ve kendi şifrenizi GitHub'a göndermeyin.

## ✅ Yapmanız gerekenler

**Etiketler ve saha**
- [ ] Etiket denemesi: [belgeler/HuskyLens_Etiket_Denemesi.docx](belgeler/HuskyLens_Etiket_Denemesi.docx)
- [ ] Etiketleri basın, kesin, yapıştırın: [belgeler/Etiketler_Bas_Kes_Yapistir.docx](belgeler/Etiketler_Bas_Kes_Yapistir.docx)
- [ ] Engeli en az 12 cm'ye yükseltin
- [ ] Okulda bırakma alanını ve kolonu ölçün, telefonda **Ayarlar → Saha ve bırakma alanı**'na girin

**Robot**
- [ ] R10'u montaj kılavuzuna göre kurun, sonra [Montaj bittiyse](#montaj-bittiyse-buradan-devam) bölümündeki sırayı izleyin
- [ ] Pil 7-8.4 V, iki voltaj düşürücü 5.0 V ([6. aşama](#6-gücü-hazırlayın)); pili her çalıştırmadan önce ve sonra ölçün
- [ ] Çatalın arkasındaki "kutu oturdu" sensörünü (dördüncü TCRT5000, DO → D4) takın ve deneyin ([7.9](#79-kutu-oturdu-sensörü-tcrt5000))

**Kod ve ayarlar**
- [ ] İki karta da güncel kodu yükleyin
- [ ] HuskyLens'e etiketleri öğretin ([8. aşama](#8-huskylensi-eğitin))
- [ ] [Kalibrasyon](#9-kalibrasyon) adımlarını telefondan yapın
- [ ] Tekerler havadayken DURDUR'u 10 kez deneyin
- [ ] [Görev denemelerini](#11-görev-denemeleri) kolaydan zora yapın

---

## Montaj bittiyse buradan devam

Parçaların gövdeye takılması ve bütün kablolar **R10 montaj kılavuzunda** (ekip arkadaşınızdaki 3D sayfa, 64 adım). Bu README montajı tekrarlamaz; kılavuzdaki pinler ve kablolar bu koda göre. Montaj bitince sıra:

1. **Güç ölçümleri** ([6. aşama](#6-gücü-hazırlayın)): kısa devre kontrolü, pil 7-8.4 V, iki düşürücü 5.0 V, Mega 5V 4.8-5.2 V. Kılavuzun 31. ve 48. adımları aynı ölçümler.
2. **Kodu yükleyin** ([Kod atma kılavuzu](#kod-atma-kılavuzu)): önce Mega, sonra D1 mini (WiFi şifresini değiştirerek).
3. **Telefondan bağlanın:** `MECE309-Robot` ağı, `http://192.168.4.1`, üstte "Hazır, kontrol sende".
4. **Parçaları tek tek deneyin** ([7. aşama](#7-parçaları-tek-tek-bağlayıp-deneyin)): kablolar zaten takılı, her parçada yalnız deneme ve "Olmadıysa" tablosu. Tekerler havada olsun. Servo için kılavuzun 56. ve 61. adımları, kutu oturdu sensörü için 62. ve 63. adımları.
5. **Kalibrasyon** ([9. aşama](#9-kalibrasyon)).
6. **HuskyLens'e etiketleri öğretin** ([8. aşama](#8-huskylensi-eğitin)).
7. **Telefonla sürün, DURDUR'u 10 kez deneyin** ([10. aşama](#10-telefonla-ilk-sürüş)).
8. **Görev denemeleri** ([11. aşama](#11-görev-denemeleri)), kolaydan zora.

> ⚠️ **Pilde koruma yok.** R10'un pil paketinde sigorta ve koruma kartı yok, pili durduracak bir şey yok. Her çalıştırmadan önce ve sonra pil soketinden ölçün; **6,4 V'a inince durup şarj edin** (pil başına 3,2 V). Pilleri yataktan çıkarıp 4,2 V'luk gerçek bir Li-ion şarj cihazında, yanında durarak şarj edin; robotun kabloları üzerinden asla şarj etmeyin. Robot açıkken yalnız bırakmayın, kullanılmıyorken soketi çekin.

---

## Sistem

![Sistemin genel görünümü](gorseller/00-genel.png)

## Durum (26 Aralık 2026)

| Konu | Durum |
|---|---|
| Gövde | Yeni gövde **R10** basılıyor, henüz kurulmadı. Pin bağlantıları eskisiyle aynı ([Ek C](#ek-c-pin-özeti)) |
| Kod | **Sade, yeni kod yazıldı** (görev akışı, etiketle kamera, yeni telefon arayüzü). Simülasyonda bulunan hatalar düzeltildi, saha düzeni çizime göre (kolon alanın arkasında). İki kart için hatasız derleniyor. **Robotta hiç denenmedi**. Telefon arayüzü bilgisayarda sahte robot verisiyle denendi |
| Eski gövdede çalışanlar | Motorlar, HuskyLens, çatal ve çizgi sensörleri. Sağ enkoder sayı vermiyordu |
| Otonom görev | Eski gövdede eski kodla denendi, **çalışmadı** (robot döndü, kutuya yaklaşmadı) |
| Kalibrasyon | **Sıfırlandı**, yeni gövdede baştan yapılacak. Yeni kod yüklenince robottaki eski ayarlar geçersiz sayılır |
| Kamera | Plan: Tag Recognition (AprilTag etiketleri). Robotta şu an yalnız Color Recognition'da ID1 kutular, ID2 engel öğretili. Etiket denemesi bekleniyor |
| Simülasyon | Kod bilgisayarda sanal bir 6×5 m sahada denendi (**robotta değil**): 40 rastgele yerleşimde ortalama 2,7 kutu, denemelerin %78'inde üç kutu da alanda. Sonuç, ölçülmemiş varsayımlara dayanıyor (kamera yüksekliği, etiketin okunma mesafesi, çatal boşluğu); ayrıntı [PROJE_DURUMU.md](PROJE_DURUMU.md) |
| Kamera döndürme | Kodu yok, D12 ayrıldı |

## Klasörler

| Klasör | İçerik |
|---|---|
| [`otonom_arac/`](otonom_arac/) | Arduino Mega kodu. Ayarlar tablosu [`ayarlar.h`](otonom_arac/ayarlar.h) içinde |
| [`wifi_kumanda/`](wifi_kumanda/) | Wemos D1 mini kodu ve telefon arayüzü (`sayfa.h`) |
| [`gorseller/`](gorseller/) | Bağlantı resimleri |
| [`belgeler/`](belgeler/) | Yazdırılacak belgeler: etiket denemesi, basılacak etiketler ve nereye yapıştırılacakları |
| [`PROJE_DURUMU.md`](PROJE_DURUMU.md) | Projenin güncel özeti: amaç, durum, kararlar, yapılacaklar |

---

## Adım adım

**R10 montajı bittiyse önce [Montaj bittiyse](#montaj-bittiyse-buradan-devam) bölümüne bakın**, aşağıdaki aşamalara oradan gidilir.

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

Kurallar, malzemeler, pin özeti, ayarlar ve riskler sayfanın sonundaki [eklerde](#ek-a-görev-kuralları).

---

## 1. Başlamadan önce

### Sistem nasıl çalışıyor

(Resmi yukarıda, [Sistem](#sistem) bölümünde.)

- **Arduino Mega** robotun beyni. Sensörleri okur, motorları sürer, kararları verir.
- **D1 mini** telefonla Mega arasındaki tercüman. Kendi WiFi ağını yayar. **İnternet gerekmez**, ama telefonun robota yakın olması gerekir.
- **HuskyLens** kamera. Etiketleri (ya da renkleri) kendi içinde tanır, Mega'ya yalnızca "şu numaralı etiket şurada, şu büyüklükte" der. **Görüntüyü Mega'ya göndermez.**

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

> **Kod güncellenince** iki klasörü de yenisiyle değiştirip iki karta da yeniden yükleyin. Telefondan yaptığınız ayarlar robotta kalır. Eski klasörün dosyalarını yenisinin üstüne kopyalamayın.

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
2. HuskyLens kütüphanesi elle kurulur. Listedeki **DFRobot_HuskylensV2'yi kurmayın**, bizim kamera (V1) için değil.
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

✅ **Olması gereken:** arayüz açılır, üstte **"Mega cevap vermiyor"** yazar. Mega bağlı olmadığı için bu normaldir.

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

✅ **Olması gereken:** 3 saniye kadar sonra `Jiroskop bulunamadi`, `Robot hazir, HuskyLens bulunamadi` (parçalar takılı değil) yazar ve test menüsü gelir:

```
=== TEST MENUSU (Seri Monitor) ===
k : kameranin gordukleri (5 s)      i : cizgi sensorleri (5 s)
u : ultrasonikler (5 s)             e : enkoderler (10 s, tekeri elle cevirin)
...
```

Komut göndermek için üstteki kutuya harfi yazıp Enter'a basın. `h` menüyü tekrar gösterir. Telefondaki **Testler** paneli aynı testleri yapar.

| Olmadıysa | Çözüm |
|---|---|
| Anlamsız karakterler | Hız 115200 değil |
| `HUSKYLENS.h: No such file` | 3.4'ü yeniden yapın |
| `avrdude ... timed out / not in sync` | Yanlış kart ya da port |
| `access denied / port busy` | Seri Monitör'ü ya da öbür Arduino penceresini kapatın |

### Ayarlar nerede?

Robota özel bütün değerler [`ayarlar.h`](otonom_arac/ayarlar.h)'nin başındaki **AYARLAR tablosunda**. Her satırda ayarın adı, **değeri**, en az ve en çok değeri ve ne olduğu yazıyor. Aynı ayarlar telefondaki **Ayarlar** panelinde de var:

- Telefondan değiştirdiğiniz değer **anında** robota geçer ve robotun hafızasında kalır.
- `ayarlar.h`'de bir değeri değiştirip kodu yüklerseniz **o ayar için** `ayarlar.h`'deki değer geçerli olur; öbür ayarlar telefondaki gibi kalır.
- Telefonda **Ayarlar → Bütün ayarları varsayılana döndür** her şeyi `ayarlar.h`'deki değerlere döndürür.

Görev sürerken ayar değişmez; önce **DURDUR**.

---

## 6. Gücü hazırlayın

![Güç](gorseller/01-guc.png)

R10'da güç şöyle bağlı (montaj kılavuzunun 20-31, 38-40. adımları):

- İki tane 2'li 18650 yatağı **paralel** bağlı: 7,4 V, dolu 8,4 V.
- Kırmızı: pil soketi → **anahtar** → L298N 12V vidası. Siyah: pil soketi → L298N GND vidası.
- **1. XL4015** girişini L298N vidalarından alır, servoyu besler.
- **2. XL4015** ve **Mega VIN**, katlar arasındaki güç soketinden beslenir. 2. XL4015 HuskyLens ile D1 mini'yi besler.
- Mega'nın 5V ve GND'si mini breadboard satırlarından sensörlere dağıtılır ([Ek C](#ek-c-pin-özeti)).
- Pil paketinde **sigorta ve koruma kartı yok** (yukarıdaki pil uyarısına bakın). Elinizde 5 A sigorta varsa kırmızı hatta pil soketi ile anahtar arasına takmak güvenliği artırır.

Sırayla yapın ve her ölçümü not edin:

1. **Pil yatakları** (hiçbir yere bağlı değil): her yatak tek başına **7-8.4 V**, dört pil birbirine **0,05 V** kadar yakın olmalı. Birleşik pakette de 7-8.4 V; 14-16 V çıkarsa **durun**, yataklar seri bağlanmıştır.
2. **Anahtar:** anahtar kapalıyken L298N 12V vidasında 0 V, açıkken pil gerilimi olmalı.
3. **Düşürücüler:** masada, yalnızca girişleri bağlıyken (IN+ ve IN−) OUT+ ile OUT− arasını ölçerek vidayı çevirip **5.0 V**'a getirin. Ekranlı modelde ekrana değil multimetreye güvenin.
4. 1000 µF kondansatörler iki düşürücünün çıkışında: **uzun bacak artıya, çizgili taraf eksiye**. Ters takılırsa patlar.
5. **Ortak GND:** pil −, L298N GND, Mega GND, iki düşürücünün − ucu birleşik olmalı.
6. **Mega:** **VIN pininden** beslenir, DC jak kullanılmaz.
7. Kısa devre kontrolü: anahtar kapalıyken multimetreyi **bip** (süreklilik) kademesine alın, anahtardan sonraki artı hat ile GND arasına değdirin. **Sürekli ötüyorsa** kısa devre var, açmayın. Kondansatör yüzünden bir an ötüp susması normaldir.
8. Anahtarı açın. ✅ Mega'nın ışığı yanmalı, Mega'nın **5V** pini ile GND arası **4.8-5.2 V** olmalı.

---

## 7. Parçaları tek tek bağlayıp deneyin

**R10 kılavuzuyla kablolar zaten takıldıysa** her parçada "bağla" kısmını atlayın, yalnız deneyin ve sorun olursa "Olmadıysa" tablosuna bakın. Kablolar takılı değilse her parça için aynı sıra: **gücü kapat → resimdeki gibi bağla → kabloları ikinci kişi kontrol etsin → gücü aç → dene.** Modüllerin pin sırası değişebilir, **sıraya değil üstünde yazan isme** bakın. R10'da 5V ve GND resimdeki gibi doğrudan Mega'dan değil, mini breadboard satırlarından gelir ([Ek C](#ek-c-pin-özeti)); elektrik olarak aynıdır.

Parçaların gövdedeki yeri R10 montaj kılavuzunda. Denemeleri telefondan yapacaksanız sensör değerleri **Sensörler** panelinde, testler **Testler** panelinde. Telefon yoksa Seri Monitör'den harflerle.

- **Ön = çatalın olduğu taraf. Sol/sağ = robotun arkasından bakınca.**
- Robotu her açışta **çizgi sensörleri zemin üstünde olsun**, bant üstünde değil: zemin değeri açılışta ölçülür.

### 7.1 Motorlar

![Motor](gorseller/02-motor-surucu.png)

Sol motor sürücünün B kanalında (D5→ENB, D6→IN3, D7→IN4, motor OUT3/OUT4), sağ motor A kanalında (D8→IN1, D9→IN2, D10→ENA, motor OUT1/OUT2). ENA ve ENB jumper'larını **çıkarın**.

**Tekerler havada.** Telefonda **Testler → Motorlar** (ya da Seri Monitör'den `m`).

✅ Günlükte sırayla `Sol ileri`, `Sol geri`, `Sag ileri`, `Sag geri` yazar ve o teker döner. "İleri" derken teker, robotu **çatal tarafına** götürecek yönde dönmeli.

| Olmadıysa | Çözüm |
|---|---|
| Ters dönüyor | Kabloya dokunmayın: **Ayarlar → Sol/Sağ motor yönü → Ters** |
| "Sol" derken sağ dönüyor | İki motorun kabloları sürücüde yer değiştirmiş |
| Hiç dönmüyor | Anahtar açık mı, sürücünün ışığı yanıyor mu, GND ortak mı, ENA/ENB doğru pimde mi |
| Vızıldıyor ama dönmüyor | Pil zayıf ya da güç düşük: **Ayarlar → En düşük güç**'ü artırın |

### 7.2 Enkoderler

![Enkoder](gorseller/03-enkoder.png)

**Sensörler** paneline bakın (ya da `e`), tekerleri elle çevirin.

✅ Çevirdiğiniz tekerin enkoder sayısı değişmeli. **Bir tam turda ~40.**

| Olmadıysa | Çözüm |
|---|---|
| Hiç değişmiyor | Modülün ışığı teker dönerken yanıp sönüyor mu? Disk yuvanın ortasından geçiyor mu, DO kablosu doğru pinde mi |
| Öbür teker sayıyor | D2 ile D3 yer değiştirmiş |
| Bir turda 40'tan çok fazla | DO ile GND arasına 100 nF kondansatör |

Bir enkoder hiç saymazsa robot görevde bunu anlar, Günlük'e `DIKKAT: ... enkoder saymiyor` yazar ve mesafeyi süreden tahmin eder (daha az hassas).

### 7.3 Jiroskop (MPU6050)

![I2C](gorseller/07-kamera-jiroskop.png)

Robotu **kıpırdatmadan** açın (ya da Mega'nın reset düğmesine basın).

✅ Günlük'te `Jiroskop hazir`. Robotu elle **sola** çevirin: **Sensörler → Yön** artmalı.

| Olmadıysa | Çözüm |
|---|---|
| `Jiroskop bulunamadi` | SDA D20'de, SCL D21'de mi, VCC ve GND takılı mı, pinler lehimli mi |
| `Robotu kipirdatmayin` | Açılışta kıpırdadı, yeniden başlatın |
| Sola çevirince azalıyor | **Ayarlar → Jiroskop yönü → Ters** |

### 7.4 Çizgi sensörleri

![Çizgi](gorseller/05-cizgi-sensoru.png)

Üç sensör: ikisi önde (A0 sol, A1 sağ), biri arkada ortada (A2). **Sensörler**'de (ya da `i`) sensörleri önce zemine, sonra banda tutun.

✅ Zeminde "Zemin", bantta "Bant" yazmalı ve kutu sarıya dönmeli. Küçük yazı: sensörün okuması / açılışta ölçülen zemin değeri.

| Olmadıysa | Çözüm |
|---|---|
| Sayı hiç değişmiyor | DO'ya takılmış olabilir, **AO** olmalı |
| Çok az değişiyor | Sensörü zemine 3-8 mm yaklaştırın, sonra **Testler → Çizgi eşiği** |
| Sol ile sağ ters | A0 ile A1 yer değiştirmiş |
| Bantta "Zemin", zeminde "Bant" | Robot bandın üstünde açılmış. Düz zemine koyup yeniden başlatın |
| Arka sensör "takılı değil" | A2 boşta: kod bunu açılışta anlar ve kullanmaz. Robot geri giderken bandı göremez |

### 7.5 Ultrasonik sensörler

![Ultrasonik](gorseller/06-ultrasonik.png)

Üç sensör: önde iki (D22/D23 sol, D24/D25 sağ), arkada bir (D26/D27). Elinizi önce öne, sonra arkaya 20 cm'ye koyun.

✅ **Sensörler**'de yaklaşık 20 cm görünmeli. **"boş" = 1 metreye kadar bir şey yok**, hata değil.

| Olmadıysa | Çözüm |
|---|---|
| Hep "boş" | TRIG ile ECHO ters olabilir, VCC 5V'ta mı |
| Sol ile sağ ters | D22/D23 ile D24/D25 yer değiştirmiş |
| Önü boşken ~10 cm görünüyor | Sensör çatal çubuğunu görüyor: sensörü ya da çubuğu oynatın |

### 7.6 HuskyLens

Resim 7.3'teki ile aynı. **Düşürücünün 5.0 V olduğunu bir daha ölçün**, sonra bağlayın. Önce kamerada **General Settings → Protocol Type → I2C → Save & Return** yapın.

✅ Günlük'te `Robot hazir` (sonunda "HuskyLens bulunamadi" olmadan). Kamera panelinin altında "Öğretilen hiçbir nesne görünmüyor" yazması normal, henüz eğitmediniz.

| Olmadıysa | Çözüm |
|---|---|
| "Kamera cevap vermiyor" | Protokol I2C mi, yeşil (T) D20'de mavi (R) D21'de mi, GND ortak mı |
| Ekranı yanmıyor | Besleme yok, düşürücünün çıkışını ölçün |

### 7.7 Çatal servosu

![Servo](gorseller/04-servo.png)

> ⚠️ Servo, güç gelince **üst açıya** (70°) gider. Servo kolunu güç verip açıyı ayarlamadan takmayın, mekanizmayı zorlayabilir.

1. **Kolu takmak** (kılavuz adım 56): kol takılı değilken robotu açın, Seri Monitör'den `s45` yazın. Servo 45°'ye gidip durunca anahtarı kapatıp soketi çekin, kolu mile **yatay** takın.
2. **Çatalı denemek** (kılavuz adım 61): elinizi çatalın altından çekip anahtarı açın. Servo 70°'ye gider, çatal kalkar. `s60`, `s50`, `s40` gibi 10'ar derece indirin; en alt 20°, en üst 70°. Zorlanma sesi gelirse ya da çatal ters yöne giderse hemen kapatın.
3. **En altta** çatalın kalkık ucunun üstü yerden **16,5 mm** olmalı; 18 mm'yi geçerse kutuya takılır. Gerekirse **Ayarlar → Çatalın alt açısı** ile ince ayar yapın; üst açı **Ayarlar → Çatalın üst açısı**.

✅ Servo titremeden gitmeli, Mega resetlenmemeli (Günlük'te `Robot hazir` yeniden çıkıyorsa resetlenmiştir: servo düşürücüden mi besleniyor, kondansatör takılı mı).

### 7.8 D1 mini

![D1 mini](gorseller/08-d1-mini.png)

1. 1 kΩ ve 2 kΩ dirençleri resimdeki gibi bağlayın. Direnç renkleri: **1 kΩ** kahverengi-siyah-kırmızı, **2 kΩ** kırmızı-siyah-kırmızı (4 bantlı). 5 bantlıysa multimetreyle ölçün.
2. D1 mini'yi bağlamadan önce, Mega açıkken iki direncin birleştiği nokta ile GND arasını ölçün: **3.2-3.4 V** olmalı. 5 V ise bağlamayın, dirençler yanlıştır.
3. Robotu açıp telefondan sayfayı açın.

✅ Üstte **"Hazır, kontrol sende"** yazmalı, sensör değerleri akmalı.

| Olmadıysa | Çözüm |
|---|---|
| `Mega cevap vermiyor` | Mega'ya güncel kod yüklü mü, D18 → D5 ve D6 → D19 doğru mu, GND ortak mı |
| Değerler geliyor ama düğmeler çalışmıyor | D6 → D19 kablosu kopuk olabilir |

### 7.9 "Kutu oturdu" sensörü (TCRT5000)

R10'da çatalın arkasındaki sensör yuvasında dördüncü bir TCRT5000 var (çizgi sensörleriyle aynı modül, R10 montajında adım 58-62). Kutu çatala tam oturunca arka yüzü sensörün önüne gelir. Robot çatalı ne zaman kaldıracağını tahminle değil sensörden anlar, kaldırdıktan sonra kutunun gerçekten çatalda olduğunu da bununla kontrol eder.

1. VCC → 5 V, GND → GND, **DO → D4**. AO boş kalır.
2. Çatal boşken modüldeki mavi ayar vidasını çevirin: DO ışığı sönük kalsın. Kutuyu sensöre dayayınca ışık yanmalı, kutu 1 cm uzaktayken sönmeli.
3. **Ayarlar → Kutu oturdu anahtarı** varsayılan olarak **Var**. Sensör bozulur ya da çıkarılırsa **Yok** yapın: robot o zaman çatalı sokma yolu kadar itip kaldırır.

✅ **Sensörler → Kutu oturdu**: kutu dayalıyken "basılı" yazmalı, kutu çekilince yazmamalı.

**Etiketli kutularla deneyin:** üç kutunun da dört yüzünü sırayla dayayın. Sensör etiketin siyah yerine bakarsa kutuyu görmez. Bir yüzde görmüyorsa sensörün kutunun neresine baktığını ölçüp haber verin; çözüm etiketin altında sensörün göreceği beyaz bir yer bırakmak.

---

## 8. HuskyLens'i eğitin

Kamera **Tag Recognition** ile çalışacak: kutular, kolon (bırakma alanının işareti) ve engel siyah-beyaz etiketlerle işaretlenir. Önce etiket denemesi yapılacak; etiket yeterince uzaktan okunmazsa renk moduna geçilebilir (aşağıda).

1. Etiket denemesini yapın: [belgeler/HuskyLens_Etiket_Denemesi.docx](belgeler/HuskyLens_Etiket_Denemesi.docx).
2. Etiketleri basın, kesin, yapıştırın: [belgeler/Etiketler_Bas_Kes_Yapistir.docx](belgeler/Etiketler_Bas_Kes_Yapistir.docx).
3. Öğretirken HuskyLens'in Mega'ya giden **yeşil (T) ve mavi (R)** kablolarını çıkarın (ya da Mega kapalı olsun): Mega açılışta kamerayı **Ayarlar → Kamera modu**'ndaki moda alır, öğretirken mod değişmesin.
4. HuskyLens'te **Tag Recognition**'a geçin, fonksiyon düğmesine uzun basıp **Learn Multiple**'ı açın, **Save & Return → Yes**.
5. Sırayla öğretin, ID'ler sıraya göre verilir:

| Sıra | Etiket | Nerede | Ayarlardaki adı |
|---|---|---|---|
| ID1 | A | Kutu 1'in dört yüzü | Kutu A'nın ID'si |
| ID2 | B | Kutu 2'nin dört yüzü | Kutu B'nin ID'si |
| ID3 | C | Kutu 3'ün dört yüzü | Kutu C'nin ID'si |
| ID4 | D | Kolonun alana bakan yüzünün ortası (alanın tam arkası, girişe bakar) | Kolonun ID'si (D) |
| ID5 | F | Engelin iki uzun yüzü (3'er) ve iki ucu (1'er) | Engelin ID'si (F) |

E etiketi kullanılmıyor: kolonun sahadan görünen tek yüzü alana bakan yüz.

6. Kabloları geri takın, robotu açın. **Ayarlar → Kamera modu** "Etiket" olmalı (varsayılan).

Sırayı farklı öğrettiyseniz yeniden öğretmeniz gerekmez: **Ayarlar → Kamera**'daki ID'leri ekrandaki numaralara göre değiştirin.

✅ **Kameranın gördüğü** panelinde her etiket doğru adla (Kutu A, Kolon D, Engel F...) çizilmeli. Boş zeminde hiçbir şey çıkmamalı.

**Renk moduyla çalışmak (etiket kullanılamazsa):** HuskyLens'te Color Recognition'da kutuyu ve engelin rengini öğretin. Telefonda **Ayarlar → Kamera modu → Renk**, **Kutu A'nın ID'si** = kutunun rengi, **Kutu B ve C** = 0, **Kolonun ID'si** = 0, **Engelin ID'si** = engelin rengi. Bu modda robot kutuları birbirinden ayıramaz; bırakılan kutuları alanın içinde olduklarından anlar, kutunun çapraz durduğunu da ölçemez.

---

## 9. Kalibrasyon

Hepsi telefondan yapılır, kodu yeniden yüklemek gerekmez. Robotu düz zemine koyup açın ve **ilk 3 saniye dokunmayın** (zemin ve jiroskop ölçülür). Pil dolu olsun. Her düğmenin **i**'sine basarak ne yaptığını okuyabilirsiniz.

| # | Nerede | Ne yapılır |
|---|---|---|
| 1 | Testler → **Motorlar** | Tekerler havada. Ters dönen varsa **Ayarlar → motor yönü → Ters** |
| 2 | **Sensörler** paneli | Tekerleri elle çevirin, enkoderler artmalı. Robotu elle sola çevirin, **Yön** artmalı |
| 3 | Testler → **Çizgi eşiği** | Üç sensörü de bandın üstüne getirip **Ayarla** |
| 4 | Ayarlar → **Çatal** | Alt ve üst açıyı bulun ([7.7](#77-çatal-servosu)) |
| 5 | Testler → **Düz gitme** | Robot 500 mm gider. Ölçtüğünüzü yazıp **Düzelt**, sonra bir daha deneyin |
| 6 | Testler → **Dönüş** | Tam tur atar. İlk 2-3 dönüşte frenini öğrenir, sonrakini ölçüp yazın ve **Düzelt** |
| 7 | Cetvelle ölç → **Ayarlar → Robotun ölçüleri** | Teker ekseninden çizgi sensörlerine (**Çizgi sensörlerinin yeri**), kameraya (**Kameranın yeri**); kutu çatala tam oturunca kutunun ortasına (**Kutunun yeri**); iki teker arası (**Tekerler arası**) |
| 8 | Testler → **Kutu mesafesi** | Kutu kameranın tam 50 cm önünde, etiketli yüzü kameraya bakıyor, **Ayarla** |
| 9 | Testler → **Düz duran etiket** | Kutunun etiketli yüzü kameraya tam bakıyor (30-40 cm), **Ayarla** |
| 10 | Testler → **Çatalın ortası** | Kutu alınacakmış gibi çatalın tam önünde, ortalı, **Ayarla** |
| 11 | Testler → **Kutuyu takip et** | Kutu 1 m önde. Robot ona dönüp yaklaşmalı. **Uzağa** dönüyorsa motorlar yer değiştirmiştir ya da kamera ters takılmıştır |
| 12 | Testler → **Kutuyu al** | Takipten sonra. Robot hizalanıp çatalı sokar, kaldırır. Çatal yarım giriyorsa **Çatalı sokma yolu**'nu artırın, kutuyu itiyorsa azaltın. Çok uzakta ya da çok yakında duruyorsa **Son yaklaşma mesafesi** |
| 13 | Ayarlar → **Saha ve bırakma alanı** | Okulda ölçün: alanın derinliği (giriş bandından kolona) ve genişliği (giriş kenarı boyunca). **Saha nerede**: görev başında robot sahaya bakarken saha solunda mı sağında mı (kolon robotun arkasında kalır). **Başlangıç mesafesi**: robotu her denemede giriş bandından kaç mm öteye koyacağınız |

---

## 10. Telefonla ilk sürüş

1. İki karta da güncel kodu yükleyin.
2. Robotu düz zemine koyup açın, 3 saniye dokunmayın.
3. iPhone'da **Ayarlar → Wi-Fi → MECE309-Robot**. "İnternet bağlantısı yok" uyarısında bağlı kalın.
4. **Chrome**'da **http://192.168.4.1** açın (başında `http` olsun). Chrome "yerel ağdaki cihazlara bağlanmak istiyor" diye sorarsa **İzin Ver** deyin. Sormadıysa ve sayfa açılmıyorsa: **Ayarlar → Gizlilik ve Güvenlik → Yerel Ağ → Chrome**'u açın. Yine olmazsa hücresel veriyi kapatın.
5. **Ayarlar → Ekran ve Parlaklık → Otomatik Kilit → Hiçbir Zaman** yapın. Ekran kilitlenirse DURDUR'a basamazsınız.

**Sürüş:** Sürüş panelinde **Joystick** ya da **Ok tuşları**'nı seçin. Joystick'te parmağınızı daireye koyup kaydırın; ok tuşlarında basılı tuttuğunuz sürece gider. **Hız** çubuğu en yüksek hızı belirler. Bırakınca robot durur. Bilgisayarda klavyedeki **W A S D** ya da ok tuşları sürer (W ileri, S geri, A sola, D sağa; ekrandaki ok tuşları da yanar), **boşluk tuşu** DURDUR'dur.

### Görev sırasında kontrol

| Ne yaparsanız | Ne olur |
|---|---|
| **DURDUR** | Robot ne yapıyor olursa olsun hemen durur, kontrol size geçer. Bağlı **her** telefon basabilir |
| **Sürmeye başlamak** | Aynı şekilde kontrol size geçer ve robot sizi izler |
| **Göreve devam et** | Onay sorar. Çatalda kutu varsa alana, yoksa kutu aramaya gider |
| **Görevi bitir** | Görev kapanır, kontrol sizde kalır |
| **Hiçbir şey yapmamak** | Robot durdurulduktan sonra kendiliğinden **asla** devam etmez |

Durdurduktan sonra robotu sürebilirsiniz; robot nerede olduğunu takip etmeye devam eder. Robotu **elle kaldırıp taşımayın**, konumunu kaybeder. Taşıdıysanız başlangıç yerine koyup **Konumu sıfırla**'ya basın. Devam etmeden önce **Çatal boş / Çatalda kutu var** doğru mu bakın. 10 dakikalık süre durdurulmuşken de işler.

### Bağlantı koparsa

| Durum | Ne olur | Neden |
|---|---|---|
| **Görev sürüyor** | Robot göreve **devam eder** | Kararları kendisi veriyor, telefona ihtiyacı yok |
| **Telefondan sürüyorsunuz** | Robot **durur** (~0.4-0.8 s) | Durmasa son komutu ("ileri") uygulamaya devam eder ve çarpar |

### İlk deneme: tekerler havadayken

1. İleri sürün, iki teker de ileri dönmeli. Sağa sürün, sol teker ileri, sağ teker geri dönmeli.
2. Bırakın, durmalı.
3. İleri sürerken **telefonun WiFi'sini kapatın**. Bir saniye içinde durmalı.
4. **Görevi başlat**'a basın. Tekerler dönmeye başlayınca **DURDUR**'a basın, hemen durmalı.
5. 4. adımı **10 kez** tekrarlayın. Bir kere bile durmazsa yere koymayın.

**Yerde:** hızı 30'a alın, geniş bir alanda sürmeye alışın. Çatalı indirip kaldırın, bir kutuyu **elle sürerek** alın ve bırakın. Robot elle alamıyorsa otonom da alamaz: önce çatalı düzeltin.

---

## 11. Görev denemeleri

**Göreve geçmeden önce** Testler panelindeki **Kutuyu takip et** ve **Kutuyu al** düzgün çalışmalı.

### Görevi başlatma

1. USB'yi çıkarın.
2. Robotu alanın **giriş kenarının önüne** (alanın sahaya bakan, bantlı kenarı), kenarın ortasına, **sahaya bakacak** şekilde koyun. Kolon robotun arkasında, alanın gerisinde kalır. Teker ekseni ile giriş bandı arası **Ayarlar → Başlangıç mesafesi** kadar olsun (yere bantla işaretleyin, her denemede aynı yer).
3. Anahtarı açın, 3 saniye dokunmayın.
4. Sayfayı açın, **Sensörler**'de bir sorun yok mu bakın ve **DURDUR'u bir kez deneyin**.
5. **Görevi başlat**'a basın. Telefonun ekranı açık, parmağınız DURDUR'un yanında olsun. Üstte kalan süre görünür.
6. WiFi kopmuşsa tek çare güç anahtarı. Anahtarı kolay basılacak yere takın.

**Günlük** paneli robotun her adımını yazar (`> Kutu araniyor`, `Kutu 18 derece capraz`, `Bant goruldu`, `Engel ...`). Sorun olunca önce oraya bakın.

### Robot ne yapar

1. **Kutu arar:** yerinde yavaşça döner, kameraya sürekli bakar, kutu görünce durur. Tam turda göremezse sahada sıradaki keşif noktasına gider (yolda kutu görünürse durur) ve yeniden bakar.
2. **Kutuya gider:** kutunun etiketini görüntünün ortasında tutarak yaklaşır. Uzaktaki etiket bir an görünmezse son gördüğü yöne biraz daha gider. Bant görürse geri çekilip döner, engel görürse yana kaçar.
3. **Kutuyu alır:** son yaklaşma mesafesinde durur. Kutu çapraz duruyorsa (etiket daralmış görünür) kutunun bir yüzünün karşısına geçer. Etiketi çatalın ortasına getirir, çatalı indirir, kutunun altına sokar, kaldırır. Biraz geri çekilip kutunun çatalda olup olmadığına bakar; kutu yerde kaldıysa tekrar dener, 3 kez olmazsa o kutuyu 1 dakika aramaz.
4. **Alana gider:** alanın giriş kenarının önündeki noktaya gider; yolda kolondaki D etiketini görürse konumunu düzeltir. Alana döner ve D etiketine bakar: yana kaymışsa bir kez daha alanın önüne geçer. Sonra banda kadar düz gider, iki ön sensörle banda dik hizalanır.
5. **Bırakır:** kutuları derinden sığa doğru tek sıra bırakır (ilk kutu kolonun dibine, aralarında ~5 cm). Geri çıkar, sahaya döner, sıradaki kutuyu arar.
6. Üç kutu bitince ya da 10 dakika dolunca durur, kontrol telefona geçer.

Robot bıraktığı kutunun etiketini (A, B ya da C) hatırlar ve alanın içindeki kutuları yok sayar, bıraktığı kutuyu yeniden almaz.

### Deneme sırası

Her aşamayı **en az 3 kez üst üste** başarmadan sonrakine geçmeyin. Bir kişi sürekli telefonda, parmağı **DURDUR**'un üstünde olsun.

| # | Deneme | Amaç |
|---|---|---|
| 1 | Engelsiz, 1 kutu robotun 1 m önünde | Kutuyu buluyor ve alıyor mu |
| 2 | 1 kutu, robot başlangıç yerinde | Alanı buluyor, banda dik giriyor, içine bırakıyor mu |
| 3 | 3 kutu, engelsiz | Üçünü de bırakıyor mu, bıraktığını yeniden almıyor mu |
| 4 | Kutular rastgele yerde ve yönde | Arama, keşif, çapraz kutu |
| 5 | Engelli | Engelden kaçıyor mu, kutuyu bulmaya devam ediyor mu |

Her denemede ne olduğunu yazın: kutuların yeri, ne yaptı, nerede takıldı, süre ve **Günlük**'ün ekran görüntüsü. **Aynı anda tek bir ayar değiştirin**, yoksa neyin işe yaradığını bilemezsiniz.

### Sorun giderme

| Belirti | Çözüm |
|---|---|
| `HUSKYLENS.h: No such file` | [3.4](#34-kütüphaneler). Klasör yolu doğru mu? |
| Yükleme hatası | Kart ve port seçimi, Seri Monitör'ü kapatın, CH340 sürücüsü |
| `cannot set com-state` | Mega'ya bağlı kabloları söküp yeniden deneyin. Olmazsa Aygıt Yöneticisi'nden CH340 sürücüsünü eski sürüme alın |
| Kamera hiçbir şey görmüyor | **Ayarlar → Kamera modu** öğrettiğiniz modla aynı mı (Etiket / Renk)? ID'ler doğru mu? |
| Kutuyu görmeden dönüp geçiyor | **Ayarlar → Tarama hızı**'nı azaltın |
| Kutuya gidiyor ama hep yanından geçiyor ya da çatal çarpıyor | Testler → **Çatalın ortası** |
| Kutunun çok uzağında ya da dibinde duruyor | Testler → **Kutu mesafesi**, sonra **Son yaklaşma mesafesi** |
| Çatal kutunun altına yarım giriyor | **Çatalı sokma yolu**'nu artırın; kutu çaprazsa **Düz duran etiket** ölçüldü mü |
| Günlük'te sürekli `Engel` | Önü boşken ultrasonikler yakın bir şey ölçüyor mu (**Sensörler**)? Çatal çubuğunu görüyor olabilir. **Engel mesafesi**'ni azaltın |
| Günlük'te sürekli `Bant goruldu` | Robot bandın üstünde açılmış olabilir, düz zeminde yeniden açın. Değilse **Çizgi eşiği**'ni artırın |
| Sınırı geçiyor | **Çizgi eşiği**'ni azaltın, hızı düşürün |
| `Alanin bandi bulunamadi` | **Başlangıç mesafesi**, **Saha nerede** doğru mu, robot başlangıç yerine doğru konmuş muydu? Kolondaki D etiketi görünüyor mu |
| Kutuları alanın dışına bırakıyor | **Alanın derinliği**, **Kutunun yeri**, **Çizgi sensörlerinin yeri** ölçüleri |
| Robot yanlış açıyla dönüyor | Jiroskop yönü ve çarpanı: kalibrasyon 2 ve 6 |
| Servo kalkınca Mega resetleniyor | Servo düşürücüden mi besleniyor, kondansatör takılı mı, GND ortak mı |
| Telefonda "Mega cevap vermiyor" | Mega'ya güncel kod yüklü mü, D18-D5 ve D19-D6 kabloları, dirençler, GND |
| Chrome'da sayfa açılmıyor | iPhone: Ayarlar → Gizlilik ve Güvenlik → **Yerel Ağ → Chrome** açık mı? `http://` yazın, hücresel veriyi kapatın |
| Görev kendiliğinden "Duraklatıldı" oldu | Sürüş kontrolüne dokunulmuş. Sürmeye başlayınca kontrol telefona geçer |
| Ayar değişmiyor | Görev sürüyorsa önce DURDUR. "Ayar robota ulaşmadı" yazıyorsa bağlantıya bakın |

---

## 12. Gösterim günü

**Bir gün önce**
- [ ] Piller dolu, yedek pil hazır
- [ ] Vidalar ve klemensler sıkı, sallanan kablo yok
- [ ] Çalışan kodun yedeği alınmış, son gün kod değiştirilmiyor
- [ ] Yedek etiketler, bant, multimetre, tornavida, USB kabloları, bilgisayar çantada

**Salonda**
- [ ] Kolondaki D etiketi yerinde (alana bakan yüzün ortası), engel yükseltilmiş ve F etiketleri yapıştırılmış (uzun yüzlere 3'er, uçlara 1'er)
- [ ] Alan ölçülüp **Ayarlar → Saha ve bırakma alanı**'na girildi
- [ ] Zemin farklıysa Testler → **Çizgi eşiği** yeniden ayarlandı
- [ ] Başlangıç yeri bantla işaretlendi (alanın giriş kenarının önü, **Başlangıç mesafesi** kadar)
- [ ] Kamera panelinde etiketler doğru adla görünüyor
- [ ] İki kartta da güncel kod yüklü, telefonda sayfa açılıyor

**Her denemeden önce**
- [ ] Robot düz zeminde (bantta değil) açıldı, 3 saniye dokunulmadı
- [ ] Robot başlangıç yerinde, sahaya bakıyor
- [ ] **DURDUR bir kez denendi**
- [ ] Otomatik kilit kapalı, telefon şarjlı
- [ ] **Görevi başlat**

---

## Takılırsanız

Yardım isterken şunları gönderin, sorun çok daha hızlı bulunur:

1. Hangi aşama ve adımdasınız
2. Ne yaptınız, ne bekliyordunuz, ne oldu
3. Derleme ya da yükleme hatasıysa **hata yazısının tamamı** (ekran fotoğrafı değil, kopyalanmış metin)
4. Kontrol panelinin (kamera, sensörler, günlük) ekran görüntüsü
5. Bağlantıların net bir fotoğrafı ve ölçtüğünüz voltajlar

> **Görev robotta henüz hiç başarılmadı**, yeni kod robotta hiç denenmedi. İlk denemelerde sorun çıkması beklenen bir şey. Vazgeçmeyin, adımı ve Günlük'ü yazın.

---

# Ekler

## Ek A: Görev kuralları

**Hocanın belgesi:**
- Saha 4×4 ya da 3×3 m; siyah bant ve bina duvarıyla sınırlı.
- 3 kutuyu alana yan yana dizmek (boşluk 1-7 cm, açı farkı en fazla 10°; alanın içinde ya da bandının üstünde) **ya da** 2 kutuyu üst üste koymak. **Biz yan yana dizmeyi seçtik.**
- Bırakma alanı ~50×50 cm, bantla belirli. Robot ve kutular herhangi bir yerde olabilir.
- Tek engel: 1 m uzunluğunda, 5-10 cm genişliğinde.
- Serbest: engelin, kutuların ve kutuların toplandığı alanın üstüne istediğimizi koymak; her kamera ve sensör; kablolu ya da kablosuz ek ekipman. **Yasak:** sahadan robota kablo.

**Gerçek saha ve hocanın sözlü izinleri** (ekipten): saha 5×6 m, zemin beyaz, bant koyu yeşil. Bırakma alanı sahanın bant olan iki kenarının birleştiği köşede, sahanın içinde; sahanın öbür iki kenarı duvar. Bina kolonu sahanın dışında, alanın arkasına bitişik; sahanın alt bandı alanın altından geçer, alanın sahaya bakan tek kenarı (giriş) bantlı. Kutular 10 cm, dört yüzünde çatal boşluğu var, hoca rastgele yere ve yöne koyuyor. Engel zemin renginde, rastgele yere konuyor, üstüne istediğimizi yapıştırıp yükseltebiliriz. Süre 10 dakika, bu sürede istediğimiz kadar deneme; robotu telefondan sürüp yerleştirebiliriz ama taşıma tamamen otonom olmalı. Ayrıntılar: [PROJE_DURUMU.md](PROJE_DURUMU.md).

## Ek B: Malzemeler

| Parça | Adet | Görevi |
|---|---|---|
| Arduino Mega 2560 | 1 | Ana kart |
| Wemos D1 mini (ESP8266) | 1 | Telefonla WiFi bağlantısı |
| L298N | 1 | Motor sürücü |
| Sarı TT motor + 65 mm teker | 2 | Sürüş |
| Sarhoş teker | 1 | Denge |
| LM393 hız sensörü + enkoder diski | 2 | Gidilen mesafe |
| MPU6050 (GY-521) | 1 | Dönüş açısı |
| TCRT5000, AO çıkışlı | 3 (2 önde, 1 arkada) | Bant |
| HC-SR04 | 3 (2 önde, 1 arkada) | Engel ve duvar |
| HuskyLens V1 | 1 | Etiketler (ya da renkler) |
| MG996R | 1 | Çatal |
| XL4015 düşürücü | 2 | Servo; HuskyLens ve D1 mini |
| 2'li 18650 pil yatağı (paralel bağlanır) ve 4 pil | 2 yatak | Güç (7-8.4 V). Koruma kartı yok |
| Anahtar | 1 | Güç anahtarı (5 A sigorta varsa önüne takın) |
| Mini breadboard (170 delik) | 1 | 5V ve GND dağıtımı (R10) |
| 1000 µF / 16 V kondansatör | 2 | Düşürücü çıkışları |
| 100 nF kondansatör | 4 | 2'si enkoderlere, 2'si motorlara |
| 1 kΩ ve 2 kΩ direnç | 1'er | Mega ile D1 mini arası |
| TCRT5000 (dördüncü) | 1 | "Kutu oturdu" sensörü, çatalın arkasında |
| Basılmış etiketler | 26 | Kutular, kolon, engel ([belgeler](belgeler/)) |

## Ek C: Pin özeti

| Mega | Bağlanan | | Mega | Bağlanan |
|---|---|---|---|---|
| D2 | Sol enkoder DO | | D18 | D1 mini D5 (1k/2k ile) |
| D3 | Sağ enkoder DO | | D19 | D1 mini D6 |
| D4 | "Kutu oturdu" sensörü (TCRT5000 DO) | | D20 | SDA: HuskyLens T, MPU6050 SDA |
| D5 | Sol motor PWM (R10: ENB) | | D21 | SCL: HuskyLens R, MPU6050 SCL |
| D6, D7 | Sol motor yön (R10: IN3, IN4) | | D22 / D23 | Sol HC-SR04 TRIG / ECHO |
| D8, D9 | Sağ motor yön (R10: IN1, IN2) | | D24 / D25 | Sağ HC-SR04 TRIG / ECHO |
| D10 | Sağ motor PWM (R10: ENA) | | D26 / D27 | Arka HC-SR04 TRIG / ECHO |
| D11 | MG996R sinyal | | A0, A1, A2 | Sol, sağ, arka TCRT5000 AO |
| D13 | Kart üstündeki LED (çatalda kutu varken yanar) | | VIN | Pil + (anahtardan sonra, katlar arasındaki soketten) |

**R10 mini breadboard satırları** (montaj kılavuzu adım 35-51):

| Satır | Ne | Kim kullanıyor |
|---|---|---|
| 1 / 2 | Mega 5V / GND | Enkoderler, ön çizgi sensörleri |
| 3 / 4 | Mega 5V / GND | Arka çizgi sensörü, ultrasonikler |
| 5 / 6 | Mega 5V / GND | Jiroskop, kutu oturdu sensörü |
| 7 / 8 | D20 SDA / D21 SCL | Jiroskop, HuskyLens (yeşil T → 7, mavi R → 8) |
| 9 / 10 | D2 / D3 | Sol / sağ enkoder OUT (her biriyle satır 6 arasında 100 nF) |
| 11 | Bölücünün orta noktası | D1 mini D5 (15 ile 11 arası 1 kΩ, 11 ile 6 arası 2 kΩ) |
| 15 | D18 | Bölücünün girişi |
| 16 / 17 | 2. XL4015 GND / 5V | HuskyLens, D1 mini (17 ile 16 arası 1000 µF) |

Pin değiştirirseniz `ayarlar.h`'yi güncelleyin. Enkoderler kesme pininde (2, 3), motor PWM'leri PWM pininde kalmalı. Bağlantı resimleri [`gorseller/kaynak/ciz.js`](gorseller/kaynak/ciz.js) ile üretilir.

## Ek D: Ayarlar

Hepsi [`ayarlar.h`](otonom_arac/ayarlar.h)'deki tabloda ve telefondaki **Ayarlar** panelinde, aynı sırayla.

| Telefondaki adı | Koddaki adı | Varsayılan | Ne |
|---|---|---|---|
| Çatalın alt açısı | `CATAL_ALT_ACI` | 20° | Çatal aşağıda, kutunun altına girer |
| Çatalın üst açısı | `CATAL_UST_ACI` | 70° | Kutu yerden 1-2 cm kalkmış |
| Çatalı sokma yolu | `SON_ITIS` | 230 mm | Hizalandıktan sonra çatalı kutunun altına sokan düz yol |
| Kutu oturdu anahtarı | `CATAL_ANAHTARI` | Var | D4'teki kutu oturdu sensörü kullanılsın mı (sensör yoksa Yok) |
| Sol / Sağ motor yönü | `SOL_MOTOR_TERS`, `SAG_MOTOR_TERS` | Normal / Ters | "İleri"de geri dönen tekeri çevirir |
| Sağ motor gücü | `SAG_MOTOR_GUCU` | %100 | Robot düz gitmiyorsa |
| En düşük güç | `EN_DUSUK_GUC` | 90 | Tekerin dönmeye başladığı güç (0-255) |
| Sürüş / Yaklaşma / Dönüş / Tarama hızı | `SURUS_HIZI`, `YAKLASMA_HIZI`, `DONUS_HIZI`, `TARAMA_HIZI` | %40 / 40 / 50 / 20 | Görevdeki hızlar |
| Teker çapı, Tekerler arası | `TEKER_CAPI`, `TEKER_ARASI` | 65.0 mm, 150.0 mm | Düz gitme ve dönüş testleriyle düzeltilir |
| Çizgi sensörlerinin / Kutunun / Kameranın yeri | `CIZGI_ONDE`, `KUTU_ONDE`, `KAMERA_ONDE` | 90, 162, 40 mm | Teker ekseninden uzaklıklar, cetvelle (162: R10 tasarımı) |
| Jiroskop çarpanı, yönü | `JIRO_CARPANI`, `JIRO_TERS` | 1.000, Normal | Dönüş testiyle |
| Çizgi eşiği | `CIZGI_ESIGI` | 150 | Testler → Çizgi eşiği |
| Engel mesafesi | `ENGEL_MESAFESI` | 25 cm | Ön ultrasonik bundan yakın ölçerse engel |
| Kamera modu | `KAMERA_MODU` | Etiket | Etiket ya da Renk |
| Kutu A/B/C, Kolon (D), Engelin (F) ID'si | `ID_KUTU_A` ... `ID_ENGEL` | 1, 2, 3, 4, 5 | HuskyLens'teki numaralar |
| Mesafe sabiti | `MESAFE_SABITI` | 180 | Testler → Kutu mesafesi |
| Çatalın ortası | `CATAL_ORTASI_X` | 160 px | Testler → Çatalın ortası |
| Düz duran etiketin oranı | `DUZ_ORAN` | 0.950 | Testler → Düz duran etiket |
| Çapraz sınırı | `CAPRAZ_SINIRI` | 15° | Kutu bundan çok dönükse karşısına geçer |
| Son yaklaşma mesafesi | `SON_YAKLASMA` | 300 mm | Kamera kutuya bu kadar yaklaşınca hizalanıp çatalı sokar |
| Başlangıç mesafesi | `BASLANGIC_MESAFESI` | 300 mm | Başlangıçta teker ekseni ile alanın giriş bandı arası |
| Alanın derinliği, genişliği | `ALAN_DERINLIGI`, `ALAN_GENISLIGI` | 500, 500 mm | Giriş bandından kolona derinlik, giriş kenarı boyunca genişlik. Okulda ölçülecek |
| Saha nerede | `SAHA_SAGDA` | Solda | Başlangıçta saha robotun solunda mı sağında mı (kolon arkada) |
| Bırakma kayması | `BIRAKMA_KAYMASI` | 0 mm | Kutuların bırakıldığı çizgi alanın ortasından saha tarafına bu kadar kayık |

Tablonun altında, genelde değişmeyen sabitler var: pinler, etiket boyları (`ETIKET_KUTU_MM` 60, `ETIKET_KOLON_MM` 150, `ETIKET_ENGEL_MM` 70), görev süresi (10 dakika), kameranın yaklaşık görüş açısı (`KAMERA_DERECE_PIKSEL`), kameranın aşağı eğimi (`KAMERA_EGIM_DERECE` 15, R10'daki gibi; kolon etiketine uzaklık bununla hesaplanır).

## Ek E: Bilinen riskler

- **Yeni kod robotta hiç denenmedi.** Görev robotta hiç başarılmadı.
- **Etiketin okunma mesafesi bilinmiyor.** 6 cm etiket uzaktan okunmazsa robot kutuları bulmak için çok gezer; etiket denemesi bunu gösterecek.
- **Robot alanın yerini başlangıç yerinden biliyor.** Yolda biriken hatayı kolondaki D etiketi düzeltir: robot alana girmeden etikete bakar. Etiket görünmezse alanı ıskalayabilir.
- **Çapraz kutu:** kutunun dönüklüğü etiketin eninden ölçülüyor; bunun ne kadar doğru olduğu robotta denenmeli. Çatal ancak kutuya neredeyse dik girerse alabiliyor.
- **Engel:** başta yalnız "görünce yana kaç" var; engelin etrafından planlı geçme yok. Ön ultrasonikler 15° dışa baktığı için tam önde dar bir kör şerit var: robot engele ucundan yaklaşırsa ne ultrasonik ne kamera görüyor. Bu yüzden engelin iki ucuna da F etiketi yapıştırılıyor; simülasyonda çarpmayı 5 kat azalttı.
- **Kameranın görüş açısı** (`KAMERA_DERECE_PIKSEL`) ve eğimi (`KAMERA_EGIM_DERECE`) ölçülmedi; kolon etiketiyle konum düzeltme bunlara bağlı.
- **WiFi koparsa uzaktan durdurma çalışmaz**, görev sürer. Geriye güç anahtarı kalır.
