// =====================================================================
//  TELEFON: sürüş, komutlar ve görev sırasında DURDUR
//
//  Görev sürerken telefon bağlantısı koparsa görev DEVAM eder (robot otonom).
//  Telefondan sürülürken bağlantı koparsa robot DURUR (son komutla kaçmasın).
//  Görevde DURDUR'a basılır ya da kol oynatılırsa kontrol telefona geçer;
//  robot "Devam et" denene kadar kendiliğinden hareket etmez.
//
//  Telefondan gelen satırlar:
//    V,ileri,dönüş        sürüş (-100..100, dönüş + = sağa)
//    C,sıra,harf          komut (aşağıda manuelIslem)
//    A,sıra,ayar,değer    ayar değişikliği
// =====================================================================

// Görev ya da uzun bir hareket sürerken gelen satırlar. motorlar() ve bekle() içinden
// sürekli çağrılır, bu yüzden robot ne yapıyor olursa olsun DURDUR hemen görülür.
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
  arkaCizgiYoksay = false;
  if (gorevBasladi) duraklatildi = true;
  gunluk(F("DURDUR: kontrol telefonda"));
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
  if (millis() - sonKameraMs > 150) kameraGuncelle();
  telemetriGonder();
  if (Serial.available()) {                // USB'den test menüsü
    kesilebilir = true;
    testMenusuKomut();
    kesilebilir = false;
  }
}

void manuelKomut(const char *s) {
  int a, b;
  if (s[0] == 'V') {
    if (sscanf(s, "V,%d,%d", &a, &b) != 2) return;
    sonManuelMs = millis();
    a = constrain(a, -100, 100);
    b = constrain(b, -100, 100);
    motorlar(a + b, a - b);
  } else if (s[0] == 'C') {
    char k;
    if (sscanf(s, "C,%d,%c", &a, &k) != 2) return;
    if (a == sonSiraNo) return;            // aynı komut tekrar gönderilmiş
    sonSiraNo = a;
    fren();
    if (k == 'D') return;
    kesilebilir = true;                    // uzun işlemler de DURDUR ile kesilebilsin
    manuelIslem(k);
    kesilebilir = false;
  } else if (s[0] == 'A') {
    int no, deger;
    if (sscanf(s, "A,%d,%d,%d", &a, &no, &deger) != 3) return;
    if (a == sonSiraNo) return;
    sonSiraNo = a;
    if (gorevBasladi && !duraklatildi) return;   // görev sürerken ayar değişmez
    fren();
    kesilebilir = true;
    ayarDegistir(no, deger);
    kesilebilir = false;
  }
}

void manuelIslem(char k) {
  switch (k) {
    case 'G':                              // görevi başlat: robot şu an başlangıç yerinde
      if (gorevBasladi) break;
      odoX = odoY = odoTeta = 0;
      birakilan = 0;
      birakilanMaske = 0;
      tasinanKutu = 0;
      kesifSira = 0;
      almaDenemesi = 0;
      atlananKutu = 0;
      ledAyarla();
      gorevBasladi = true;
      duraklatildi = false;
      gorevBaslangicMs = millis();
      gunluk(F("Gorev basladi"));
      durumDegistir(KUTU_ARA);
      break;
    case 'R':                              // duraklatılan göreve devam
      if (gorevBasladi && duraklatildi) goreveDon();
      break;
    case 'B':                              // görevi bitir, kontrol telefonda kalsın
      gorevBasladi = false;
      duraklatildi = false;
      durum = BEKLIYOR;
      gunluk(F("Gorev bitirildi"));
      break;
    case 'Y': catalKaldir(); break;
    case 'A': catalIndir(); break;
    case 'T':                              // çatalda kutu var/yok (elle düzeltme)
      tasinanKutu = tasinanKutu ? 0 : 9;
      ledAyarla();
      break;
    case 'N': if (birakilan < KUTU_SAYISI) birakilan++; break;   // elle kutu bırakıldı
    case 'M': if (birakilan > 0) birakilan--; break;
    case 'Z':                              // robot başlangıç yerinde: konumu sıfırla
      odoX = odoY = odoTeta = 0;
      gunluk(F("Konum sifirlandi"));
      break;

    // Testler (görev sırasında yapılmaz)
    case 'E': if (!gorevBasladi) motorTesti(); break;
    case 'F': if (!gorevBasladi) duzGitmeTesti(); break;
    case 'O': if (!gorevBasladi) donusTesti(); break;
    case 'Q': if (!gorevBasladi) taramaTesti(); break;
    case 'P': if (!gorevBasladi) kutuTakipTesti(); break;
    case 'K': if (!gorevBasladi) kutuAlmaTesti(); break;
    case 'X':
      if (!gorevBasladi) {
        ayarSifirla();
        gunluk(F("Ayarlar varsayilana dondu"));
      }
      break;
    default: break;
  }
}

// Göreve uygun adımdan devam et: çatalda kutu varsa alana, yoksa kutuya
void goreveDon() {
  duraklatildi = false;
  if (birakilan >= KUTU_SAYISI) durumDegistir(BITTI);
  else durumDegistir(tasinanKutu ? ALANA_GIT : KUTU_ARA);
  gunluk(F("Goreve devam"));
}
