# MECE-309 Otonom Araç

Robot rastgele bir noktadan başlar, 3 kırmızı kutuyu kamerayla bulur, forkliftle alır ve ~50×50 cm'lik bırakma alanına aralarında 1-7 cm boşlukla yan yana dizer. Ortadaki engelden ve saha sınırından kaçmaya çalışır. Telefondan sürülüp sahası haritalanabilir.

**Kurulum, kalibrasyon, telefon kullanımı ve sorun giderme:** [KURULUM_REHBERI.md](KURULUM_REHBERI.md)

![Sistemin genel görünümü](gorseller/00-genel.png)

## Durum (2 Aralık 2026)

| Konu | Durum |
|---|---|
| Parçalar | Alındı |
| Otonom görev (Mega) | Yazıldı, derleniyor, simülasyonda çalışıyor. **Gerçek robotta denenmedi** |
| Enkoder ve MPU6050 jiroskop | Kodda var |
| Telefondan sürüş (D1 mini, WiFi) | Yazıldı, derleniyor. **Gerçek kartta denenmedi** |
| Haritalama | Telefondan: alan, kutular, engel uçları. Görev sırasında kendiliğinden: yalnızca alan |
| Kalibrasyon | **Yapılacak**, `ayarlar.h`'deki değerler tahmini |
| Kamera döndürme | Kodu yok, D12 ayrıldı |

Simülasyonda (4×4 m, 40 yeni saha) kusursuz tamamlama: engelsiz 38/40, engelli haritasız 25/40, engelli haritalı 28/40. Ayrıntılar ve sınırları: [rehber, bölüm 13](KURULUM_REHBERI.md#13-simülasyon-sonuçları).

## İzlenecek yol

1. Çatal mekanizmasını ve gövdeyi bitirin, parçaları yerleştirin ([bölüm 5](KURULUM_REHBERI.md#5-parçaların-yeri)).
2. Pil yatağını ölçün, düşürücüleri 5.0 V'a ayarlayın, gücü bağlayın.
3. Kabloları aşağıdaki resimlere göre bağlayın.
4. D1 mini'ye `wifi_kumanda`, Mega'ya `otonom_arac` yükleyin.
5. HuskyLens'i eğitin, kalibrasyonu yapın (`CALISMA_MODU 1`).
6. Telefondan sürerek her parçayı deneyin (`CALISMA_MODU 2`).
7. Önce **engelsiz**, sonra engelli görevi çalıştırın (`CALISMA_MODU 0`).

**Hocaya sorulacak:** manuel haritalama süreye dahil mi, robot sonra taşınacak mı; engelin ölçüsü ve yüksekliği.

## Kablo bağlantıları

Soldaki renkli kutu kablonun nereden geldiğini, sağdaki kutu modülün hangi pinine gittiğini gösterir. **Modüllerin pin sırası değişebilir, üstünde yazan isme göre bağlayın.**

### Güç
![Güç](gorseller/01-guc.png)

### Motor sürücü ve motorlar
![Motor sürücü](gorseller/02-motor-surucu.png)

### Enkoderler
![Enkoderler](gorseller/03-enkoder.png)

### Forklift servosu
![Servo](gorseller/04-servo.png)

### Çizgi sensörleri
![Çizgi sensörleri](gorseller/05-cizgi-sensoru.png)

### Ultrasonik sensörler
![Ultrasonik sensörler](gorseller/06-ultrasonik.png)

### HuskyLens ve MPU6050
![HuskyLens ve MPU6050](gorseller/07-kamera-jiroskop.png)

### Wemos D1 mini
![D1 mini](gorseller/08-d1-mini.png)

### Parçaların robot üzerindeki yeri
![Yerleşim](gorseller/09-yerlesim.png)

### Bırakma alanı, mavi kart ve engel şeridi
![Alan ve engel](gorseller/10-alan-ve-engel.png)

## Klasörler

| Klasör | İçerik |
|---|---|
| [`otonom_arac/`](otonom_arac/) | Arduino Mega kodu. Bütün ayarlar [`ayarlar.h`](otonom_arac/ayarlar.h) içinde |
| [`wifi_kumanda/`](wifi_kumanda/) | Wemos D1 mini kodu ve telefon sayfası |
| [`gorseller/`](gorseller/) | Bağlantı resimleri |
