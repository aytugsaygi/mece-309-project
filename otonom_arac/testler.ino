// =====================================================================
//  TESTLER: telefondaki "Test" sekmesinden ya da USB ile Seri Monitör'den
//  Seri Monitör: 115200 baud, satır sonu "Yok" ya da "Yeni satır"
// =====================================================================

void testMenusu() {
  Serial.println(F("\n=== TEST MENUSU (Seri Monitor) ==="));
  Serial.println(F("k : kameranin gordukleri (5 s)      i : cizgi sensorleri (5 s)"));
  Serial.println(F("u : ultrasonikler (5 s)             e : enkoderler (10 s, tekeri elle cevirin)"));
  Serial.println(F("j : jiroskop (10 s, elle cevirin)   m : motor yonu testi"));
  Serial.println(F("f : 500 mm ileri    g : 500 mm geri  d : 360 derece don   r : 90 derece sola"));
  Serial.println(F("a : catal asagi     y : catal yukari s<aci> : servo (ornek s45)"));
  Serial.println(F("t : kutuyu takip et q : tarama testi o : konum   v : ayarlari varsayilana dondur"));
  Serial.println(F("Telefondaki Test sekmesi de ayni testleri yapar."));
}

void testMenusuKomut() {
  char c = Serial.read();
  unsigned long bas = millis();
  switch (c) {
    case 'k':
      while (millis() - bas < 5000) {
        if (!kameraGuncelle()) Serial.println(F("HuskyLens cevap vermiyor"));
        else if (nesneSayisi == 0) Serial.println(F("(bir sey gorunmuyor)"));
        for (uint8_t i = 0; i < nesneSayisi; i++) {
          const Nesne &n = nesneler[i];
          Serial.print(F("ID=")); Serial.print(n.id);
          Serial.print(F(" x=")); Serial.print(n.x);
          Serial.print(F(" y=")); Serial.print(n.y);
          Serial.print(F(" w=")); Serial.print(n.w);
          Serial.print(F(" h=")); Serial.print(n.h);
          Serial.print(F("  ~")); Serial.print((int)(mesafeMm(n, ETIKET_KUTU_MM) / 10)); Serial.println(F(" cm (kutu etiketi sayilirsa)"));
        }
        bekle(250);
      }
      break;
    case 'i':
      while (millis() - bas < 5000) {
        Serial.print(F("sol=")); Serial.print(analogRead(PIN_IR_SOL)); Serial.print(F(" (zemin ")); Serial.print(irZeminSol);
        Serial.print(F(")  sag=")); Serial.print(analogRead(PIN_IR_SAG)); Serial.print(F(" (zemin ")); Serial.print(irZeminSag);
        Serial.print(F(")  arka=")); Serial.print(analogRead(PIN_IR_ARKA)); Serial.print(F(" (zemin ")); Serial.print(irZeminArka);
        Serial.print(F(")  bant: ")); Serial.print(solCizgide()); Serial.print(F(" ")); Serial.println(sagCizgide());
        bekle(200);
      }
      break;
    case 'u':
      while (millis() - bas < 5000) {
        Serial.print(F("sol=")); Serial.print(usOlc(PIN_US_SOL_TRIG, PIN_US_SOL_ECHO)); bekle(30);
        Serial.print(F(" cm  sag=")); Serial.print(usOlc(PIN_US_SAG_TRIG, PIN_US_SAG_ECHO)); bekle(30);
        Serial.print(F(" cm  arka=")); Serial.print(usOlc(PIN_US_ARKA_TRIG, PIN_US_ARKA_ECHO)); Serial.println(F(" cm"));
        bekle(200);
      }
      break;
    case 'e':
      while (millis() - bas < 10000) {
        Serial.print(F("enkoder sol=")); Serial.print(solSayac); Serial.print(F(" sag=")); Serial.println(sagSayac);
        bekle(300);
      }
      break;
    case 'j':
      if (!jiroHazir) Serial.println(F("Jiroskop yok ya da hazir degil"));
      while (millis() - bas < 10000) {
        bekle(200);
        Serial.print(F("yon=")); Serial.print(odoTeta * RAD_TO_DEG, 1); Serial.println(F(" derece (sola donunce artmali)"));
      }
      break;
    case 'm': motorTesti(); break;
    case 'f': git(500, AYAR(SURUS_HIZI), false, false, false); konumYaz(); break;
    case 'g': git(-500, AYAR(SURUS_HIZI), false, false, false); konumYaz(); break;
    case 'd': don(360, AYAR(DONUS_HIZI)); konumYaz(); break;
    case 'r': don(90, AYAR(DONUS_HIZI)); konumYaz(); break;
    case 'a': catalIndir(); break;
    case 'y': catalKaldir(); break;
    case 's': {
      int aci = Serial.parseInt();
      catalGit(aci);
      Serial.print(F("Servo: ")); Serial.println(catalAci);
      break;
    }
    case 't': kutuTakipTesti(); break;
    case 'q': taramaTesti(); break;
    case 'o': konumYaz(); break;
    case 'v': ayarSifirla(); Serial.println(F("Ayarlar varsayilana dondu")); break;
    case 'h': testMenusu(); break;
    default: break;
  }
}

void konumYaz() {
  odometriGuncelle();
  GUNLUK("x=%d y=%d mm yon=%d derece", (int)odoX, (int)odoY, (int)(odoTeta * RAD_TO_DEG));
}

// Sırayla: sol ileri, sol geri, sağ ileri, sağ geri. Tekerler havadayken yapılır.
void motorTesti() {
  gunluk(F("Sol ileri"));  motorlar(60, 0);  bekle(1000); dur(); bekle(500);
  gunluk(F("Sol geri"));   motorlar(-60, 0); bekle(1000); dur(); bekle(500);
  gunluk(F("Sag ileri"));  motorlar(0, 60);  bekle(1000); dur(); bekle(500);
  gunluk(F("Sag geri"));   motorlar(0, -60); bekle(1000); dur();
}

void duzGitmeTesti() {
  gunluk(F("500 mm ileri gidiliyor"));
  git(500, AYAR(SURUS_HIZI), false, false, false);
  konumYaz();
}

void donusTesti() {
  gunluk(F("Sola tam tur donuluyor"));
  don(360, AYAR(DONUS_HIZI));
  konumYaz();
}

void taramaTesti() {
  gunluk(F("Tarama: kutu gorunene kadar donuluyor"));
  if (tarama(360, 1)) GUNLUK("Kutu bulundu (%c)", hedefKutu >= 1 && hedefKutu <= 3 ? 'A' + hedefKutu - 1 : '?');
  else gunluk(F("Tam turda kutu gorulmedi"));
}

// Kamerayla kutuya dön ve SON_YAKLASMA mesafesine kadar yaklaş (çatal kullanmadan)
void kutuTakipTesti() {
  gunluk(F("Takip: kutuya yaklasiliyor"));
  Nesne n;
  uint8_t no;
  if (!kutuGor(n, no, 5)) {
    gunluk(F("Kutu gorunmuyor"));
    return;
  }
  hedefKutu = no;
  sonGorulmeMs = millis();
  unsigned long bas = millis(), sonYazi = 0;
  while (millis() - bas < 20000) {
    if (!hedefiGor(n)) {
      dur();
      if (millis() - sonGorulmeMs > 1000) {
        gunluk(F("Kutu kayboldu"));
        return;
      }
      bekle(20);
      continue;
    }
    sonGorulmeMs = millis();
    int hata = n.x - AYAR(CATAL_ORTASI_X);
    float d = mesafeMm(n, ETIKET_KUTU_MM);
    if (millis() - sonYazi > 700) {
      sonYazi = millis();
      GUNLUK("Kutu %d cm, %d px %s", (int)(d / 10), abs(hata), hata > 0 ? "sagda" : "solda");
    }
    if (cizgiVarMi()) {
      fren();
      gunluk(F("Bant goruldu, takip durdu"));
      return;
    }
    if (d <= AYAR(SON_YAKLASMA)) {
      fren();
      GUNLUK("Kutuya ulasildi (%d cm)", (int)(d / 10));
      return;
    }
    int taban = abs(hata) > 60 ? 0 : AYAR(YAKLASMA_HIZI);
    int fark = constrain((int)(hata * 0.25), -35, 35);
    motorlar(taban + fark, taban - fark);
    bekle(20);
  }
  dur();
  gunluk(F("Takip bitti (20 s)"));
}

// Önündeki kutuyu almayı dene: çapraz mı, hizalan, çatalı sok, kaldır, kontrol et
void kutuAlmaTesti() {
  Nesne n;
  uint8_t no;
  if (!kutuGor(n, no, 5)) {
    gunluk(F("Kutu gorunmuyor"));
    return;
  }
  hedefKutu = no;
  sonGorulmeMs = millis();
  if (!kutununKarsisinaGec() || !ortala()) {
    gunluk(F("Kutu kayboldu"));
    return;
  }
  if (kutuyuKaldir()) {
    tasinanKutu = hedefKutu;
    ledAyarla();
    gunluk(F("Kutu alindi"));
  } else {
    gunluk(F("Kutu alinamadi"));
  }
}
