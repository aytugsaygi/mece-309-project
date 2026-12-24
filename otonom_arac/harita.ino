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
    float yakin = sqrt(sq(kx - odoX) + sq(ky - odoY));
    if (yakin < KART_KARSI_MM * 0.75) {            // alanın içindeyiz: önce düz geri çık
      yoneDon(atan2(ky - odoY, kx - odoX), HIZ_DONUS);
      arkaCizgiYoksay = true;
      git(-(int)(KART_KARSI_MM * 0.85 - yakin), HIZ_YAVAS, false, false);
      arkaCizgiYoksay = false;
      if (aci < 15 * DEG_TO_RAD) return;
      continue;
    }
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
    if (uzak < KART_KARSI_MM * 0.75) {
      arkaCizgiYoksay = true;      // alanın ön çizgisinde durmasın
      git(-(int)(KART_KARSI_MM * 0.85 - uzak), HIZ_YAVAS, false, false);
      arkaCizgiYoksay = false;
    }
    yoneDon(atan2(ky - odoY, kx - odoX), HIZ_DONUS);
    if (!isaret.var && !cevreyeBak(false, 45)) return;
  }
}

// Robot alanın bir çizgisine dik hizalıyken çağrılır. Kartın yerine bakarak hangi
// kenarda olduğunu anlar ve alanı haritaya işler. Kart alanın arka kenarının ortasında:
//   ön kenardaysak  kart ~50 cm ileride
//   yan kenardaysak kart ~25 cm ileride, yana kaymış
// Kart yoksa ya da görünmüyorsa: robot ön çizginin ORTASINDA, alana dik duruyor kabul edilir
void alaniElleKaydet(float x, float y, float teta) {
  alanTeta = teta;
  alanOnX = x + CIZGI_ONDE_MM * cos(teta);
  alanOnY = y + CIZGI_ONDE_MM * sin(teta);
  alanHizali = true;
  Serial.println(F("Alan kartsiz kaydedildi"));
}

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
    if (sqrt(dx * dx + dy * dy) < 280) {
      haritaKutu[i].x += 0.3 * (x - haritaKutu[i].x);
      haritaKutu[i].y += 0.3 * (y - haritaKutu[i].y);
      return true;
    }
  }
  if (haritaKutuAdedi >= HARITA_KUTU) {     // dolduysa bakılmış olanların yerini kullan
    for (uint8_t i = 0; i < haritaKutuAdedi; i++) {
      if (!haritaKutu[i].bakildi) continue;
      haritaKutu[i].x = x;
      haritaKutu[i].y = y;
      haritaKutu[i].bakildi = false;
      return true;
    }
    return false;
  }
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
  engelUcSayi[uc] = 10;
}

void haritaSil() {
  haritaKutuAdedi = 0;
  alanHizali = false;
  alanBiliniyor = false;
  engelUcVar[0] = engelUcVar[1] = false;
  engelUcSayi[0] = engelUcSayi[1] = 0;
}

// ------------------------- Kalıcı kayıt (EEPROM) ----------------------
// Harita, robot kapansa da silinmez. Haritayla birlikte robotun o anki yeri ve yönü de saklanır:
// geri yüklerken robot AYNI noktada ve AYNI yöne bakıyor olmalı, yoksa her şey kayar.

uint8_t kayitSaglama(const HaritaKaydi &k) {
  const uint8_t *p = (const uint8_t *)&k;
  uint8_t x = 0x5A;
  for (uint16_t i = 0; i < offsetof(HaritaKaydi, saglama); i++) x = (x << 1 | x >> 7) ^ p[i];
  return x;
}

bool haritaKaydiOku(HaritaKaydi &k) {
  EEPROM.get(0, k);
  return k.imza == HARITA_IMZA && k.kutuAdet <= HARITA_KUTU && kayitSaglama(k) == k.saglama;
}

void haritaKaydiniAra() {
  HaritaKaydi k;
  haritaKayitli = haritaKaydiOku(k);
}

void haritaKaydet() {
  odometriGuncelle();
  HaritaKaydi k;
  memset(&k, 0, sizeof(k));
  k.imza = HARITA_IMZA;
  k.robotX = odoX;
  k.robotY = odoY;
  k.robotTeta = odoTeta;
  k.kutuAdet = haritaKutuAdedi;
  for (uint8_t i = 0; i < haritaKutuAdedi; i++) {
    k.kutuX[i] = haritaKutu[i].x;
    k.kutuY[i] = haritaKutu[i].y;
  }
  k.bayrak = (alanHizali ? 1 : 0) | (alanBiliniyor ? 2 : 0) | (engelUcVar[0] ? 4 : 0) | (engelUcVar[1] ? 8 : 0);
  k.aX = alanX;
  k.aY = alanY;
  k.aOnX = alanOnX;
  k.aOnY = alanOnY;
  k.aTeta = alanTeta;
  for (uint8_t i = 0; i < 2; i++) {
    k.eX[i] = engelX[i];
    k.eY[i] = engelY[i];
  }
  k.saglama = kayitSaglama(k);
  EEPROM.put(0, k);
  haritaKaydiniAra();
  Serial.println(haritaKayitli ? F("Harita kaydedildi") : F("Harita KAYDEDILEMEDI"));
}

bool haritaYukle() {
  HaritaKaydi k;
  if (!haritaKaydiOku(k)) return false;
  haritaSil();
  odometriGuncelle();
  odoX = k.robotX;
  odoY = k.robotY;
  odoTeta = k.robotTeta;
  haritaKutuAdedi = k.kutuAdet;
  for (uint8_t i = 0; i < k.kutuAdet; i++) {
    haritaKutu[i].x = k.kutuX[i];
    haritaKutu[i].y = k.kutuY[i];
    haritaKutu[i].bakildi = false;
  }
  alanHizali = k.bayrak & 1;
  alanBiliniyor = k.bayrak & 2;
  alanX = k.aX;
  alanY = k.aY;
  alanOnX = k.aOnX;
  alanOnY = k.aOnY;
  alanTeta = k.aTeta;
  for (uint8_t i = 0; i < 2; i++) {
    engelUcVar[i] = k.bayrak & (4 << i);
    engelUcSayi[i] = engelUcVar[i] ? 10 : 0;
    engelX[i] = k.eX[i];
    engelY[i] = k.eY[i];
  }
  for (uint8_t i = 0; i < CISIM_HAFIZA; i++) cisimMs[i] = 0;    // eski konuma göre tutulmuşlardı
  kesifAdedi = 0;
  Serial.println(F("Harita yuklendi"));
  return true;
}

float capraz(float ax, float ay, float bx, float by, float cx, float cy) {
  return (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);
}

bool engelBiliniyor() {
  return engelUcVar[0] && engelUcVar[1] && engelUcSayi[0] >= 3 && engelUcSayi[1] >= 3;
}

float engelPayi() {
  return (kutuTasiniyor ? ENGEL_PAY_DOLU_MM : ENGEL_PAY_MM) * payCarpan;
}

// Noktanın a-b doğru parçasına uzaklığı
float parcayaUzaklik(float x, float y, float ax, float ay, float bx, float by) {
  float dx = bx - ax, dy = by - ay;
  float boy = max((float)1.0, dx * dx + dy * dy);
  float t = constrain(((x - ax) * dx + (y - ay) * dy) / boy, (float)0.0, (float)1.0);
  return sqrt(sq(x - ax - t * dx) + sq(y - ay - t * dy));
}

// Noktanın bilinen engele uzaklığı (engel bilinmiyorsa çok büyük)
float noktaEngel(float x, float y) {
  if (!engelBiliniyor()) return 1e6;
  return parcayaUzaklik(x, y, engelX[0], engelY[0], engelX[1], engelY[1]);
}

// a-b yolunun bilinen engele en yakın olduğu uzaklık (kesiyorsa 0)
float parcaEngel(float ax, float ay, float bx, float by) {
  if (!engelBiliniyor()) return 1e6;
  float px = engelX[0], py = engelY[0], qx = engelX[1], qy = engelY[1];
  if (capraz(ax, ay, bx, by, px, py) * capraz(ax, ay, bx, by, qx, qy) < 0 &&
      capraz(px, py, qx, qy, ax, ay) * capraz(px, py, qx, qy, bx, by) < 0) return 0;
  float d = min(noktaEngel(ax, ay), noktaEngel(bx, by));
  d = min(d, parcayaUzaklik(px, py, ax, ay, bx, by));
  return min(d, parcayaUzaklik(qx, qy, ax, ay, bx, by));
}

// ---------------------------- Yol planı ------------------------------
// Uzak durulacak çemberler: hatırlanan kutular, ultrasoniğin gördüğü cisimler, bırakma alanı.
// Planlama başında toplanır; yalnız düz yolu kesenler kullanılır ki hesap kısa sürsün.
const uint8_t CEMBER = 4;
float cemX[CEMBER], cemY[CEMBER], cemR[CEMBER];
uint8_t cemAdet = 0;
float planEngelPay = 0;

void cemberEkle(float x, float y, float r, float hx, float hy) {
  if (cemAdet >= CEMBER) return;
  if (sq(x - hx) + sq(y - hy) < 260.0 * 260.0) return;                  // hedefin kendisi
  if (parcayaUzaklik(x, y, odoX, odoY, hx, hy) > r + 350) return;       // yolumuzda değil
  // Robot ya da hedef zaten içindeyse çemberi ona göre küçült
  r = min(r, (float)0.92 * sqrt(sq(x - odoX) + sq(y - odoY)));
  r = min(r, (float)0.92 * sqrt(sq(x - hx) + sq(y - hy)));
  cemX[cemAdet] = x;
  cemY[cemAdet] = y;
  cemR[cemAdet] = r;
  cemAdet++;
}

bool yolTemiz(float ax, float ay, float bx, float by) {
  if (parcaEngel(ax, ay, bx, by) < planEngelPay) return false;
  for (uint8_t i = 0; i < cemAdet; i++) {
    if (parcayaUzaklik(cemX[i], cemY[i], ax, ay, bx, by) < cemR[i]) return false;
  }
  return true;
}

// Hedefe giden yolda sıradaki nokta (x, y) ve toplam yol uzunluğu. Engelin ve çemberlerin
// köşelerinden en fazla ikisi üzerinden geçen yollar denenir, en kısası seçilir.
// Yol bulunamazsa 1e9 döner, (x, y) hedefin kendisidir.
// Dar sahada geniş payla yol bulunamazsa pay kademe kademe küçültülür.
float araNoktaBul(float hx, float hy, float &x, float &y) {
  float yol = 1e9;
  for (payCarpan = 1.0; payCarpan > 0.69; payCarpan -= 0.15) {
    yol = yolPlanla(hx, hy, x, y);
    if (yol < 1e8) return yol;
  }
  payCarpan = 1.0;
  return yol;
}

float yolPlanla(float hx, float hy, float &x, float &y) {
  x = hx;
  y = hy;
  float duz = sqrt(sq(hx - odoX) + sq(hy - odoY));
  float pay = engelPayi(), cisim = (kutuTasiniyor ? CISIM_PAY_DOLU_MM : CISIM_PAY_MM) * payCarpan;
  // Hedef ya da robot engele zaten yakınsa daha azı kabul
  planEngelPay = min(pay * (float)0.85, (float)0.92 * min(noktaEngel(odoX, odoY), noktaEngel(hx, hy)));
  cemAdet = 0;
  if (birakilanKutu > 0 && alanHizali) {
    cemberEkle(alanOnX + ALAN_DERINLIK_MM / 2 * cos(alanTeta), alanOnY + ALAN_DERINLIK_MM / 2 * sin(alanTeta), ALAN_CEMBER_MM, hx, hy);
  }
  for (uint8_t i = 0; i < CISIM_HAFIZA; i++) {
    if (cisimMs[i] != 0 && millis() - cisimMs[i] < CISIM_OMUR_MS) cemberEkle(cisimX[i], cisimY[i], (kutuTasiniyor ? US_CISIM_PAY_DOLU_MM : US_CISIM_PAY_MM) * payCarpan, hx, hy);
  }
  for (uint8_t i = 0; i < haritaKutuAdedi; i++) {
    if (!haritaKutu[i].bakildi) cemberEkle(haritaKutu[i].x, haritaKutu[i].y, cisim, hx, hy);
  }
  if (yolTemiz(odoX, odoY, hx, hy)) return duz;

  float nx[4 + 4 * CEMBER], ny[4 + 4 * CEMBER];
  uint8_t n = 0;
  if (engelBiliniyor()) {
    float ex = engelX[1] - engelX[0], ey = engelY[1] - engelY[0];
    float boy = max((float)1.0, sqrt(ex * ex + ey * ey));
    ex /= boy;
    ey /= boy;
    for (uint8_t i = 0; i < 4; i++) {
      float a = (i / 2 == 0 ? -1 : 1) * pay * 0.8, k = (i % 2 ? 1 : -1) * pay;
      nx[n] = engelX[i / 2] + a * ex - k * ey;
      ny[n] = engelY[i / 2] + a * ey + k * ex;
      n++;
    }
  }
  float yon = atan2(hy - odoY, hx - odoX) + PI / 4;
  for (uint8_t c = 0; c < cemAdet; c++) {
    for (uint8_t i = 0; i < 4; i++) {
      nx[n] = cemX[c] + cemR[c] * 1.5 * cos(yon + i * HALF_PI);
      ny[n] = cemY[c] + cemR[c] * 1.5 * sin(yon + i * HALF_PI);
      n++;
    }
  }
  float enKisa = 1e9;
  for (uint8_t i = 0; i < n; i++) {
    hatIsle();                         // hesap sürerken de DURDUR çalışsın
    float ilk = sqrt(sq(nx[i] - odoX) + sq(ny[i] - odoY));
    if (ilk < NOKTA_TOLERANS_MM * 0.8 || ilk >= enKisa) continue;
    if (noktaEngel(nx[i], ny[i]) < planEngelPay || !yolTemiz(odoX, odoY, nx[i], ny[i])) continue;
    float son = sqrt(sq(hx - nx[i]) + sq(hy - ny[i]));
    if (ilk + son < enKisa && yolTemiz(nx[i], ny[i], hx, hy)) {
      enKisa = ilk + son;
      x = nx[i];
      y = ny[i];
    }
    for (uint8_t j = 0; j < n; j++) {
      float t = ilk + sqrt(sq(nx[j] - nx[i]) + sq(ny[j] - ny[i])) + sqrt(sq(hx - nx[j]) + sq(hy - ny[j]));
      if (j == i || t >= enKisa) continue;
      if (!yolTemiz(nx[i], ny[i], nx[j], ny[j]) || !yolTemiz(nx[j], ny[j], hx, hy)) continue;
      enKisa = t;
      x = nx[i];
      y = ny[i];
    }
  }
  return enKisa;
}

// Yolda karşılaşılan, haritada olmayan cisim ya da saha sınırı: bir süre oradan geçme
void cisimEkle(float x, float y) {
  for (uint8_t i = 0; i < CISIM_HAFIZA; i++) {
    if (cisimMs[i] != 0 && millis() - cisimMs[i] < CISIM_OMUR_MS && sq(cisimX[i] - x) + sq(cisimY[i] - y) < 150.0 * 150.0) {
      cisimMs[i] = millis();
      return;
    }
  }
  cisimX[cisimSira] = x;
  cisimY[cisimSira] = y;
  cisimMs[cisimSira] = millis();
  cisimSira = (cisimSira + 1) % CISIM_HAFIZA;
}

// Önümüzde beklenmedik bir şey var: yerini hatırla, geri çekil. Yolu çağıran yeniden planlar.
// Engelin uçları henüz bilinmiyorsa bir kez etrafa bakıp onları arar.
void engeliIsle() {
  fren();
  Serial.print(F("Engel goruldu, us sol/sag cm: "));
  Serial.print(usSolCm); Serial.print(F(" ")); Serial.print(usSagCm);
  Serial.print(F(" kamera: ")); Serial.println(kameraEngelYakin());
  odometriGuncelle();
  payCarpan = 1.0;
  bool bilinen = engelBiliniyor() && noktaEngel(odoX + 300 * cos(odoTeta), odoY + 300 * sin(odoTeta)) < 220;
  if (!bilinen) {
    for (int8_t yan = -1; yan <= 1; yan += 2) {
      int cm = yan > 0 ? usSolCm : usSagCm;
      if (cm <= 2 || cm >= ENGEL_MESAFE_CM + 8) continue;
      float cx, cy;
      usNoktasi(cm, yan, cx, cy);
      cisimEkle(cx, cy);
    }
  }
  git(-(kutuTasiniyor ? KACINMA_GERI_DOLU_MM : KACINMA_GERI_MM), HIZ_NORMAL, false, false);
  if (ucHicGoruldu && !engelBiliniyor() && engelBlok.var && ucAramaSayisi < 4) {
    ucAramaSayisi++;
    don(-90, HIZ_TARAMA);
    etrafiHaritala(180);
  }
}

float yolUzunlugu(float hx, float hy) {
  float x, y;
  return araNoktaBul(hx, hy, x, y);
}

// Engele çok yakınken dönersek çatal ya da kutu çarpar: önce düz ileri ya da geri uzaklaş
void donmekIcinUzaklas() {
  if (engelIcindeyiz || !engelBiliniyor()) return;
  float gerek = kutuTasiniyor ? DONUS_YARICAP_DOLU_MM : DONUS_YARICAP_MM;
  if (payCarpan < 0.99) gerek -= 45;               // dar yerdeyiz, gereken en az açıklıkla yetin
  if (noktaEngel(odoX, odoY) >= gerek) return;
  engelIcindeyiz = 1;
  float geri = noktaEngel(odoX - 150 * cos(odoTeta), odoY - 150 * sin(odoTeta));
  float ileri = noktaEngel(odoX + 150 * cos(odoTeta), odoY + 150 * sin(odoTeta));
  if (geri >= ileri) git(-(int)(gerek - noktaEngel(odoX, odoY) + 60), HIZ_YAVAS, false, false);
  else git((int)(gerek - noktaEngel(odoX, odoY) + 60), HIZ_YAVAS, true, false);
  engelIcindeyiz = 0;
}

// Sarı silindir (engelin ucu) görüldü: yerini haritaya işle
void ucGoruldu(const Blok &b) {
  if (b.h < UC_MIN_YUKSEKLIK) return;
  ucHicGoruldu = true;
  if (b.x - b.w / 2 < 4 || b.x + b.w / 2 > 2 * KAMERA_ORTA_X - 4) return;     // kenarda kesilmiş
  Blok s = b;
  s.w = b.h;                                       // mesafe yükseklikten
  float x, y;
  blokKonumu(s, UC_YUKSEK_K, x, y);
  for (uint8_t i = 0; i < 2; i++) {
    if (!engelUcVar[i]) continue;
    if (sqrt(sq(engelX[i] - x) + sq(engelY[i] - y)) > 420) continue;
    // Ucun yeri hep güncellenir: odometri kaysa bile engelin robota göre yeri doğru kalır
    if (engelUcSayi[i] < 12) engelUcSayi[i]++;
    float k = max((float)0.2, (float)1.0 / engelUcSayi[i]);
    engelX[i] += k * (x - engelX[i]);
    engelY[i] += k * (y - engelY[i]);
    ucUyumsuz = 0;
    return;
  }
  for (uint8_t i = 0; i < 2; i++) {
    if (engelUcVar[i]) continue;
    float d = engelUcVar[1 - i] ? sqrt(sq(engelX[1 - i] - x) + sq(engelY[1 - i] - y)) : 1000;
    if (d < 600 || d > 2400) return;
    engelX[i] = x;
    engelY[i] = y;
    engelUcVar[i] = true;
    engelUcSayi[i] = 1;
    return;
  }
  // İki uç da biliniyor ama gördüğümüz ikisine de uymuyor: konumumuz çok kaymış olabilir
  if (++ucUyumsuz > 25) {
    ucUyumsuz = 0;
    engelUcVar[0] = engelUcVar[1] = false;
    engelUcSayi[0] = engelUcSayi[1] = 0;
  }
}

// Engel haritada ve kamerada: görünen iki kenarın yönü, uçların yönüdür. Harita kaymışsa uçları
// bakış çizgisine dik yönde azar azar düzelt. Uzaklık ölçülmez, yalnız yön.
void engelKenarDuzelt() {
  if (!engelBiliniyor() || kutuTasiniyor) return;       // çataldaki kutu engelin bir kısmını örtebilir
  float cx = odoX + KAMERA_ONDE_MM * cos(odoTeta), cy = odoY + KAMERA_ONDE_MM * sin(odoTeta);
  float yon[2];
  for (uint8_t i = 0; i < 2; i++) yon[i] = aciNormalize(atan2(engelY[i] - cy, engelX[i] - cx) - odoTeta);
  uint8_t solUc = yon[0] > yon[1] ? 0 : 1;
  for (int8_t yan = -1; yan <= 1; yan += 2) {           // -1: görüntünün solu, +1: sağı
    int px = engelBlok.x + yan * engelBlok.w / 2;
    if (px < 8 || px > 2 * KAMERA_ORTA_X - 8) continue; // kenarda kesilmiş, uç orası değil
    uint8_t uc = yan < 0 ? solUc : 1 - solUc;
    float fark = -(px - KAMERA_ORTA_X) * KAMERA_DERECE_PIKSEL * DEG_TO_RAD - yon[uc];
    float d = sqrt(sq(engelX[uc] - cx) + sq(engelY[uc] - cy));
    if (fabs(fark) > 0.3 || d < 200 || fabs(fark) * d > 250) continue;
    float a = odoTeta + yon[uc] + HALF_PI;
    engelX[uc] += 0.1 * fark * d * cos(a);
    engelY[uc] += 0.1 * fark * d * sin(a);
  }
}

// Yeri bilinen bir işareti (gx, gy) konumunda ölçtük: odometriyi azar azar düzelt
void odometriDuzelt(float olcX, float olcY, float gx, float gy) {
  float fx = gx - olcX, fy = gy - olcY;
  if (fx * fx + fy * fy > 500.0 * 500.0) return;
  float aciFark = aciNormalize(atan2(gy - odoY, gx - odoX) - atan2(olcY - odoY, olcX - odoX));
  odoTeta = aciNormalize(odoTeta + DUZELT_ACI * aciFark);
  odoX += DUZELT_KONUM * fx;
  odoY += DUZELT_KONUM * fy;
}

// Kart görünüyorsa odometriyi karta göre kaydır (açıya dokunmaz). Kart ölçülemezse false.
bool karttanKonumBul() {
  float kx, ky, oran;
  if (!kartOlc(kx, ky, oran)) return false;
  odoX += alanOnX + ALAN_DERINLIK_MM * cos(alanTeta) - kx;
  odoY += alanOnY + ALAN_DERINLIK_MM * sin(alanTeta) - ky;
  return true;
}

void haritadanKutuSil(float x, float y) {
  for (uint8_t i = 0; i < haritaKutuAdedi; i++) {
    if (sqrt(sq(haritaKutu[i].x - x) + sq(haritaKutu[i].y - y)) < 350) haritaKutu[i].bakildi = true;
  }
}

// Kutuya KUTU_BEKLEME_MM kala, engelin karşı tarafında kalmayacak şekilde dur
void kutununOnuneGit(float kx, float ky) {
  odometriGuncelle();
  float x, y;
  araNoktaBul(kx, ky, x, y);
  if (x != kx || y != ky) {                        // arada engel var: önce köşeyi dön
    noktayaGit(x, y);
    araNoktaBul(kx, ky, x, y);
    if (x != kx || y != ky) noktayaGit(x, y);
  }
  float dx = kx - odoX, dy = ky - odoY, mesafe = sqrt(dx * dx + dy * dy);
  if (mesafe <= KUTU_BEKLEME_MM) return;
  float oran = (mesafe - KUTU_BEKLEME_MM) / mesafe;
  noktayaGit(odoX + dx * oran, odoY + dy * oran);
}

// Haritadaki bir noktaya git. Bilinen engelin etrafından planlayarak dolaşır,
// bilinmeyen engele ve sınıra gelirse kaçıp yeniden dener.
bool noktayaGit(float hx, float hy) {
  unsigned long bas = millis();
  uint8_t cizgiSayisi = 0, yolYok = 0;
  for (int deneme = 0; deneme < 14; deneme++) {
    if (millis() - bas > 40000UL || cizgiSayisi >= 3) return false;
    odometriGuncelle();
    float x, y;
    if (araNoktaBul(hx, hy, x, y) > 1e8 && ++yolYok >= 3) return false;
    bool araNokta = x != hx || y != hy;
    float mesafe = sqrt(sq(x - odoX) + sq(y - odoY));
    if (!araNokta && mesafe < NOKTA_TOLERANS_MM) return true;
    yoneDon(atan2(y - odoY, x - odoX), HIZ_DONUS);
    HareketSonuc s = git((int)min(mesafe, (float)450), HIZ_NORMAL, true, true);
    if (s == CIZGI) {
      cizgiSayisi++;
      cisimEkle(odoX + (CIZGI_ONDE_MM + 160) * cos(odoTeta), odoY + (CIZGI_ONDE_MM + 160) * sin(odoTeta));
      cizgidenKac();
    } else if (s == ENGEL) {
      if (yolYok > 0) engeldenKac();
      else engeliIsle();
    }
    if (sureDoldu()) return false;
  }
  return false;
}
