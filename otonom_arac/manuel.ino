// =====================================================================
//  TELEFON: sürüş, haritalama ve görev sırasında müdahale
//
//  Görev sürerken telefon bağlantısı koparsa görev DEVAM eder (robot otonom).
//  Telefondan sürülürken bağlantı koparsa robot DURUR (son komutla kaçmasın).
//  Görevde DURDUR'a basılır ya da kol oynatılırsa kontrol telefona geçer;
//  robot "Devam et" denene kadar kendiliğinden hareket etmez.
// =====================================================================

// Görev ya da uzun bir hareket sürerken gelen satırlar. motorlar() ve bekle() içinden
// sürekli çağrılır, bu yüzden robot ne yapıyor olursa olsun komut hemen görülür.
void hatIsle() {
  if (!kesilebilir) return;
  telemetriGonder();
  while (hatOku()) {
    int a, b;
    char k;
    if (sscanf(hatTampon, "V,%d,%d", &a, &b) == 2) {
      sonManuelMs = millis();
      if (a != 0 || b != 0) kontroluAl();
    } else if (sscanf(hatTampon, "C,%d,%c", &a, &k) == 2 && a != sonSiraNo) {
      sonSiraNo = a;                       // öbür komutlar hareket sürerken uygulanmaz
      if (k == 'D') kontroluAl();
    }
  }
}

// Motorları hemen durdur, yapılan işi yarıda kes, kontrolü telefona ver. Geri dönmez.
void kontroluAl() {
  kesilebilir = false;
  solKomut = sagKomut = 0;
  motorYaz(PIN_SOL_PWM, PIN_SOL_IN1, PIN_SOL_IN2, 0, false);
  motorYaz(PIN_SAG_PWM, PIN_SAG_IN3, PIN_SAG_IN4, 0, false);
  kameraEngelKullan = true;
  arkaCizgiYoksay = false;
  engelIcindeyiz = 0;
  if (gorevBasladi) duraklatildi = true;
  Serial.println(F("[TELEFON] durduruldu"));
  longjmp(kesmeNoktasi, 1);
}

void manuelDongusu() {
  odometriGuncelle();
  while (hatOku()) {
    manuelKomut(hatTampon);
    if (gorevBasladi && !duraklatildi) return;
  }
  // Sürerken bağlantı koparsa robot son komutla kaçıp gitmesin
  if (millis() - sonManuelMs > MANUEL_ZAMAN_ASIMI_MS && (solKomut != 0 || sagKomut != 0)) fren();
  usGuncelle();
  if (millis() - sonKameraDenemeMs > 250) {
    sonKameraDenemeMs = millis();
    kameraGuncelle();
  }
  telemetriGonder();
  if (Serial.available()) {                // USB'den test menüsü
    kesilebilir = true;
    kalibrasyonDongusu();
    kesilebilir = false;
  }
}

void manuelKomut(const char *s) {
  int a, b;
  if (s[0] == 'V') {                       // V,ileri,donus  (-100..100, donus + = sağa)
    if (sscanf(s, "V,%d,%d", &a, &b) != 2) return;
    sonManuelMs = millis();
    int ileri = constrain(a, -100, 100) * HIZ_MANUEL / 100;
    int donus = constrain(b, -100, 100) * HIZ_MANUEL / 100;
    motorlar(ileri + donus, ileri - donus);
  } else if (s[0] == 'C') {                // C,sira,komut
    char k;
    if (sscanf(s, "C,%d,%c", &a, &k) != 2) return;
    if (a == sonSiraNo) return;            // aynı komut tekrar gönderilmiş
    sonSiraNo = a;
    fren();
    if (k == 'D') return;
    kesilebilir = true;                    // uzun işlemler de DURDUR ile kesilebilsin
    manuelIslem(k);
    kesilebilir = false;
  } else if (s[0] == 'A') {                // A,sira,ayar,deger
    int no, deger;
    if (sscanf(s, "A,%d,%d,%d", &a, &no, &deger) != 3) return;
    if (a == sonSiraNo) return;
    sonSiraNo = a;
    if (gorevBasladi && !duraklatildi) return;
    fren();
    kesilebilir = true;
    ayarDegistir(no, deger);
    kesilebilir = false;
  }
}

void manuelIslem(char k) {
  switch (k) {
    case 'Y': catalKaldir(); break;
    case 'A':
      catalIndir();
      tasimaAyarla(false);
      break;
    case 'Z':                              // alanı kaydet: çizgiye hizalan, kaydet, geri çekil
      if (cizgiyeHizalan()) {
        float x0 = odoX, y0 = odoY, t0 = odoTeta;       // kart aranırken dönülecek, konumu şimdi al
        if (!alaniBul() && !cevreyeBak(false, 75)) {   // kart hiç yok
          alaniElleKaydet(x0, y0, t0);
        }
        yoneDon(t0, HIZ_DONUS);
      }
      git(-BIRAKMA_SONRASI_GERI_MM, HIZ_YAVAS, false, false);
      break;
    case 'K':                              // görünen en yakın kutuyu kaydet
      hedefSecili = false;
      if (hedefGoruluyor(true)) {
        float x, y;
        blokKonumu(hedef, KUTU_MESAFE_K, x, y);
        haritayaKutuEkle(x, y);
      }
      break;
    case '1': engelUcuKaydet(0); break;
    case '2': engelUcuKaydet(1); break;
    case 'S': haritaSil(); break;           // yalnız hafızadakini siler, kalıcı kayıt durur
    case 'H': haritaKaydet(); break;        // robotun şu anki yeri başlangıç noktası olur
    case 'L':                               // robot, kaydettiğimiz noktada ve yönde duruyor olmalı
      if (!gorevBasladi) haritaYukle();
      break;

    // Testler (görev sırasında yapılmaz)
    case 'E': if (!gorevBasladi) motorTesti(); break;
    case 'F': if (!gorevBasladi) git(500, HIZ_NORMAL, false, false); break;
    case 'O': if (!gorevBasladi) don(360, HIZ_DONUS); break;
    case 'P': if (!gorevBasladi) kutuTakipTesti(); break;
    case 'X': if (!gorevBasladi) ayarSifirla(); break;

    case 'T': tasimaAyarla(!kutuTasiniyor); break;                         // çatalda kutu var/yok
    case 'N': birakilanKutu = min(birakilanKutu + 1, KUTU_SAYISI); break;  // elle kutu bırakıldı
    case 'M': birakilanKutu = max(birakilanKutu - 1, 0); break;

    case 'G':                              // görevi başlat
      if (gorevBasladi) break;
      gorevBasladi = true;
      gorevBaslangicMs = millis();
      birakilanKutu = 0;                   // önceki görevden kalanları unut
      ilkTaramaYapildi = false;
      ucAramaSayisi = 0;
      alanHataSayaci = 0;
      hedefSecili = false;
      for (uint8_t i = 0; i < haritaKutuAdedi; i++) haritaKutu[i].bakildi = false;
      goreveDon();
      break;
    case 'R':                              // duraklatılan göreve devam
      if (gorevBasladi && duraklatildi) goreveDon();
      break;
    case 'B':                              // görevi bitir, manuelde kal
      gorevBasladi = false;
      duraklatildi = false;
      tasimaAyarla(false);
      durum = BASLANGIC;
      break;
    default: break;
  }
}

// Göreve uygun adımdan gir: çatalda kutu varsa alana, yoksa kutuya
void goreveDon() {
  // Bırakırken kesildiyse: çatal yarıdan aşağıdaysa kutu yerdedir
  if (kutuTasiniyor && catalAci < (FORK_ALT_DERECE + FORK_UST_DERECE) / 2 && FORK_ALT_DERECE < FORK_UST_DERECE) {
    if (durum == KUTU_BIRAK) birakilanKutu = min(birakilanKutu + 1, KUTU_SAYISI);
    tasimaAyarla(false);
  }
  // Alanda bıraktıktan sonra ya da alırken kesildiyse kutuyu sürüklememek için önce geri çekil
  if (!kutuTasiniyor && (durum == KUTU_BIRAK || durum == KUTU_AL)) {
    catalIndir();
    git(-BIRAKMA_SONRASI_GERI_MM, HIZ_YAVAS, false, false);
  }
  duraklatildi = false;
  seritDenemesi = 0;
  kacisSayaci = 0;
  sonIsaretYakinMs = 0;
  if (birakilanKutu >= KUTU_SAYISI) durumDegistir(BITTI);
  else durumDegistir(kutuTasiniyor ? ALAN_ARA : KUTU_ARA);
}
