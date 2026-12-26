// =====================================================================
//  KAMERA: HuskyLens V1
//  Etiket modunda (Tag Recognition): A, B, C kutular, D kolon (alanın arkası), F engel (ID'ler ayarlarda).
//  Renk modunda (Color Recognition): kutu rengi ID_KUTU_A, engel rengi ID_ENGEL.
//  Görüntü 320 x 240 piksel; x, y nesnenin ortası, w, h eni ve boyu.
// =====================================================================

void kameraModunuAyarla() {
  huskylens.writeAlgorithm(AYAR(KAMERA_MODU) == 0 ? ALGORITHM_TAG_RECOGNITION : ALGORITHM_COLOR_RECOGNITION);
}

// Kameradan yeni bir kare iste ve gördüğü nesneleri sakla
bool kameraGuncelle() {
  nesneSayisi = 0;
  if (!kameraVar || !huskylens.request()) return false;
  sonKameraMs = millis();
  odometriGuncelle();
  while (huskylens.available()) {
    HUSKYLENSResult r = huskylens.read();
    if (r.command != COMMAND_RETURN_BLOCK || r.ID <= 0) continue;   // ID 0: öğretilmemiş
    if (nesneSayisi >= MAKS_NESNE) continue;
    Nesne &n = nesneler[nesneSayisi++];
    n.id = r.ID;
    n.x = r.xCenter;
    n.y = r.yCenter;
    n.w = r.width;
    n.h = r.height;
  }
  if (gorevBasladi && durum == ALANA_GIT) kolonlaDuzelt();
  return true;
}

// Kameradan nesnenin yüzüne uzaklık (mm), nesnenin görünen eninden. boy: etiketin gerçek boyu (mm)
float mesafeMm(const Nesne &n, float boy) {
  return AYAR(MESAFE_SABITI) * 100.0 * (boy / ETIKET_KUTU_MM) / max((int)n.w, 1);
}

// Aynı uzaklık, görünen boyundan: etiket yan dursa da doğru (eni daralır, boyu değişmez)
float yukseklikMesafe(const Nesne &n, float boy) {
  return AYAR(MESAFE_SABITI) * 100.0 * (boy / ETIKET_KUTU_MM) * (AYAR(DUZ_ORAN) / 1000.0) / max((int)n.h, 1);
}

// Etikete yatay uzaklık (mm), etiketin üst ve alt kenarının görüş açısından. Etiketin yerden yüksekliği ve
// yana dönüklüğü sonucu pek değiştirmez. Odak uzaklığı MESAFE_SABITI'nden, eğim KAMERA_EGIM_DERECE'den.
float dikeyMesafe(const Nesne &n, float boy) {
  float f = AYAR(MESAFE_SABITI) * 100.0 / ETIKET_KUTU_MM;
  float e = KAMERA_EGIM_DERECE * DEG_TO_RAD;
  float ust = atan((120 - (n.y - n.h / 2.0)) / f) - e;
  float alt = atan((120 - (n.y + n.h / 2.0)) / f) - e;
  float fark = tan(ust) - tan(alt);
  return fark > 0.01 ? boy / fark : 99999;
}

// Nesnenin sahadaki yaklaşık yeri (başlangıç çerçevesinde)
void nesneYeri(const Nesne &n, float boy, float &x, float &y) {
  float d = mesafeMm(n, boy) + AYAR(KAMERA_ONDE);
  float aci = odoTeta - (n.x - KAMERA_ORTA_X) * KAMERA_DERECE_PIKSEL * DEG_TO_RAD;   // sağdaki nesne -> eksi
  x = odoX + d * cos(aci);
  y = odoY + d * sin(aci);
}

// Kimliğe göre kutu numarası: 1-3 A-C, renk modunda 9, kutu değilse 0
uint8_t kutuNo(uint8_t id) {
  if (AYAR(KAMERA_MODU) == 1) return id == AYAR(ID_KUTU_A) ? 9 : 0;
  if (id == AYAR(ID_KUTU_A)) return 1;
  if (id == AYAR(ID_KUTU_B)) return 2;
  if (id == AYAR(ID_KUTU_C)) return 3;
  return 0;
}

// Bu kutu alınabilir mi? Alana bırakılmış ya da az önce alınamamış kutular aranmaz.
bool kutuGecerli(const Nesne &n, uint8_t no) {
  if (no == 0 || n.w < 6 || n.h < 6) return false;
  if (no <= 3 && (birakilanMaske & (1 << (no - 1)))) return false;
  if (no == atlananKutu && millis() - atlamaMs < 60000UL) return false;
  float x, y;
  nesneYeri(n, ETIKET_KUTU_MM, x, y);
  return !alandaMi(x, y, 100);
}

// Görünen alınabilir kutulardan en yakını (en geniş görüneni)
bool enIyiKutu(Nesne &sonuc, uint8_t &no) {
  int en = -1;
  for (uint8_t i = 0; i < nesneSayisi; i++) {
    uint8_t k = kutuNo(nesneler[i].id);
    if (!kutuGecerli(nesneler[i], k)) continue;
    if (en < 0 || nesneler[i].w > nesneler[en].w) en = i;
  }
  if (en < 0) return false;
  sonuc = nesneler[en];
  no = kutuNo(sonuc.id);
  return true;
}

// Birkaç kare dene
bool kutuGor(Nesne &n, uint8_t &no, uint8_t kare) {
  for (uint8_t i = 0; i < kare; i++) {
    if (i > 0) bekle(40);
    if (kameraGuncelle() && enIyiKutu(n, no)) return true;
  }
  return false;
}

// Bu kimlikteki en geniş nesne
bool nesneBul(uint8_t id, Nesne &sonuc) {
  if (id == 0 || millis() - sonKameraMs > 300) return false;
  int en = -1;
  for (uint8_t i = 0; i < nesneSayisi; i++) {
    if (nesneler[i].id != id) continue;
    if (en < 0 || nesneler[i].w > nesneler[en].w) en = i;
  }
  if (en < 0) return false;
  sonuc = nesneler[en];
  return true;
}

// Peşinde olduğumuz kutuyu gör (gerekirse yeni bir kare iste)
bool hedefiGor(Nesne &n) {
  if (millis() - sonKameraMs > 40) kameraGuncelle();
  if (hedefKutu == 9 || hedefKutu == 0) {
    uint8_t no;
    return enIyiKutu(n, no);
  }
  uint8_t id = hedefKutu == 1 ? AYAR(ID_KUTU_A) : hedefKutu == 2 ? AYAR(ID_KUTU_B) : AYAR(ID_KUTU_C);
  return nesneBul(id, n) && kutuGecerli(n, hedefKutu);
}

// Kutunun bize göre dönüklüğü (radyan, 0-45 derece). İki yüzü birden görünüyorsa
// hangi yöne gidileceği de bulunur (yon: +1 sola, -1 sağa), yoksa 0.
bool kutuAcisiOlc(Nesne &n, float &aci, int8_t &yon) {
  aci = 0;
  yon = 0;
  if (AYAR(KAMERA_MODU) == 1) return hedefiGor(n);     // renk modunda açı ölçülemez
  float toplam = 0;
  uint8_t adet = 0;
  for (uint8_t k = 0; k < 6; k++) {
    if (k > 0) bekle(40);
    if (!hedefiGor(n)) continue;
    Nesne ikinci;
    bool iki = false;
    for (uint8_t i = 0; i < nesneSayisi; i++) {        // aynı kutunun öbür yüzü
      const Nesne &m = nesneler[i];
      if (m.id == n.id && (m.x != n.x || m.w != n.w)) {
        ikinci = m;
        iki = true;
      }
    }
    if (iki) yon = n.x < ikinci.x ? 1 : -1;           // sol yüze yönelirsek sola gitmeliyiz
    toplam += (AYAR(DUZ_ORAN) / 1000.0) * n.w / max((int)n.h, 1);   // tam karşıdan 1, döndükçe küçülür
    adet++;
  }
  if (adet == 0) return false;
  // Önce oranların ortalaması, sonra açı: 1'e yakın değerlerde tek tek açı almak gürültüyü büyütür
  aci = acos(constrain(toplam / adet, 0.0, 1.0));
  return true;
}

bool kolonGorunuyor() {
  Nesne n;
  return nesneBul(AYAR(ID_KOLON), n);
}

// Kolon etiketi görünüyorsa konumu ona göre düzelt (alana giderken)
void kolonlaDuzelt() {
  if (AYAR(KAMERA_MODU) == 1) return;
  for (uint8_t i = 0; i < nesneSayisi; i++) {
    const Nesne &n = nesneler[i];
    if (n.id != AYAR(ID_KOLON) || n.h < 10) continue;
    if (n.x - n.w / 2 < 4 || n.x + n.w / 2 > 2 * KAMERA_ORTA_X - 4) continue;   // kenarda kesilmiş
    float tx, ty;
    kolonEtiketYeri(tx, ty);
    float mesafe = dikeyMesafe(n, ETIKET_KOLON_MM);
    float aci = odoTeta - (n.x - KAMERA_ORTA_X) * KAMERA_DERECE_PIKSEL * DEG_TO_RAD;
    float rx = tx - mesafe * cos(aci) - AYAR(KAMERA_ONDE) * cos(odoTeta);
    float ry = ty - mesafe * sin(aci) - AYAR(KAMERA_ONDE) * sin(odoTeta);
    if (sq(rx - odoX) + sq(ry - odoY) > 1000.0 * 1000.0) continue;   // ölçüm şüpheli
    odoX += 0.3 * (rx - odoX);
    odoY += 0.3 * (ry - odoY);
  }
}
