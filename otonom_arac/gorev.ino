// =====================================================================
//  GÖREV AKIŞI
//    KUTU_ARA  : yavaşça dönerek bak; görünmezse sıradaki keşif noktasına git
//    KUTUYA_GIT: kutuyu görüntünün ortasında tutarak yaklaş
//    KUTU_AL   : kutu çaprazsa karşısına geç, hizalan, çatalı sok, kaldır, kontrol et
//    ALANA_GIT : alanın giriş kenarının önüne git, kolon etiketiyle konumu düzelt, alana dön,
//                banda kadar git ve hizalan
//    BIRAK     : kutuyu sıradaki yere bırak, geri çık
//
//  Konum çerçevesi: görev başında robotun durduğu yer (0, 0), baktığı yön 0.
//  x ileri (sahaya doğru), y sola. Alanın giriş bandı x = -BASLANGIC_MESAFESI çizgisinde,
//  alan bu çizginin arkasında. Kolon alanın arkasında (sahanın dışında, alana bitişik); etiketi (D)
//  kolonun alana bakan yüzünün ortasında, girişe bakar. Saha robotun bir yanında (SAHA_SAGDA),
//  öbür yanda alanın altından geçen saha bandı var.
// =====================================================================

// Sahanın olduğu yan: sola +1, sağa -1
float sahaYani() {
  return AYAR(SAHA_SAGDA) ? -1.0 : 1.0;
}

float bantX() {
  return -(float)AYAR(BASLANGIC_MESAFESI);
}

// Nokta bırakma alanının içinde mi (pay kadar geniş)?
bool alandaMi(float x, float y, float pay) {
  float b = bantX();
  return x < b + pay && x > b - AYAR(ALAN_DERINLIGI) - pay && fabs(y) < AYAR(ALAN_GENISLIGI) / 2.0 + pay;
}

// Kolon etiketinin yeri: kolon alanın tam arkasında, etiket kolonun alana bakan yüzünün ortasında
void kolonEtiketYeri(float &x, float &y) {
  x = bantX() - AYAR(ALAN_DERINLIGI);
  y = 0;
}

bool sureDoldu() {
  return gorevBasladi && millis() - gorevBaslangicMs > GOREV_SURESI_MS;
}

void durumDegistir(Durum yeni) {
  durum = yeni;
  sonGorulmeMs = millis();
  switch (yeni) {
    case KUTU_ARA:   gunluk(F("> Kutu araniyor")); break;
    case KUTUYA_GIT: GUNLUK("> Kutuya gidiliyor (%c)", hedefKutu >= 1 && hedefKutu <= 3 ? 'A' + hedefKutu - 1 : '?'); break;
    case KUTU_AL:    gunluk(F("> Kutu aliniyor")); break;
    case ALANA_GIT:  gunluk(F("> Alana gidiliyor")); break;
    case BIRAK:      gunluk(F("> Kutu birakiliyor")); break;
    case BITTI:      gunluk(F("> Gorev bitti")); break;
    default: break;
  }
}

void gorevAdimi() {
  odometriGuncelle();
  if (durum != BITTI && sureDoldu()) {
    gunluk(F("10 dakika doldu"));
    durumDegistir(BITTI);
  }
  switch (durum) {
    case KUTU_ARA:   kutuAra();   break;
    case KUTUYA_GIT: kutuyaGit(); break;
    case KUTU_AL:    kutuAl();    break;
    case ALANA_GIT:  alanaGit();  break;
    case BIRAK:      birak();     break;
    case BITTI:      bitti();     break;
    default:         durumDegistir(tasinanKutu ? ALANA_GIT : KUTU_ARA); break;
  }
}

// ------------------------- KUTU_ARA ----------------------------------
// Keşif noktaları (mm, başlangıç çerçevesinde; y, sahanın olduğu yana doğru)
const int16_t KESIF[][2] = {
  {1200, 400}, {1200, 1800}, {2600, 1800}, {2600, 400}, {2600, 3200},
  {1200, 3200}, {3800, 3200}, {3800, 1800}, {3800, 400}
};
const uint8_t KESIF_SAYISI = sizeof(KESIF) / sizeof(KESIF[0]);

void kutuAra() {
  catalIndir();                        // boşken çatal aşağıda, kutuya hazır
  Nesne n;
  uint8_t no;
  if (kutuGor(n, no, 3)) {
    hedefKutu = no;
    durumDegistir(KUTUYA_GIT);
    return;
  }
  if (tarama(360, taramaYonu)) {
    durumDegistir(KUTUYA_GIT);
    return;
  }
  taramaYonu = -taramaYonu;            // hep aynı yöne dönülmesin
  kesfeGit();
}

// Yavaşça ve durmadan dön, kameraya sürekli bak. Kutu görünce hemen dur.
bool tarama(int derece, int8_t yon) {
  odometriGuncelle();
  float bas = odoDonus, hedef = derece * DEG_TO_RAD;
  int hiz = AYAR(TARAMA_HIZI);
  float beklenenSn = hedef * (AYAR(TEKER_ARASI) / 20.0) / (TAM_HIZ_MM_S * hiz / 100.0);
  unsigned long sinir = 4000UL + (unsigned long)(beklenenSn * 3000.0), t0 = millis();
  while (fabs(odoDonus - bas) < hedef && millis() - t0 < sinir) {
    motorlar(-yon * hiz, yon * hiz);
    if (millis() - sonKameraMs >= 50 && kameraGuncelle()) {
      Nesne n;
      uint8_t no;
      if (enIyiKutu(n, no)) {
        fren();
        hedefKutu = no;
        sonHataPx = n.x - AYAR(CATAL_ORTASI_X);
        sonGorulmeMs = millis();
        return true;
      }
    }
    if (sureDoldu()) break;
    bekle(5);
  }
  fren();
  return false;
}

// Sıradaki keşif noktasına git (yolda kutu görünürse durur)
void kesfeGit() {
  float s = sahaYani();
  for (uint8_t k = 0; k < KESIF_SAYISI; k++) {
    uint8_t i = kesifSira;
    kesifSira = (kesifSira + 1) % KESIF_SAYISI;
    float x = KESIF[i][0], y = s * KESIF[i][1];
    if (sqrt(sq(x - odoX) + sq(y - odoY)) < 600) continue;   // zaten buradayız
    GUNLUK("Kesif noktasi %d'e gidiliyor", i + 1);
    noktayaGit(x, y, true);
    return;
  }
}

// ------------------------- KUTUYA_GIT --------------------------------
void kutuyaGit() {
  Nesne n;
  if (!hedefiGor(n)) {
    // Uzaktaki etiket okuma sınırında: bir an görünmeyebilir. Son görülen yöne biraz daha git, yaklaşınca görünür.
    if (sonKutuMesafe > 800 && millis() - sonGorulmeMs < 1500) {
      motorlar(AYAR(YAKLASMA_HIZI), AYAR(YAKLASMA_HIZI));
      bekle(20);
      return;
    }
    dur();
    if (millis() - sonGorulmeMs > 1000) {
      taramaYonu = sonHataPx > 0 ? -1 : 1;   // kutu en son sağdaysa sağa dönerek ara
      gunluk(F("Kutu kayboldu, yeniden aranacak"));
      durumDegistir(KUTU_ARA);
    }
    return;
  }
  sonGorulmeMs = millis();
  int hata = n.x - AYAR(CATAL_ORTASI_X);
  sonHataPx = hata;
  float d = mesafeMm(n, ETIKET_KUTU_MM);
  sonKutuMesafe = d;

  if (cizgiVarMi()) {                  // kutular banda değmiyor: görülen bant saha sınırı
    cizgidenKac();
    durumDegistir(KUTU_ARA);
    return;
  }
  if (d > AYAR(SON_YAKLASMA) + 150 && onumdeEngel(d > 800)) {
    engeldenKac();
    durumDegistir(KUTU_ARA);
    return;
  }
  if (d <= AYAR(SON_YAKLASMA)) {
    fren();
    almaDenemesi = 0;
    durumDegistir(KUTU_AL);
    return;
  }
  int taban = d > 900 ? AYAR(SURUS_HIZI) : AYAR(YAKLASMA_HIZI);
  if (abs(hata) > 60) taban = 0;       // kutu çok yandaysa önce yerinde dön
  int fark = constrain((int)(hata * 0.25), -35, 35);
  motorlar(taban + fark, taban - fark);
  bekle(20);
}

// ------------------------- KUTU_AL -----------------------------------
void kutuAl() {
  dur();
  if (!kutununKarsisinaGec() || !ortala()) {
    gunluk(F("Kutu gorunmuyor, yeniden aranacak"));
    durumDegistir(KUTU_ARA);
    return;
  }
  bool aldik = kutuyuKaldir();
  if (aldik) {
    tasinanKutu = hedefKutu;
    ledAyarla();
    gunluk(F("Kutu alindi"));
    durumDegistir(ALANA_GIT);
    return;
  }
  catalIndir();
  git(-200, AYAR(YAKLASMA_HIZI), false, false, false);
  if (++almaDenemesi < 3) {
    GUNLUK("Kutu alinamadi, tekrar (%d)", almaDenemesi + 1);
    durumDegistir(KUTUYA_GIT);
  } else {
    gunluk(F("Kutu 3 kez alinamadi, 1 dk aranmayacak"));
    atlananKutu = hedefKutu;
    atlamaMs = millis();
    durumDegistir(KUTU_ARA);
  }
}

// Çatalı indir, kutunun altına sok, kaldır. Kutu çatalda mı?
bool kutuyuKaldir() {
  catalIndir();
  bool oturdu = catalaSok();
  Nesne n;
  float icerdeD = hedefiGor(n) ? mesafeMm(n, ETIKET_KUTU_MM) : -1;
  catalKaldir();
  if (AYAR(CATAL_ANAHTARI)) return oturdu && anahtarBasili();
  // Anahtar yoksa: biraz geri çekil. Kutu yerde kaldıysa uzaklaşmış görünür.
  git(-100, AYAR(YAKLASMA_HIZI), false, false, false);
  bekle(150);
  if (!hedefiGor(n)) return true;                  // kutu görünmüyor: çatalda, kameranın altında
  float sonra = mesafeMm(n, ETIKET_KUTU_MM);
  if (icerdeD < 0) return sonra < AYAR(KUTU_ONDE) - AYAR(KAMERA_ONDE);   // yerde kaldıysa geri çekilince uzakta görünür
  return sonra < icerdeD + 60;
}

// Düz ileri git: anahtar varsa basılana kadar, yoksa SON_ITIS kadar
bool catalaSok() {
  odometriGuncelle();
  float bas = odoYol, hedefTeta = odoTeta;
  float sinir = AYAR(SON_ITIS) + (AYAR(CATAL_ANAHTARI) ? 80 : 0);
  unsigned long t0 = millis();
  while (odoYol - bas < sinir && millis() - t0 < 6000) {
    if (AYAR(CATAL_ANAHTARI) && anahtarBasili()) {
      fren();
      return true;
    }
    int duz = constrain((int)(aciNormalize(hedefTeta - odoTeta) * KP_DUZ), -20, 20);
    motorlar(HIZ_INCE + 5 - duz, HIZ_INCE + 5 + duz);
    bekle(5);
  }
  fren();
  return AYAR(CATAL_ANAHTARI) ? anahtarBasili() : true;
}

// Kutu bize çapraz duruyorsa yüzlerinden birinin karşısına geç. false: kutu görünmüyor.
bool kutununKarsisinaGec() {
  int8_t yon = 0;                      // +1 sola, -1 sağa, 0 bilinmiyor
  float oncekiAci = 10;
  for (uint8_t deneme = 0; deneme < 4; deneme++) {
    Nesne n;
    float aci;
    int8_t olculenYon;
    if (!kutuAcisiOlc(n, aci, olculenYon)) return false;
    int derece = (int)(aci * RAD_TO_DEG);
    GUNLUK("Kutu %d derece capraz", derece);
    if (derece <= AYAR(CAPRAZ_SINIRI)) return true;
    if (olculenYon != 0) yon = olculenYon;       // iki yüz görünüyor: yön belli
    else if (yon == 0) yon = 1;                  // bilinmiyor: önce sola dene
    else if (aci > oncekiAci * 0.8) yon = -yon;  // yeterince düzelmedi: öbür tarafa
    oncekiAci = aci;
    float d = mesafeMm(n, ETIKET_KUTU_MM) + AYAR(KAMERA_ONDE) + 50;   // teker ekseninden kutunun ortasına
    yanaGec(yon, d, aci * 0.6);                  // ölçüm açıyı büyük gösteriyor: fazla kayıp kutuyu geçmesin
  }
  return true;
}

// Kutunun çevresinde 'aci' kadar yana kay: yana dön, git, eski yöne dön, kutuya dön
void yanaGec(int8_t yon, float d, float aci) {
  odometriGuncelle();
  float t0 = odoTeta;
  yoneDon(t0 + yon * HALF_PI, AYAR(DONUS_HIZI));
  git((int)(d * sin(aci)), AYAR(YAKLASMA_HIZI), true, false, false);   // kısa yol: ultrasonik kutuyu engel sanmasın
  yoneDon(t0, AYAR(DONUS_HIZI));
  int ileri = (int)(d * (1 - cos(aci)));
  if (ileri > 20) git(ileri, AYAR(YAKLASMA_HIZI), true, false, false);
  yoneDon(t0 - yon * aci, AYAR(DONUS_HIZI));
  bekle(150);
}

// Kutuyu çatalın tam önüne getir (yerinde küçük dönüşlerle)
bool ortala() {
  unsigned long t0 = millis();
  while (millis() - t0 < 3000) {
    Nesne n;
    if (!hedefiGor(n)) {
      bekle(40);
      if (millis() - sonGorulmeMs > 900) return false;
      continue;
    }
    sonGorulmeMs = millis();
    int hata = n.x - AYAR(CATAL_ORTASI_X);
    if (abs(hata) <= 6) return true;
    int h = hata > 0 ? HIZ_INCE : -HIZ_INCE;
    motorlar(h, -h);
    bekle(abs(hata) > 25 ? 60 : 30);
    fren();
  }
  return true;
}

// ------------------------- ALANA_GIT ---------------------------------
float birakmaYani() {
  return sahaYani() * AYAR(BIRAKMA_KAYMASI);    // alanın altındaki banttan uzağa
}

void alanaGit() {
  float yb = birakmaYani();
  // 1) Alanın giriş kenarının önündeki noktaya git (yolda kolon etiketi görünürse konum düzelir)
  if (!noktayaGit(bantX() + 700, yb, false)) {
    gunluk(F("Alanin onune varilamadi, kolon araniyor"));
    kolonaBak();
    return;
  }
  // 2) Alana dön. Kolon etiketi görünüyorsa konum düzelir: yana kaymışsak bir kez daha alanın önüne geç
  for (uint8_t i = 0; i < 2; i++) {
    yoneDon(PI, AYAR(DONUS_HIZI));
    if (!kolonaBakipDuzelt()) break;
    if (fabs(odoY - yb) < 60 && fabs(odoX - (bantX() + 700)) < 150) break;
    GUNLUK("Alanin onunde %d mm kaymis, duzeltiliyor", (int)(odoY - yb));
    noktayaGit(bantX() + 700, yb, false);
  }
  // 3) Banda kadar dümdüz git
  float beklenen = 700 - AYAR(CIZGI_ONDE);
  if (!bandaGit(beklenen + 300)) {
    gunluk(F("Alanin bandi bulunamadi, kolon araniyor"));
    git(-200, AYAR(YAKLASMA_HIZI), false, false, false);
    kolonaBak();
    return;
  }
  // 4) Banda dik hizalan: yön ve uzaklık burada kesinleşir
  if (cizgiyeHizalan()) odoTeta = PI;
  odoX = bantX() + AYAR(CIZGI_ONDE);
  durumDegistir(BIRAK);
}

// İleri git, ön sensörler bandı görünce dur
bool bandaGit(float enFazla) {
  odometriGuncelle();
  float bas = odoYol, hedefTeta = odoTeta;
  unsigned long t0 = millis();
  while (odoYol - bas < enFazla && millis() - t0 < 10000) {
    if (cizgiVarMi()) {
      fren();
      return true;
    }
    int duz = constrain((int)(aciNormalize(hedefTeta - odoTeta) * KP_DUZ), -25, 25);
    motorlar(AYAR(YAKLASMA_HIZI) - duz, AYAR(YAKLASMA_HIZI) + duz);
    bekle(5);
  }
  fren();
  return false;
}

// İki ön sensör bandın aynı kenarına gelene kadar her teker ayrı hareket eder
bool cizgiyeHizalan() {
  if (!kenaraGel(true, 4000)) return false;
  for (uint8_t i = 0; i < 2; i++) {
    if (!kenaraGel(false, 2500)) return false;
    if (!kenaraGel(true, 2500)) return false;
  }
  return true;
}

// ileri = true: iki sensör de banda girene kadar ileri; false: ikisi de çıkana kadar geri
bool kenaraGel(bool ileri, unsigned long sure) {
  unsigned long t0 = millis();
  int h = ileri ? HIZ_INCE : -HIZ_INCE;
  while (millis() - t0 < sure) {
    bool solTamam = solCizgide() == ileri;
    bool sagTamam = sagCizgide() == ileri;
    if (solTamam && sagTamam) {
      fren();
      return true;
    }
    motorlar(solTamam ? 0 : h, sagTamam ? 0 : h);
    bekle(2);
  }
  fren();
  return false;
}

// Dururken kolon etiketine bak: görünüyorsa konum her karede ona doğru düzelir (kolonlaDuzelt)
bool kolonaBakipDuzelt() {
  bool goruldu = false;
  for (uint8_t i = 0; i < 12; i++) {
    if (kameraGuncelle() && kolonGorunuyor()) goruldu = true;
    bekle(50);
  }
  return goruldu;
}

// Kolon etiketlerini görmek için yavaşça dön (görülürse konum düzelir)
void kolonaBak() {
  odometriGuncelle();
  float bas = odoDonus;
  unsigned long t0 = millis();
  int hiz = AYAR(TARAMA_HIZI);
  while (fabs(odoDonus - bas) < TWO_PI && millis() - t0 < 20000) {
    motorlar(-hiz, hiz);
    if (millis() - sonKameraMs >= 50 && kameraGuncelle() && kolonGorunuyor()) {
      fren();
      bekle(200);
      kameraGuncelle();                // kolonlaDuzelt kameraGuncelle içinde çalışır
      gunluk(F("Kolon goruldu, konum duzeltildi"));
      return;
    }
    bekle(5);
  }
  fren();
}

// ------------------------- BIRAK -------------------------------------
// Kutular bant boyunca derinden sığa tek sıra: ilk kutu en içe
float birakmaDerinligi(uint8_t k) {
  float derin = AYAR(ALAN_DERINLIGI);
  float aralik = constrain((derin - 140) / 2.0, 110.0, 150.0);   // 150: kutular arası 5 cm
  float d = derin - 80 - k * aralik;
  return d < 60 ? 60 : d;
}

void birak() {
  uint8_t k = birakilan < KUTU_SAYISI ? birakilan : KUTU_SAYISI - 1;
  // Ön sensörler banttayken kutunun ortası bandın KUTU_ONDE - CIZGI_ONDE kadar içinde
  float ileri = birakmaDerinligi(k) - (AYAR(KUTU_ONDE) - AYAR(CIZGI_ONDE));
  if (ileri > 0) git((int)ileri, HIZ_INCE + 10, false, false, false);
  catalIndir();
  if (tasinanKutu >= 1 && tasinanKutu <= 3) birakilanMaske |= 1 << (tasinanKutu - 1);
  tasinanKutu = 0;
  ledAyarla();
  birakilan++;
  GUNLUK("Kutu birakildi, alanda %d kutu", birakilan);
  arkaCizgiYoksay = true;              // geri çıkarken arka sensör bandı görecek
  git(-(int)(bantX() + 650 - odoX), AYAR(YAKLASMA_HIZI), false, false, false);   // dönmeden önce duvardan ve kolondan uzaklaş
  arkaCizgiYoksay = false;
  if (birakilan >= KUTU_SAYISI) {
    durumDegistir(BITTI);
    return;
  }
  yoneDon(0, AYAR(DONUS_HIZI));        // sahaya dön
  durumDegistir(KUTU_ARA);
}

void bitti() {
  dur();
  gorevBasladi = false;
  duraklatildi = false;
}

// ------------------------- Yardımcı davranışlar ----------------------

// Bir noktaya git. kutuArar: yolda kutu görünürse dur (true döner, hedefKutu seçilir).
bool noktayaGit(float hx, float hy, bool kutuArar) {
  unsigned long t0 = millis();
  uint8_t cizgi = 0;
  for (uint8_t i = 0; i < 12 && millis() - t0 < 30000UL; i++) {
    odometriGuncelle();
    float dx = hx - odoX, dy = hy - odoY, d = sqrt(dx * dx + dy * dy);
    if (d < 100) return true;
    yoneDon(atan2(dy, dx), AYAR(DONUS_HIZI));
    Sonuc r = git((int)(d < 500 ? d : 500), AYAR(SURUS_HIZI), true, true, kutuArar);
    if (r == KUTU) {
      durumDegistir(KUTUYA_GIT);
      return true;
    }
    if (r == CIZGI) {
      cizgidenKac();
      if (++cizgi >= 2) return false;
    } else if (r == ENGEL) {
      engeldenKac();
    }
    if (sureDoldu()) return false;
  }
  return false;
}

// Bant (saha sınırı) görüldü: geri çekil, banttan uzağa dön
void cizgidenKac() {
  bool sol = sonCizgiSol, sag = sonCizgiSag;
  GUNLUK("Bant goruldu (sol %d sag %d), donuluyor", sol, sag);
  git(-150, AYAR(SURUS_HIZI), false, false, false);
  float aci = 180;
  if (sol && !sag) aci = -135;         // bant solda: sağa dön
  else if (sag && !sol) aci = 135;     // bant sağda: sola dön
  don(aci, AYAR(DONUS_HIZI));
}

// Önümüzde engel: geri çekil, yana kay, eski yöne dön
void engeldenKac() {
  bool solaDon;
  Nesne f;
  if (nesneBul(AYAR(ID_ENGEL), f)) solaDon = f.x > KAMERA_ORTA_X;   // engel sağda: sola dön
  else solaDon = usSolCm > usSagCm;
  GUNLUK("Engel (us %d/%d cm), %s kaciliyor", usSolCm, usSagCm, solaDon ? "sola" : "saga");
  git(-150, AYAR(SURUS_HIZI), false, false, false);
  odometriGuncelle();
  float t0 = odoTeta;
  don(solaDon ? 60 : -60, AYAR(DONUS_HIZI));
  if (git(400, AYAR(SURUS_HIZI), true, true, false) == CIZGI) cizgidenKac();
  yoneDon(t0, AYAR(DONUS_HIZI));
}
