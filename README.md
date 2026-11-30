# MECE-309 Otonom Araç

Robot rastgele bir noktadan başlar, 3 kırmızı kutuyu HuskyLens ile bulur, forkliftle alır ve mavi kartla işaretlenmiş ~50×50 cm'lik bırakma alanına aralarında 1-7 cm boşlukla yan yana bırakır. Saha sınırındaki siyah bandı TCRT5000, duvarı ve ortadaki engeli HC-SR04 sensörleriyle algılar. Engeli ayrıca üstündeki yeşil şerit sayesinde kamerayla görür.

**Kurulum, bağlantılar, derleme, kalibrasyon ve sorun giderme:** [KURULUM_REHBERI.md](KURULUM_REHBERI.md)

## Durum (30 Kasım 2026)

| Konu | Durum |
|---|---|
| Otonom görev kodu | Yazıldı. Uno ve Mega için derleniyor, **gerçek robotta denenmedi** |
| Enkoder | Kodda var (`ENKODER_VAR 1`). LM393 modülleri alınacak |
| Kalibrasyon | Yapılmadı, `ayarlar.h`'deki değerler tahmini |
| Telefondan manuel sürüş (WiFi) | Planlandı, kodu yok |
| MPU6050 jiroskop | Planlandı, kodu yok |
| Haritalama | Tam harita yok. Robot sadece bırakma alanının yaklaşık yerini hatırlıyor |
| Kamerayı döndürme | İsteğe bağlı, kodu yok |
| Gövde ve çatal | Mekanik tasarım sürüyor |

## Donanım

- **Kart:** Arduino Uno ya da Mega 2560. Aynı kod ikisinde de derleniyor; tek bağlantı farkı HuskyLens kabloları (Uno: A4/A5, Mega: 20/21). WiFi ve kamera servosu için Uno'da boş pin yok, bu yüzden **Mega 2560 + Wemos D1 mini** öneriliyor (takım onayı bekleniyor).
- **Alışveriş listesi (taslak):** [rehber, bölüm 4](KURULUM_REHBERI.md#4-malzeme-listesi)
- **Güç:** 2S2P 18650 (7.4 V). Arduino, DC jaktan değil **VIN pininden** beslenir. Pil yatağının çıkışını bağlamadan önce ölçün; ~14-16 V ise bağlamayın.

## Açık sorular

**Takım:** pil yatağı seri mi, TT motorun mili iki taraftan çıkıyor mu, çatal nasıl kalkacak, robot yükle öne devriliyor mu, kutu kaç gram, TCRT5000'lerin AO pini var mı.

**Hoca:** engelin ölçüsü ve yüksekliği, manuel haritalamanın kuralları (süreye dahil mi, kutular yerinde mi, robot sonra taşınacak mı).

## Kod

Arduino projesi [`otonom_arac/`](otonom_arac/) klasöründe. Bütün ayarlar [`otonom_arac/ayarlar.h`](otonom_arac/ayarlar.h) içinde.
