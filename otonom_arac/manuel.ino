// =====================================================================
//  MANUEL MOD (CALISMA_MODU 2): telefondan sürüş ve haritalama
//  Görev başlatılınca telefondan gelen hiçbir komut uygulanmaz.
// =====================================================================

void manuelDongusu() {
  odometriGuncelle();
  while (hatOku()) {
    manuelKomut(hatTampon);
    if (gorevBasladi) return;
  }
  // Bağlantı koparsa robot kaçıp gitmesin
  if (millis() - sonManuelMs > MANUEL_ZAMAN_ASIMI_MS && (solKomut != 0 || sagKomut != 0)) fren();
  usGuncelle();
  if (millis() - sonKameraDenemeMs > 250) {
    sonKameraDenemeMs = millis();
    kameraGuncelle();
  }
  telemetriGonder();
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
    manuelIslem(k);
  }
}

void manuelIslem(char k) {
  switch (k) {
    case 'Y': catalKaldir(); break;
    case 'A': catalIndir(); break;
    case 'Z':                              // alanı kaydet: çizgiye hizalan, kaydet, geri çekil
      if (cizgiyeHizalan()) alaniBul();
      git(-BIRAKMA_SONRASI_GERI_MM, HIZ_YAVAS, false, false);
      break;
    case 'K':                              // görünen en yakın kutuyu kaydet
      if (kameraGuncelle() && enIyiKutuBul(hedef)) {
        float x, y;
        blokKonumu(hedef, KUTU_MESAFE_K, x, y);
        haritayaKutuEkle(x, y);
      }
      break;
    case '1': engelUcuKaydet(0); break;
    case '2': engelUcuKaydet(1); break;
    case 'S': haritaSil(); break;
    case 'G':
      gorevBasladi = true;
      gorevBaslangicMs = millis();
      durumDegistir(KUTU_ARA);
      break;
    default: break;
  }
  sonManuelMs = 0;
}
