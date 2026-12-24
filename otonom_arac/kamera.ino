// =====================================================================
//  KAMERA: HuskyLens okuma ve hedef seçimi (mod ve ID'ler ayarlar.h içinde)
//  Varsayılan: ID1 kutu, ID2 engel, ID3 alan kartı, ID4 farklı renkli kutu, ID5 engel ucu
//  Görüntü 320x240 piksel; x,y blok merkezi, w,h blok boyutu
// =====================================================================

// Kameradan yeni bir kare iste. Kutuları, en büyük işareti ve en büyük engel şeridini sakla.
bool kameraGuncelle() {
  kutuAdedi = 0;
  isaret.var = false;
  engelBlok.var = false;
  ucBlok.var = false;
  if (!huskylens.request()) return false;
  sonKameraMs = millis();

  odometriGuncelle();
  while (huskylens.available()) {
    HUSKYLENSResult r = huskylens.read();
    if (r.command != COMMAND_RETURN_BLOCK || r.ID <= 0) continue;   // ID 0: öğretilmemiş
    Blok b;
    b.var = true;
    b.id = r.ID;
    b.x = r.xCenter;
    b.y = r.yCenter;
    b.w = r.width;
    b.h = r.height;
    if (r.ID == KUTU_ID_A || r.ID == KUTU_ID_B) {
      if (kutuAdedi < MAKS_KUTU) kutular[kutuAdedi++] = b;
    } else if (r.ID == ISARET_ID && (!isaret.var || b.w > isaret.w)) {
      isaret = b;
    } else if (r.ID == ENGEL_ID && (!engelBlok.var || b.w > engelBlok.w)) {
      engelBlok = b;
    } else if (r.ID == UC_ID) {
      ucBlok = b;
      ucGoruldu(b);
    }
  }

  if (isaret.var) alanKonumunuGuncelle();
  if (engelBlok.var) engelKenarDuzelt();
  if (gorevBasladi) gorulenKutulariEkle();
  return true;
}

// Engel şeridi robotun önündeki yolda ve yakın mı?
// Kamera aşağı baktığı için yakın nesneler görüntünün alt kısmında görünür.
bool kameraEngelYakin() {
  if (!engelBlok.var || millis() - sonKameraMs > KAMERA_ENGEL_GECERLILIK_MS) return false;
  int alt = engelBlok.y + engelBlok.h / 2;
  int sol = engelBlok.x - engelBlok.w / 2;
  int sag = engelBlok.x + engelBlok.w / 2;
  bool yolda = sag > KAMERA_ORTA_X - ENGEL_YOL_YARIM_PX && sol < KAMERA_ORTA_X + ENGEL_YOL_YARIM_PX;
  return yolda && alt >= ENGEL_YAKIN_ALT_Y;
}

// Görülen bloğun saha üzerindeki yaklaşık konumu (odometri çerçevesinde)
void blokKonumu(const Blok &b, float k, float &x, float &y) {
  float mesafe = k / max((int)b.w, 1);
  float aci = -(b.x - KAMERA_ORTA_X) * KAMERA_DERECE_PIKSEL * DEG_TO_RAD;  // sağdaki nesne -> eksi açı
  x = odoX + KAMERA_ONDE_MM * cos(odoTeta) + mesafe * cos(odoTeta + aci);
  y = odoY + KAMERA_ONDE_MM * sin(odoTeta) + mesafe * sin(odoTeta + aci);
}

// Görevde görülen her kutuyu hatırla: sonraki kutuyu aramaya gerek kalmasın
void gorulenKutulariEkle() {
  for (uint8_t i = 0; i < kutuAdedi; i++) {
    const Blok &b = kutular[i];
    if (b.w < 16 || b.w > 100 || !kutuGecerli(b)) continue;
    if (b.x - b.w / 2 < 4 || b.x + b.w / 2 > 2 * KAMERA_ORTA_X - 4) continue;   // kenarda kesilmiş
    float x, y;
    blokKonumu(b, KUTU_MESAFE_K, x, y);
    haritayaKutuEkle(x, y);
  }
}

// Kart her görüldüğünde yerini hatırla
void alanKonumunuGuncelle() {
  blokKonumu(isaret, ISARET_MESAFE_K, alanX, alanY);
  alanBiliniyor = true;
  // Alan haritadaysa kartın yeri kesin: odometriyi ona göre azar azar düzelt
  if (alanHizali && isaret.h >= 12) {
    float x, y;
    Blok b = isaret;
    b.w = isaret.h;
    blokKonumu(b, ISARET_YUKSEK_K, x, y);
    odometriDuzelt(x, y, alanOnX + ALAN_DERINLIK_MM * cos(alanTeta), alanOnY + ALAN_DERINLIK_MM * sin(alanTeta));
  }
}

// Alana daha önce bırakılmış kutu mu? (onları tekrar almaya çalışmayalım)
bool yerlesmisKutuMu(const Blok &b) {
  if (birakilanKutu == 0) return false;
  float kx, ky;
  blokKonumu(b, KUTU_MESAFE_K, kx, ky);

  // 1) Aynı karede kart görünüyorsa: kartın altında, kutu sırası genişliği içinde
  //    ve kartla yaklaşık aynı mesafede olan kırmızılar alandaki kutulardır.
  if (isaret.var) {
    float pikselPerMm = isaret.w / ISARET_GENISLIK_MM;
    float siraYariGenislikPx = (BIRAKMA_ARALIK_MM + 100) * pikselPerMm;
    float mesafeFarki = fabs(ISARET_MESAFE_K / max((int)isaret.w, 1) - KUTU_MESAFE_K / max((int)b.w, 1));
    if (abs(b.x - isaret.x) < siraYariGenislikPx && b.y > isaret.y &&
        mesafeFarki < ALAN_DERINLIK_MM + ALAN_PAY_MM) return true;
  }

  // 2) Haritada bırakma alanının içine düşüyorsa
  return alandaMi(kx, ky);
}

bool kutuGecerli(const Blok &b) {
  if (b.w < KUTU_MIN_GENISLIK || b.h < KUTU_MIN_GENISLIK) return false;
  float oran = (float)b.h / b.w;
  if (oran < 0.4 || oran > 2.5) return false;   // çok ince/uzun kırmızılar kutu değil
  return !yerlesmisKutuMu(b);
}

// Geçerli kutulardan en yakını (en geniş görüneni) seç
bool enIyiKutuBul(Blok &sonuc) {
  int enIyi = -1;
  for (uint8_t i = 0; i < kutuAdedi; i++) {
    if (!kutuGecerli(kutular[i])) continue;
    if (enIyi < 0 || kutular[i].w > kutular[enIyi].w) enIyi = i;
  }
  if (enIyi < 0) return false;
  // Peşinde olduğumuz bir kutu varsa en büyüğü değil onu izle
  if (hedefSecili) {
    float enYakin = 450;
    int8_t bu = -1;
    for (uint8_t i = 0; i < kutuAdedi; i++) {
      if (!kutuGecerli(kutular[i])) continue;
      float x, y;
      blokKonumu(kutular[i], KUTU_MESAFE_K, x, y);
      float d = sqrt(sq(x - hedefX) + sq(y - hedefY));
      if (d < enYakin) {
        enYakin = d;
        bu = i;
      }
    }
    if (bu >= 0) {
      sonuc = kutular[bu];
      return true;
    }
    if (kutular[enIyi].w < KUTU_US_KAPAT_GENISLIK) return false;   // hedefimiz görünmüyor, uzaktaki başkasına kayma
    hedefSecili = false;
  }
  sonuc = kutular[enIyi];
  return true;
}
