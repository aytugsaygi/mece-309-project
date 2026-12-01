// =====================================================================
//  HARİTA: bırakma alanı, kutular ve engelin yeri (odometri çerçevesinde)
//  Görev sırasında kendiliğinden ya da manuel modda telefondan doldurulur.
//  Robot elle taşınırsa harita geçersiz olur.
// =====================================================================

// Kartın yerini (kx, ky) ve görünüş oranını ölçer. oran = cos(çapraz bakma açısı):
// tam karşıdan 1, yandan bakınca kart daraldığı için küçülür. Kart görünmüyorsa false.
bool kartOlc(float &kx, float &ky, float &oran) {
  bekle(TARAMA_BEKLEME_MS);
  float tx = 0, ty = 0, to = 0;
  int adet = 0;
  for (int i = 0; i < 10; i++) {
    if (kameraGuncelle() && isaret.var && isaret.h > 0) {
      float d = ISARET_YUKSEK_K / isaret.h;
      float aci = odoTeta - (isaret.x - KAMERA_ORTA_X) * KAMERA_DERECE_PIKSEL * DEG_TO_RAD;
      tx += odoX + KAMERA_ONDE_MM * cos(odoTeta) + d * cos(aci);
      ty += odoY + KAMERA_ONDE_MM * sin(odoTeta) + d * sin(aci);
      to += isaret.w / (float)isaret.h * ISARET_YUKSEK_K / ISARET_MESAFE_K;
      adet++;
    }
    bekle(30);
  }
  if (adet < 4) return false;
  kx = tx / adet;
  ky = ty / adet;
  oran = min((float)1.0, to / adet);
  return true;
}

// Karta çapraz bakıyorsak karşısına geç. Orandan açının büyüklüğü bulunur ama yönü bulunamaz:
// bir tarafı dener, oran kötüleşirse öbür tarafa geçer.
void kartinKarsisinaGec() {
  float yon = 1;
  float oncekiAci = 10;
  for (int i = 0; i < 4; i++) {
    float kx, ky, oran;
    if (!kartOlc(kx, ky, oran)) return;
    float aci = acos(oran);
    if (aci < 15 * DEG_TO_RAD) return;
    if (aci > oncekiAci) yon = -yon;
    oncekiAci = aci;
    float t = atan2(ky - odoY, kx - odoX) + yon * aci;
    if (!noktayaGit(kx - KART_KARSI_MM * 0.9 * cos(t), ky - KART_KARSI_MM * 0.9 * sin(t))) {
      yon = -yon;                    // oraya gidilemiyor (saha dışı olabilir)
      oncekiAci = 10;
    }
    // Alanın içine girmişsek önce çık
    float uzak = sqrt(sq(kx - odoX) + sq(ky - odoY));
    yoneDon(atan2(ky - odoY, kx - odoX), HIZ_DONUS);
    if (uzak < KART_KARSI_MM * 0.75) git(-(int)(KART_KARSI_MM * 0.85 - uzak), HIZ_YAVAS, false, false);
    yoneDon(atan2(ky - odoY, kx - odoX), HIZ_DONUS);
    if (!isaret.var && !cevreyeBak(false, 45)) return;
  }
}

// Robot alanın bir çizgisine dik hizalıyken çağrılır. Kartın yerine bakarak hangi
// kenarda olduğunu anlar ve alanı haritaya işler. Kart alanın arka kenarının ortasında:
//   ön kenardaysak  kart ~50 cm ileride
//   yan kenardaysak kart ~25 cm ileride, yana kaymış
bool alaniBul() {
  odometriGuncelle();
  float t0 = odoTeta, x0 = odoX, y0 = odoY;
  if (!cevreyeBak(false, 75)) {
    yoneDon(t0, HIZ_DONUS);
    return false;
  }
  float kx, ky, oran;
  if (!kartOlc(kx, ky, oran)) {
    yoneDon(t0, HIZ_DONUS);
    return false;
  }
  float bakis = atan2(ky - odoY, kx - odoX);
  float ileri = (kx - x0) * cos(t0) + (ky - y0) * sin(t0) - CIZGI_ONDE_MM;
  float yan = -(kx - x0) * sin(t0) + (ky - y0) * cos(t0);

  // Mantık kontrolü: bu ölçüler bir alan kenarına uymuyorsa saha sınırına hizalanmışızdır
  bool onKenar = ileri > ALAN_DERINLIK_MM * 0.75;
  if (ileri < 50 || ileri > ALAN_DERINLIK_MM * 1.3 || fabs(yan) > ALAN_DERINLIK_MM + 150 ||
      (onKenar && fabs(yan) > ALAN_YARI_GENISLIK_MM + 100) || (!onKenar && fabs(yan) < 40) ||
      fabs(oran - cos(bakis - (onKenar ? t0 : t0 + (yan > 0 ? HALF_PI : -HALF_PI)))) > 0.25) {
    Serial.println(F("Bu cizgi alan kenari degil"));
    yoneDon(t0, HIZ_DONUS);
    return false;
  }

  if (onKenar) {          // ön kenar: derinliği çizgi, yeri kart belirler
    alanTeta = t0;
    alanOnX = x0 + CIZGI_ONDE_MM * cos(t0) - yan * sin(t0);
    alanOnY = y0 + CIZGI_ONDE_MM * sin(t0) + yan * cos(t0);
  } else {                                        // yan kenar: alan, kartın olduğu tarafa uzanıyor
    float s = yan > 0 ? 1 : -1;
    alanTeta = aciNormalize(t0 + s * HALF_PI);
    float ortaX = x0 + (CIZGI_ONDE_MM + ALAN_YARI_GENISLIK_MM) * cos(t0) - yan * sin(t0);
    float ortaY = y0 + (CIZGI_ONDE_MM + ALAN_YARI_GENISLIK_MM) * sin(t0) + yan * cos(t0);
    alanOnX = ortaX - ALAN_DERINLIK_MM * cos(alanTeta);
    alanOnY = ortaY - ALAN_DERINLIK_MM * sin(alanTeta);
  }
  alanHizali = true;
  yoneDon(t0, HIZ_DONUS);
  return true;
}

// Nokta bırakma alanının içinde mi (pay dahil)?
bool alandaMi(float x, float y) {
  if (!alanHizali) return false;
  float dx = x - alanOnX, dy = y - alanOnY;
  float derinlik = dx * cos(alanTeta) + dy * sin(alanTeta);
  float yanal = -dx * sin(alanTeta) + dy * cos(alanTeta);
  return derinlik > -ALAN_PAY_MM && derinlik < ALAN_DERINLIK_MM + ALAN_PAY_MM &&
         fabs(yanal) < ALAN_YARI_GENISLIK_MM + ALAN_PAY_MM;
}

// Aynı kutu iki kez kaydedilmesin diye 200 mm'den yakın kayıt güncellenir
bool haritayaKutuEkle(float x, float y) {
  if (alandaMi(x, y)) return false;
  for (uint8_t i = 0; i < haritaKutuAdedi; i++) {
    float dx = haritaKutu[i].x - x, dy = haritaKutu[i].y - y;
    if (sqrt(dx * dx + dy * dy) < 200) {
      haritaKutu[i].x = x;
      haritaKutu[i].y = y;
      return true;
    }
  }
  if (haritaKutuAdedi >= KUTU_SAYISI) return false;
  haritaKutu[haritaKutuAdedi].x = x;
  haritaKutu[haritaKutuAdedi].y = y;
  haritaKutu[haritaKutuAdedi].bakildi = false;
  haritaKutuAdedi++;
  return true;
}

void engelUcuKaydet(uint8_t uc) {
  odometriGuncelle();
  engelX[uc] = odoX + ENGEL_KAYIT_ONDE_MM * cos(odoTeta);
  engelY[uc] = odoY + ENGEL_KAYIT_ONDE_MM * sin(odoTeta);
  engelUcVar[uc] = true;
}

void haritaSil() {
  haritaKutuAdedi = 0;
  alanHizali = false;
  alanBiliniyor = false;
  engelUcVar[0] = engelUcVar[1] = false;
}

float capraz(float ax, float ay, float bx, float by, float cx, float cy) {
  return (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);
}

// a-b doğru parçası, iki ucundan 'pay' kadar uzatılmış engeli kesiyor mu?
bool yolEngelliMi(float ax, float ay, float bx, float by, float pay) {
  if (!engelUcVar[0] || !engelUcVar[1]) return false;
  float ex = engelX[1] - engelX[0], ey = engelY[1] - engelY[0];
  float boy = sqrt(ex * ex + ey * ey);
  if (boy < 1) return false;
  ex /= boy; ey /= boy;
  float px = engelX[0] - ex * pay, py = engelY[0] - ey * pay;
  float qx = engelX[1] + ex * pay, qy = engelY[1] + ey * pay;
  return capraz(ax, ay, bx, by, px, py) * capraz(ax, ay, bx, by, qx, qy) < 0 &&
         capraz(px, py, qx, qy, ax, ay) * capraz(px, py, qx, qy, bx, by) < 0;
}

// Haritadaki bir noktaya git. Bilinen engelin kısa yoldan olan ucundan dolaşır,
// bilinmeyen engele ve sınıra gelirse kaçıp yeniden dener.
bool noktayaGit(float hx, float hy) {
  unsigned long bas = millis();
  uint8_t cizgiSayisi = 0;
  for (int deneme = 0; deneme < 12; deneme++) {
    if (millis() - bas > 40000UL || cizgiSayisi >= 3) return false;
    odometriGuncelle();
    float x = hx, y = hy;
    bool araNokta = false;
    if (yolEngelliMi(odoX, odoY, hx, hy, 180)) {
      float ex = engelX[1] - engelX[0], ey = engelY[1] - engelY[0];
      float boy = max(1.0, sqrt(ex * ex + ey * ey));
      float enKisa = 1e9;
      for (int8_t u = 0; u < 2; u++) {
        float yon = u == 0 ? -1 : 1;
        float ux = engelX[u] + yon * ex / boy * ENGEL_PAY_MM;
        float uy = engelY[u] + yon * ey / boy * ENGEL_PAY_MM;
        float yol = sqrt(sq(ux - odoX) + sq(uy - odoY)) + sqrt(sq(hx - ux) + sq(hy - uy));
        if (yol < enKisa) {
          enKisa = yol;
          x = ux;
          y = uy;
        }
      }
      araNokta = true;
    }
    float mesafe = sqrt(sq(x - odoX) + sq(y - odoY));
    if (!araNokta && mesafe < NOKTA_TOLERANS_MM) return true;
    yoneDon(atan2(y - odoY, x - odoX), HIZ_DONUS);
    HareketSonuc s = git((int)min(mesafe, (float)450), HIZ_NORMAL, true, true);
    if (s == CIZGI) {
      cizgiSayisi++;
      cizgidenKac();
    } else if (s == ENGEL) {
      engeldenKac();
    }
    if (sureDoldu()) return false;
  }
  return false;
}
