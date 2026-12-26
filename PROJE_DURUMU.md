# MECE-309 Otonom Forklift Robotu: Proje Durumu

> **Son güncelleme: 26 Aralık 2026.** Bu dosya projenin güncel özeti: amaç, şu anki durum, verilen kararlar, yapılacaklar ve açık sorular. Her değişiklikte güncellenir. Kurulum, kablolama ve kod yükleme adımları [README.md](README.md)'de.

## Kısaca

- **Ne yapıyoruz:** sahaya rastgele konmuş 3 kutuyu kendi başına bulan, forkliftle alan ve bırakma alanına götüren bir robot (MECE-309, Proje 2: Item relocating robot).
- **Son gün:** 31 Aralık 2026 Perşembe.
- **Şu an:** eski gövde söküldü, robot yeni gövdeyle (R10) baştan kuruluyor. Eski gövdede otonom görev hiç çalışmadı. **Yeni, sade kod ve yeni telefon arayüzü yazıldı** (26 Aralık), simülasyonda bulunan hatalar düzeltildi; iki kart için derleniyor, **robotta hiç denenmedi**. Kamera için AprilTag etiketleri planlandı; önce bir deneme yapılacak.
- **İlk hedef:** üç kutuyu da bırakma alanının içine bırakmak. Kutuları düzgün sıraya dizmek sonraki aşama.

### Kaldığımız yer (26 Aralık gecesi)

- **Bugün yapılan:** kod ve arayüz sade şekilde yeniden yazıldı; genel kontrol; kod bilgisayarda simülasyonla denendi. Simülasyonda bulunan hatalar düzeltildi, saha düzeni ekibin çizimine göre koda kondu (kolon alanın arkasında, tek kolon etiketi D). Repodaki son kod simülasyonda 40 rastgele yerleşimde ortalama **2,70 kutu**, denemelerin **%78'inde üç kutu** (robotta değil). Etiket belgeleri ve README buna göre güncellendi.
- **26 Aralık öğlen:** R10'un kutu oturdu sensörü (TCRT5000, D4) belgelere işlendi; ayar testi yapıldı, varsayılanlar en iyi sonuca göre güncellendi (karar 20). Ekip kararı: bütün montaj bitmeden teste geçilmeyecek; montaj bitince kod yüklenip testlere geçilecek.
- **README, R10 montaj kılavuzunun elektrik ve test adımlarıyla (20-63) karşılaştırıldı:** pinler ve kablolar aynı. README'ye "Montaj bittiyse buradan devam" sırası, R10'daki güç bağlantısı (iki pil yatağı paralel, sigorta ve koruma kartı yok, pil ölçme kuralı), mini breadboard satırları ve servo adımları eklendi. Ekip arkadaşı montajı pazar günü bitirecek.
- **Yarın ilk iş (yazılım):** robot gördüğü kutuların yerini aklında tutsun, bir kutuyu bıraktıktan sonra yeniden aramak yerine diğerine doğrudan gitsin. Simülasyonda zamanın %58'i kutu aramaya gidiyor.
- **Verilen kararlar (26 Aralık gecesi):** engelin iki ucuna da F etiketi yapıştırılacak (karar 19). Simülatör repoya eklenmeyecek; yalnız bu bilgisayarda, `yerel_araclar/` klasöründe kalıyor.
- **Ekipten beklenen:** etiket denemesi, R10'un kurulması, ölçüler (alan, çatal ve kutu boşluğu, kamera yüksekliği).

---

## 1. Görev

### Şartname (hocanın belgesi)

- Saha 4×4 m ya da 3×3 m; siyah bant ve bina duvarıyla sınırlı.
- İki seçenekten biri: 2 kutuyu bırakma alanında üst üste koymak **ya da** 3 kutuyu alana yan yana dizmek. **Biz yan yana dizmeyi seçtik.**
- Yan yana dizerken kutular arasında 1–7 cm boşluk olmalı, kutuların açı farkı en fazla 10°. Kutular alanın içinde ya da alanın bandının üstünde olabilir.
- Bırakma alanı yaklaşık 50×50 cm, siyah bantla belirli.
- Robot herhangi bir başlangıç noktasına, kutular herhangi bir yere konabilir.
- Ortada tek bir engel var: 1 m uzunluğunda, 5–10 cm genişliğinde.
- Gruplar engelin, kutuların ve kutuların toplandığı alanın üstüne istediğini koyabilir.
- Her türlü kamera ve sensör serbest. Ek ekipman sahanın içine ya da dışına kablolu ya da kablosuz konabilir, ama **robota sahadan kablo bağlanamaz**.
- Gezinme ve taşıma yöntemi serbest.

### Gerçek saha ve hocanın verdiği izinler (ekipten gelen bilgi)

Şartnameden farklı olan yerler **kalın**.

| Konu | Bilgi |
|---|---|
| Saha | **5 m × 6 m** |
| Zemin | Beyaz, betona benzer |
| Bant | **Koyu yeşil.** Saha sınırı ve bırakma alanı aynı bantla çizili |
| Bırakma alanı | **Sahanın bant olan iki kenarının birleştiği köşede, sahanın içinde** (kullanıcının çizimi, 26 Aralık). Sahanın öbür iki kenarı duvar; alanın yanında duvar yok. **Bina kolonu sahanın dışında, alana bitişik:** kolonun bir yüzü alanın bir kenarını oluşturuyor. Sahanın alt bandı alanın altından geçiyor. Alanın sahaya bakan tek kenarı giriş kenarı, orada bant var. Ölçüsü okulda ölçülecek |
| Kutular | 3 özdeş, kırmızı, 10 cm küp. Dört yüzünün altında da çatal boşluğu var (masa bacakları gibi). En fazla yaklaşık 100 g. Hoca rastgele yere ve yöne koyuyor; duvara, banda, engele ya da alana değmiyorlar |
| Engel | 1 m, 5–10 cm geniş, **zemin renginde** (kamera ayırt edemeyebilir). **Rastgele bir yere** konuyor. Üstüne istediğimizi yapıştırabilir, yüksekliğini artırabiliriz |
| Esneklik | Hoca kutuların ve engelin üstüne istediğimizi yapıştırmamıza izin verdi |
| Süre | 10 dakika. Bu sürede istediğimiz kadar deneyebiliriz; belki sonra bir hak daha verilir |
| Başlangıç | Sahayı hoca hazırlıyor. 10 dakika içinde robotu telefondan sürebilir, istediğimiz yere koyabilir, haritalama yapabiliriz. 10 dakikanın sonunda kutular alanda olmalı |
| Otonomluk | Hoca **tamamen otonom** taşıma istiyor |
| Görev sırasında müdahale | Takılınca DURDUR'a basıp kurtarıp devam etmenin serbest olup olmadığı kesin değil; hoca esnek davranıyor |

---

## 2. Şu anki durum (26 Aralık 2026)

### Donanım

- **Eski gövde söküldü.** Yeni gövde **R10**, ekip arkadaşının hazırladığı 3D modelden basılıyor. Henüz kurulmadı.
- R10'da parçalar eskisiyle aynı, **pin bağlantıları değişmiyor**. Kamera bir direğin üstünde ve 15° aşağı eğik. Çatal raylarda dikey kayıyor ve MG996R servoyla kalkıyor.
- **R10 tasarımına göre (ölçülmedi):** çatal yaklaşık 26 mm kalkıyor; kutu iki yan çubuğun arasından girip arkası sensör yuvasının düz yüzüne dayanıyor, çatalın kalkık ucu kutunun önünden çıkıyor. Tasarım telefonda **Çatalı sokma yolu 230 mm, Kutunun yeri 162 mm** girilmesini söylüyor (koddaki varsayılanlar 150 ve 200).

| Parça | Görevi |
|---|---|
| Arduino Mega 2560 | Robotun beyni (`otonom_arac/` kodu) |
| Wemos D1 mini (ESP8266) | WiFi ağı ve telefon arayüzü (`wifi_kumanda/` kodu) |
| HuskyLens V1 | Kamera; nesneleri kendisi tanıyıp Mega'ya yalnız ID ve konum sayılarını gönderiyor |
| MPU6050 | Jiroskop: robotun ne kadar döndüğünü ölçer |
| 2 sarı TT motor, 65 mm tekerlek, sarhoş teker | Yürüme |
| L298N | Motor sürücü |
| 2 LM393 hız sensörü (enkoder) | Tekerin ne kadar döndüğünü sayar |
| 3 TCRT5000 | Çizgi sensörü: önde iki, arkada bir |
| 1 TCRT5000 (dördüncü) | "Kutu oturdu" sensörü, çatalın arkasındaki yuvada; sipariş verildi |
| 3 HC-SR04 | Ultrasonik mesafe: önde iki, arkada bir |
| MG996R | Çatal servosu |
| 2×2 18650 pil, 2 XL4015 | Güç (R10 parça listesine göre) |

| Bağlantı | Mega pini |
|---|---|
| Motor sürücü | D5 (PWM), D6, D7: sol motor · D8, D9, D10 (PWM): sağ motor |
| Enkoderler | D2 sol, D3 sağ |
| Çizgi sensörleri (AO ucu) | A0 sol, A1 sağ, A2 arka |
| Ultrasonikler (Trig/Echo) | D22/D23 sol, D24/D25 sağ, D26/D27 arka |
| Çatal servosu | D11 |
| Kutu oturdu sensörü (TCRT5000 DO) | D4 |
| HuskyLens ve MPU6050 (I2C) | D20 (SDA), D21 (SCL) |
| D1 mini (Serial1) | D18 (TX1) → bölücüyle D1 mini D5 · D19 (RX1) ← D1 mini D6 |

### Eski gövdede denenenler (24–25 Aralık)

| Konu | Sonuç |
|---|---|
| Motorlar | Çalıştı. Sağ motor koddan ters çevrildi. Telefonla sürerken bazen tek teker döndü; telefondaki hız iki yerden kısıldığı için motora en fazla %36 gidiyordu. Sebep kesinleşmedi |
| HuskyLens | Color Recognition'da ID1 kutular, ID2 engel öğretildi ve tanındı. Başka ID öğretilmedi |
| Çatal servosu | Çalıştı |
| Çizgi sensörleri | Bandı zeminden ayırdı. Robot açılırken bandın üstündeyse ters okuyor: açılışta düz zeminde durmalı |
| Enkoderler | Sol saydı. **Sağ enkoder (D3) saymadı**: ışığı yanıyordu, sebebi bulunamadı |
| Jiroskop | USB takılı değilken açı değişmiyordu. Sebep koddaki bir kuraldı, kodda düzeltildi; robotta denenmedi |
| Ultrasonikler | Sonucu bilinmiyor |
| Telefon arayüzü | Robotla kullanıldı |
| Otonom görev | **Çalışmadı**: robot sürekli kendi etrafında döndü, kutu görünür olduğu halde ona yaklaşmadı. Koddaki düzeltmelerden sonra da robotta düzelmedi |
| Haritalama | Robotta hiç denenmedi |

### Yazılım

- **Kod baştan, sade yazıldı (26 Aralık).** Eski koddaki haritalama ve yol planlama çıkarıldı. Görev akışı: kutu ara (yavaş, sürekli dönerek) → kutuya git → çaprazsa karşısına geç → hizalan → çatalı sok, kaldır, kontrol et → alanın önüne git → banda dik hizalan → bırak → geri çık. Kamera etiket modunda (Tag Recognition), renk moduna bir ayarla geçiliyor.
- **Durum:** Mega ve D1 mini kodu hatasız derleniyor. **Robotta hiç denenmedi.** Telefon arayüzü bilgisayarda, robotu taklit eden küçük bir programla denendi: sayfalar açılıyor, ayar değişikliği robota ulaşıyor.
- **Yeni arayüz:** tek ekran. Laptopta üç sütun: kamera vizörü ve sensörler, görev ve sürüş (joystick ya da ok tuşları), günlük. Testler ve Ayarlar sağdan açılan panellerde; açıkken kamera ve sensörler görünmeye devam eder. DURDUR hep görünür (laptopta sağ üstte ikaz şeritli, telefonda altta). Her düğmenin yanında bilgi (i) düğmesi var. Telefonda paneller alt alta.
- **ayarlar.h** tablo halinde: her ayarın değeri adının yanında; telefondaki Ayarlar paneli aynı sırayı kullanıyor.
- Kalibrasyon sıfırlandı. Yeni kod yüklenince robotun hafızasındaki eski ayarlar ve harita kendiliğinden silinir.
- **Genel kontrol (26 Aralık):** ayar tablosu ile telefon arayüzü (o zaman 39 ayar: sıra, sınırlar, varsayılanlar), telefonun gönderdiği komutlar, Mega ile D1 mini arasındaki satırlar karşılaştırıldı; uyumsuzluk yok. Düzeltilenler: tarama hızının varsayılanı %35 → %20, çapraz sınırı 12° → 15°, kutunun dönüklüğü 6 ölçümün ortalamasından hesaplanıyor (tek tek ölçümler açıyı büyük gösteriyordu), arayüzde ayar çubuğu bırakılınca ok tuşları yine robotu sürüyor. Bağlantı resimleri R10'a göre güncellendi (iki XL4015, sol motor B kanalında, D4 çatal anahtarı); eski yerleşim, saha, akış ve arayüz resimleri silindi. Etiket belgelerindeki "Mega kamerayı Color Recognition'a alıyor" uyarısı yeni koda göre düzeltildi.
- **Simülasyon testi (26 Aralık, robotta DEĞİL):** Mega kodu bilgisayarda, sanal bir sahada çalıştırıldı (kod değiştirilmeden derlendi; motor, enkoder, jiroskop, çizgi, ultrasonik, servo ve HuskyLens sahte). İlk denemede saha yanlış kurulmuştu (alanın yanında duvar, kolon köşede); o sonuçlar (0,07 ve 1,27 kutu) geçersiz. Saha kullanıcının çizimine göre yeniden kuruldu (6×5 m, kolon alanın arkasında). Varsayımlar ölçülmedi: dönüş yarıçapı ~250 mm (R10 tasarımcısının değeri), kamera yerden 150 mm ve 15° aşağı, kutu etiketi ~1,3 m'den okunuyor, kutudaki çatal boşluğu 80 mm ve çatal 60 mm, alan 50×50 cm. Sonuçlar (40 rastgele yerleşim, ortalama kutu / üç kutunun da alana girdiği deneme): **mevcut kod 0,82 / %5**; önerilen düzeltmelerle 2,50 / %70; alana girmeden kolon etiketine bakıp kayma düzeltilince 2,70 / %78 (alan dışına bırakılan kutu kalmadı); ekip engelin iki ucuna da F etiketi yapıştırırsa 2,88 / %88 (engele çarpma 5 kat azaldı). Ön ultrasonikleri düz öne çevirmek sonucu kötüleştirdi. Mevcut kodda bulunan sorunlar: (1) ultrasonik dönmeden önceki eski ölçümü kullanıyor, robot olmayan engelden kaçıyor; (2) kutuya yaklaşırken ultrasonik kutunun kendisini engel sanıyor; (3) kutunun dönüklüğü etiketten büyük ölçülüyor (gerçek 10° → 16-21°), robot fazla yana kayıp kutuyu kaybediyor; (4) kutu çatala oturunca etiketi görünmüyorsa "Kutu alındı" kontrolü atlanıyor; (5) kolon etiketine uzaklık %15-20 kısa hesaplanıyor; (6) koddaki kolon etiketi yeri çizimdeki sahaya uymuyor; (7) uzaktaki kutu okuma sınırında görünüp kayboluyor, robot aynı kutuyu aramaya dönüp duruyor. **Düzeltmeler 26 Aralık'ta koda kondu**; repodaki kod simülasyonda yine 2,70 kutu / %78 veriyor. Ayrıca kolonda tek etiket kaldı (E ve kolon eni ayarları çıktı, 37 ayar), engel etiketi ID5 oldu. **Ayar testi (R10 tasarımındaki çatal ölçüleriyle, engelin uçlarında F, aynı 100 rastgele yerleşim; ortalama kutu / üç kutunun da alanda olduğu deneme / kalkmayan kutu denemesi (deneme başına) / yanlış "alındı" (toplam) / üç kutu süresi):** A şimdiki varsayılanlar (150 mm, 200 mm, sensör yok, %60): 2,55 / %65 / 5,70 / 33 / 4:01; B sokma yolu 230, kutunun yeri 162: 2,58 / %63 / 1,67 / 32 / 3:44; C B + kutu oturdu sensörü: 2,80 / %86 / 1,29 / 0 / 3:41; **D C + sürüş hızı %40: 2,90 / %92 / 1,51 / 0 / 4:15**; E B + hız %40, sensörsüz: 2,60 / %68 / 1,74 / 25 / 4:13. Sonuç: 230/162 kalkmayan kutuyu 3,4 kat azaltıyor ama tek başına başarıyı değiştirmiyor, çünkü sensör yokken kalkmayan kutu bazen "alındı" sayılıyor ve robot boşuna alana gidiyor. Asıl farkı sensör yapıyor; hız %40 biraz daha ekliyor ama üç kutu ~35 s geç bitiyor. **Varsayılanlar D'ye göre güncellendi** (sokma yolu 230, kutunun yeri 162, hız %40, kutu oturdu sensörü açık). Repodaki kodla tekrar çalıştırıldı: yine 2,90 kutu / %92 (sensör açıkken). Kalan zayıf yerler: zamanın %58'i kutu aramaya gidiyor; kutu alma denemelerinin ~%30'unda çatal açılı girip kutuyu itiyor (çatal toleransı ölçülmedi). Simülasyon robotun çalışacağını göstermez; etiket denemesi ve robotta deneme yine şart.

---

## 3. Verilen kararlar

| # | Karar | Neden |
|---|---|---|
| 1 | **İlk hedef: üç kutuyu alanın içine bırakmak.** Yan yana, 1–7 cm aralıkla dizmek sonra | Süre kısa; önce temel iş çalışmalı |
| 2 | **Kod sade, baştan yazılacak:** kutuyu bul → yaklaş → hizalan → al → alanı bul → git → bırak → geri çekil → tekrarla. Engel için başta yalnız "görünce dolaş". Her adım robotta çalıştıkça yenisi eklenecek | Eski karmaşık kod robotta çalışmadı |
| 3 | **Kamera: Tag Recognition (AprilTag)** planlandı. Önce deneme yapılacak. Etiket yeterince uzaktan okunmazsa: uzaktaki kutuyu Color Recognition ile bulup yaklaşınca Tag Recognition'a geçmek | Kutular özdeş olduğu için renk tanımada üçü de aynı görünüyor; etiketle her kutu ayrı tanınır. Engel zemin renginde |
| 4 | **Etiket düzeni:** A, B, C = Kutu 1, 2, 3 (her kutunun dört yüzüne kendi harfi, çatal boşluğunun tam üstüne, 6 cm) · D = kolonun alana bakan yüzünün ortası, alanın tam arkası (15 cm). Kolonun sahadan görünen tek yüzü bu; E etiketi yok (çizimden sonra, 26 Aralık) · F = engelin iki uzun yüzüne üçer, iki ucuna birer tane (7 cm). HuskyLens'e A, B, C, D, F sırasıyla öğretilir, ID1–ID5 olur. Ayrıntı: [belgeler/Etiketler_Bas_Kes_Yapistir.docx](belgeler/Etiketler_Bas_Kes_Yapistir.docx) | Kutu kimliği, çatal hizası, alanın yeri ve engel tek yöntemle çözülüyor |
| 5 | **Engel en az 12 cm'ye yükseltilecek** ve R10'daki ön ultrasoniklerden en az 5 cm yüksek olacak | Zemin renginde olduğu için kamera ve ultrasonik kaçırmasın |
| 6 | **Robot her denemede alanın giriş kenarının (sahaya bakan, bantlı kenar) önüne, sahaya bakarak konacak.** Kolon robotun arkasında, alanın gerisinde kalır; saha robotun solunda (SAHA_SAGDA = 0) | Robot alanın yerini başlangıçtan bilir, haritalamaya gerek kalmaz. Kolondaki etiketler yolda biriken hatayı düzeltir |
| 7 | **Bant karışıklığı:** robot kolondaki etiketi yakında görüyorsa ya da alanın yerine gelmişse bandı "alan" sayar, değilse "saha sınırı" | Saha sınırı ve alan aynı bantla çizili |
| 8 | **Bırakılan kutu tekrar alınmaz:** robot bıraktığı kutunun etiketini (A, B ya da C) hatırlar, ayrıca alanın içindeki kutuları yok sayar | Bırakılan kutu da kamerada görünüyor |
| 9 | **Tarama:** robot yavaş ve sürekli dönecek, kameraya her an bakacak, kutuyu görünce hemen duracak | 30°'lik hızlı adımlarda kamera kutuyu yakalayamıyordu |
| 10 | **Çapraz kutu:** robot kutunun etiketinin ortasını çatalın ortasına getirir; etiketin daralmasından kutunun döndüğünü anlar ve kutunun bir yüzünün karşısına geçer | Çatal kutuya ancak dik girerse alabiliyor |
| 11 | **Çatala "kutu oturdu" sensörü** eklenecek: mikro anahtar yerine dördüncü bir TCRT5000, R10'da çatalın arkasındaki yuvada | Robot çatalı ne zaman kaldıracağını tahminle değil, kutu dayanınca anlar |
| 12 | **Kutular kâğıtla kaplanmayacak** | Ekip kararı |
| 13 | **Ayarlar:** telefondan değiştirilen değer anında robota geçer ve robotun hafızasında kalır; telefondan kaydedilen değer geçerlidir. `ayarlar.h`'de bir ayar değiştirilip kod yüklenirse o ayar için `ayarlar.h`'deki değer geçerli olur | Kalibrasyon kolay olmalı; iki yerden de değiştirilebilsin |
| 14 | **Telefon arayüzü yeniden yapıldı, tek ekran:** kamera, görev, sürüş, sensörler ve günlük aynı ekranda; Testler ve Ayarlar sağdan açılan panellerde; her düğmenin yanında bilgi (i) düğmesi; joystick ile ok tuşları arasında geçiş; tek hız ayarı; ayarlarda −/+ ve kaydırma çubuğu; laptop ve telefon için ayrı düzen | Eski arayüz anlaşılmıyordu; laptopta da rahat kullanılsın |
| 15 | **Canlı kamera görüntüsü yok.** HuskyLens Arduino'ya görüntü göndermiyor, yalnız sayılar gönderiyor; arayüz kameranın gördüğü nesneleri yerleriyle çizecek | Donanım sınırı |
| 16 | **DURDUR her zaman çalışır.** Robot telefondan durdurulup sürülebilir | Güvenlik, hoca uzaktan kumandaya izin verdi |
| 17 | **Kutular alanda derinden sığa tek sıra bırakılır:** ilk kutu kolonun dibine, aralarında ~5 cm, alanın ortasından (çizimden sonra kayma kaldırıldı) | Robot hep aynı çizgide girip çıkar, bıraktığı kutulara çarpmaz; sıra 1-7 cm kuralına da uyabilir |
| 18 | **"Kutu oturdu" sensörü D4'e bağlanacak:** TCRT5000'in DO ucu D4'e, AO boş. Varsayılan açık (karar 20) | D4 boştaydı. Kod sensörü "DO düşük = kutu var" diye okur, TCRT5000 modülü kutuyu görünce DO'yu düşürür; kod değişikliği gerekmiyor |
| 19 | **Engelin iki ucuna da birer F etiketi** (7 cm, uzun yüzlerdekiyle aynı). Uç 9 cm'den darsa önce uca en az 9 cm genişliğinde karton | Ön ultrasonikler robotun tam önünü göremiyor; engele ucundan yaklaşınca ne ultrasonik ne kamera görüyordu. Simülasyonda çarpma 5 kat azaldı, sonuç 2,70'ten 2,88 kutuya çıktı |
| 20 | **Varsayılan ayarlar R10'a göre: çatalı sokma yolu 230 mm, kutunun yeri 162 mm, sürüş hızı %40, kutu oturdu sensörü açık.** Bütün montaj bitmeden test yapılmayacak, kod tam kurulmuş robota yüklenecek; sensör yoksa telefondan "Yok" yapılır | 230 ve 162 R10 tasarımının değerleri. Simülasyonda 100 yerleşimde bu ayarlar ve sensörle üç kutu oranı %65'ten %92'ye çıktı. Sensör takılı değilken açık kalırsa robot hiçbir kutuyu alamaz |

---

## 4. Yapılacaklar

### Ekip

- [ ] **Etiket denemesi:** [belgeler/HuskyLens_Etiket_Denemesi.docx](belgeler/HuskyLens_Etiket_Denemesi.docx). Etiket ne kadar uzaktan ve hangi açıdan okunuyor? Sonuç tablosu ve fotoğraflar gönderilecek
- [ ] **Etiketleri bas, kes, yapıştır:** [belgeler/Etiketler_Bas_Kes_Yapistir.docx](belgeler/Etiketler_Bas_Kes_Yapistir.docx). Deneme sonucu gelene kadar maskeleme bandıyla geçici
- [ ] **HuskyLens'e A, B, C, D, F etiketlerini öğret** (Tag Recognition) ve hangi harfin hangi ID olduğunu yaz
- [ ] **Engeli yükselt** (en az 12 cm) ve F etiketlerini yapıştır: uzun yüzlere 3'er, uçlara 1'er. Uç 9 cm'den darsa önce uca en az 9 cm genişliğinde karton
- [ ] **R10'u kur** (pazar günü bitecek), sonra README'deki "Montaj bittiyse buradan devam" sırası
- [ ] **Sağ enkoderin** sayıp saymadığını kontrol et
- [ ] **Çataldaki "kutu oturdu" sensörünü (TCRT5000) tak**, ayar vidasıyla ayarla ve üç etiketli kutunun dört yüzüyle dene (R10 montajı adım 58-62). Sensör etiketin siyah yerine bakarsa kutuyu görmez
- [ ] **Ölç ve yaz:** bırakma alanının iki kenarı (okulda), kolonun bir yüzünün eni, kutudaki çatal boşluğunun eni ve yüksekliği, R10'da HuskyLens merceğinin ve ön ultrasoniklerin yerden yüksekliği, çatalın genişliği ve kaç mm kalktığı, engelin yeni yüksekliği
- [ ] **Çizgi sensörlerini gerçek sahadaki koyu yeşil bantta dene**
- [ ] **Hocaya sor:** görev sırasında DURDUR'a basıp robotu kurtarıp devam ettirmek serbest mi?

### Yazılım

- [x] Yeni Mega kodu: sade görev akışı (karar 2), Tag Recognition (karar 3), yavaş sürekli tarama (karar 9)
- [x] Yeni telefon arayüzü (karar 14) ve okunaklı `ayarlar.h` (karar 13)
- [x] README'yi yeni koda ve yeni gövdeye göre güncelle
- [x] Simülasyonda bulunan düzeltmeleri ve çizimdeki saha düzenini koda koy (26 Aralık)
- [x] Etiket belgesini çizime göre güncelle: kolonda tek etiket, alana bakan yüzün ortasında
- [ ] **Sıradaki:** gördüğü kutuların yerini hatırlama (arama süresini kısaltmak)
- [ ] Robot kurulunca: kodu robotta dene, Günlük'e göre düzelt
- [ ] Etiket denemesinin sonucuna göre kamera yöntemini kesinleştir

### Önerilen takvim

R10 en geç 28 Aralık'ta kurulursa. Robot olmadan hiçbir şey robotta doğrulanamadığı için en uzun iş R10'un kurulması.

| Gün | Ekip | Yazılım |
|---|---|---|
| 26–27 Aralık | Etiket denemesi; R10 baskı ve montaj | Yeni Mega kodu ve arayüz; arayüz önce bilgisayarda gösterilir |
| 28 Aralık | R10 kurulur; parçalar tek tek denenir; kalibrasyon | Denemelere göre düzeltmeler |
| 29 Aralık | Tek kutuyla al ve bırak | Düzeltmeler |
| 30 Aralık | Okulda gerçek sahada: bant, alan ölçüsü, ışık; üç kutu ve engel | Düzeltmeler |
| 31 Aralık | Gösterim | |

R10 daha geç kurulursa öncelik tek kutuyu alıp alana bırakmak.

### Robot kurulunca deneme sırası

1. Parçaları tek tek dene: motorlar, enkoderler, jiroskop, çizgi sensörleri, ultrasonikler, kamera, çatal
2. Kalibrasyon: düz gitme, dönme, çatal açıları, çizgi eşiği
3. Tek kutuyla: bul, yaklaş, al
4. Alanı bul ve kutuyu bırak
5. Üç kutu
6. Engelle birlikte

---

## 5. Açık sorular

| Soru | Neden önemli |
|---|---|
| Bırakma alanının ölçüsü ne? | Robot banttan sonra ne kadar içeri gireceğini buna göre bilecek |
| Etiket ne kadar uzaktan ve hangi açıdan okunuyor? | Kameranın yalnız etiketle mi, renkle birlikte mi kullanılacağını belirliyor |
| HuskyLens bu etiket ailesini (AprilTag 36h11) okuyor mu? | Etiketler bu aileden üretildi; DFRobot'un verdiği dosyanın adı TAG36H11. Kamera çerçeveye almazsa aile değişir |
| Görev sırasında müdahale serbest mi? | Takılınca kurtarma yapılıp yapılamayacağı |
| R10 ne zaman kurulu olacak? | Robotta deneme ancak o zaman başlayabilir. Ekip arkadaşı montajı pazar günü bitirecek |
| Elde 5 A sigorta var mı? | R10'un pil hattında sigorta ve koruma kartı yok; varsa pil soketi ile anahtar arasına takılması güvenliği artırır |
| Kutudaki çatal boşluğu ve çatal ne kadar geniş? | Çatal kutuya ne kadar açıyla girebiliyor, kutu alma başarısını bu belirliyor |

---

## 6. Belgeler ve dosyalar

| Dosya | İçerik |
|---|---|
| [README.md](README.md) | Kod yükleme, kurulum, kablolama, kalibrasyon, görev ve sorun giderme adımları |
| [PROJE_DURUMU.md](PROJE_DURUMU.md) | Bu dosya: güncel özet |
| [belgeler/HuskyLens_Etiket_Denemesi.docx](belgeler/HuskyLens_Etiket_Denemesi.docx) | Etiket denemesi: adımlar ve sonuç tablosu |
| [belgeler/Etiketler_Bas_Kes_Yapistir.docx](belgeler/Etiketler_Bas_Kes_Yapistir.docx) | Gerçek boyutlu etiketler ve nereye nasıl yapıştırılacakları |
| [otonom_arac/](otonom_arac/) | Mega kodu. Ayarlar tablosu [ayarlar.h](otonom_arac/ayarlar.h) içinde, görev akışı [gorev.ino](otonom_arac/gorev.ino)'da |
| [wifi_kumanda/](wifi_kumanda/) | D1 mini kodu ve telefon arayüzü (`sayfa.h`) |
| [gorseller/](gorseller/) | Bağlantı resimleri (R10). Kaynağı `gorseller/kaynak/ciz.js` |

---

## 7. Geçmiş

| Tarih | Ne oldu |
|---|---|
| Aralık başı | Parçalar alındı (Mega, D1 mini, HuskyLens, sensörler). İlk kod, telefon arayüzü ve README yazıldı; kod yalnız bilgisayarda simülasyonla denendi |
| 15–17 Aralık | İlk gövde çizimi (R08) baskıya uygun değildi; R09 tasarlandı. İlerleme sunumu hazırlandı. Kodda iki hata düzeltildi |
| 24–25 Aralık | Robot kuruldu, parçalar tek tek denendi. Kamera Color Recognition'a geçti. Haritanın kalıcı kaydı ve tek telefon arayüzü eklendi. Görev robotta denendi, çalışmadı |
| 26 Aralık | Yeni gövde R10'a geçildi. Kalibrasyon sıfırlandı, simülasyon sonuçları silindi. Bu dosyadaki kararlar verildi, etiket belgeleri hazırlandı. Kod ve telefon arayüzü sade şekilde baştan yazıldı, README yeni koda göre yeniden yazıldı. Arayüz tek ekrana alındı (laptop düzeni, WASD ile sürüş). Bütün sisteme genel kontrol yapıldı, eskiden kalanlar düzeltildi. Saha düzeni kullanıcının çizimiyle netleşti (kolon alanın arkasında, alanın yanında duvar yok). Kod bu sahada simülasyonda denendi: eski kod 0,82 kutu, düzeltmelerle 2,70 kutu (robotta değil). Düzeltmeler koda kondu; kolonda tek etiket (D), etiket belgeleri ve README güncellendi |
