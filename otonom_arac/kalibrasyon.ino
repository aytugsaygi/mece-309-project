// =====================================================================
//  TESTLER: telefondaki Test sekmesinden ya da USB ile Seri Monitör'den
//  Seri Monitör: 115200 baud, satır sonu "Yok" ya da "Yeni satır"
// =====================================================================

void kalibrasyonYardim() {
  Serial.println(F("\n=== KALIBRASYON MENUSU ==="));
  Serial.println(F("k : kamera bloklarini yazdir (5 s)"));
  Serial.println(F("n : kameranin gordugu her seyi ID ile yazdir (10 s)"));
  Serial.println(F("t : kutuyu takip et (15 s, tekerler doner!)"));
  Serial.println(F("i : cizgi sensorleri (5 s)"));
  Serial.println(F("u : ultrasonik (5 s)"));
  Serial.println(F("e : enkoder sayaclari (10 s, tekeri elle cevirin)"));
  Serial.println(F("j : jiroskop acisi (10 s, robotu elle cevirin)"));
  Serial.println(F("m : motor yonu testi (sol ileri/geri, sag ileri/geri)"));
  Serial.println(F("f : 500 mm ileri git     g : 500 mm geri git"));
  Serial.println(F("d : 360 derece don       r : 90 derece sola don"));
  Serial.println(F("a : catal asagi          y : catal yukari"));
  Serial.println(F("s<aci> : servoyu aciya gotur (ornek: s45)"));
  Serial.println(F("o : odometriyi yazdir    v : ayarlari varsayilana dondur    h : bu menu"));
}

void kalibrasyonDongusu() {
  if (!Serial.available()) return;
  char c = Serial.read();
  unsigned long bas;

  switch (c) {
    case 'k':
      bas = millis();
      while (millis() - bas < 5000) {
        if (kameraGuncelle()) {
          for (uint8_t i = 0; i < kutuAdedi; i++) {
            Blok &b = kutular[i];
            Serial.print(F("KUTU id=")); Serial.print(b.id);
            Serial.print(F(" x=")); Serial.print(b.x);
            Serial.print(F(" y=")); Serial.print(b.y);
            Serial.print(F(" w=")); Serial.print(b.w);
            Serial.print(F(" h=")); Serial.println(b.h);
          }
          if (isaret.var) {
            Serial.print(F("ISARET x=")); Serial.print(isaret.x);
            Serial.print(F(" y=")); Serial.print(isaret.y);
            Serial.print(F(" w=")); Serial.print(isaret.w);
            Serial.print(F(" h=")); Serial.println(isaret.h);
          }
          if (engelBlok.var) {
            Serial.print(F("ENGEL x=")); Serial.print(engelBlok.x);
            Serial.print(F(" w=")); Serial.print(engelBlok.w);
            Serial.print(F(" alt_y=")); Serial.print(engelBlok.y + engelBlok.h / 2);
            Serial.print(F(" yakin=")); Serial.println(kameraEngelYakin());
          }
          if (ucBlok.var) {
            Serial.print(F("SILINDIR x=")); Serial.print(ucBlok.x);
            Serial.print(F(" w=")); Serial.print(ucBlok.w);
            Serial.print(F(" h=")); Serial.println(ucBlok.h);
          }
          if (engelUcVar[0] || engelUcVar[1]) {
            Serial.print(F("ENGEL UCLARI (haritada) olcum sayisi: ")); Serial.print(engelUcSayi[0]);
            Serial.print(F(" / ")); Serial.println(engelUcSayi[1]);
          }
          if (kutuAdedi == 0 && !isaret.var && !engelBlok.var && !ucBlok.var) Serial.println(F("(blok yok)"));
        } else {
          Serial.println(F("HuskyLens cevap vermiyor"));
        }
        bekle(200);
      }
      break;

    case 't': kutuTakipTesti(); break;

    case 'n':                          // ID ayarlarından bağımsız: öğretme doğru mu diye bakmak için
      bas = millis();
      while (millis() - bas < 10000) {
        if (!huskylens.request()) {
          Serial.println(F("HuskyLens cevap vermiyor"));
        } else {
          if (!huskylens.available()) Serial.println(F("(blok yok)"));
          while (huskylens.available()) {
            HUSKYLENSResult r = huskylens.read();
            if (r.command != COMMAND_RETURN_BLOCK) continue;
            Serial.print(F("ID=")); Serial.print(r.ID);
            Serial.print(F(" x=")); Serial.print(r.xCenter);
            Serial.print(F(" y=")); Serial.print(r.yCenter);
            Serial.print(F(" w=")); Serial.print(r.width);
            Serial.print(F(" h=")); Serial.println(r.height);
          }
        }
        bekle(300);
      }
      break;

    case 'i':
      bas = millis();
      while (millis() - bas < 5000) {
        Serial.print(F("IR sol=")); Serial.print(analogRead(PIN_IR_SOL));
        Serial.print(F(" (zemin ")); Serial.print(irZeminSol);
        Serial.print(F(")  sag=")); Serial.print(analogRead(PIN_IR_SAG));
        Serial.print(F(" (zemin ")); Serial.print(irZeminSag);
        Serial.print(F(")  arka=")); Serial.print(analogRead(PIN_IR_ARKA));
        Serial.print(F(" (zemin ")); Serial.print(irZeminArka);
        Serial.print(F(")  cizgi: ")); Serial.print(solCizgide());
        Serial.print(F(" ")); Serial.println(sagCizgide());
        bekle(200);
      }
      break;

    case 'u':
      bas = millis();
      while (millis() - bas < 5000) {
        Serial.print(F("US sol=")); Serial.print(usOlc(PIN_US_SOL_TRIG, PIN_US_SOL_ECHO));
        bekle(30);
        Serial.print(F(" cm  sag=")); Serial.print(usOlc(PIN_US_SAG_TRIG, PIN_US_SAG_ECHO));
        bekle(30);
        Serial.print(F(" cm  arka=")); Serial.print(usOlc(PIN_US_ARKA_TRIG, PIN_US_ARKA_ECHO));
        Serial.println(F(" cm"));
        bekle(200);
      }
      break;

    case 'e':
      bas = millis();
      while (millis() - bas < 10000) {
        Serial.print(F("Enkoder sol=")); Serial.print(solSayac);
        Serial.print(F(" sag=")); Serial.println(sagSayac);
        bekle(300);
      }
      break;

    case 'j':
      if (!jiroHazir) Serial.println(F("Jiroskop yok ya da hazir degil"));
      bas = millis();
      sonHareketMs = millis();
      while (millis() - bas < 10000) {
        sonHareketMs = millis();       // elle çevirirken de açıyı say
        bekle(200);
        Serial.print(F("Yon=")); Serial.print(odoTeta * RAD_TO_DEG, 1);
        Serial.println(F(" der (sola donunce artmali)"));
      }
      break;

    case 'm':
      motorTesti();
      break;

    case 'f': git(500, HIZ_NORMAL, false, false);  odometriYazdir(); break;
    case 'g': git(-500, HIZ_NORMAL, false, false); odometriYazdir(); break;
    case 'd': don(360, HIZ_DONUS); odometriYazdir(); break;
    case 'r': don(90, HIZ_DONUS);  odometriYazdir(); break;
    case 'a': catalIndir();  Serial.println(F("Catal asagi"));  break;
    case 'y': catalKaldir(); Serial.println(F("Catal yukari")); break;

    case 's': {
      int aci = Serial.parseInt();
      catalGit(aci);
      Serial.print(F("Servo: ")); Serial.println(catalAci);
      break;
    }

    case 'o': odometriYazdir(); break;
    case 'v': ayarSifirla(); Serial.println(F("Ayarlar varsayilana dondu")); break;
    case 'h': kalibrasyonYardim(); break;
    default: break;
  }
}

// Sırayla: sol ileri, sol geri, sağ ileri, sağ geri. Tekerler havadayken yapılır.
void motorTesti() {
  Serial.println(F("Sol ileri")); motorlar(60, 0);  bekle(1000); dur(); bekle(500);
  Serial.println(F("Sol geri"));  motorlar(-60, 0); bekle(1000); dur(); bekle(500);
  Serial.println(F("Sag ileri")); motorlar(0, 60);  bekle(1000); dur(); bekle(500);
  Serial.println(F("Sag geri"));  motorlar(0, -60); bekle(1000); dur();
}

// Harita, enkoder ve jiroskop olmadan yalnız kamerayla kutuya döner ve yaklaşır.
// Robot kutudan uzağa dönüyorsa sol/sağ motor yer değiştirmiş ya da kamera ters takılmıştır.
void kutuTakipTesti() {
  Serial.println(F("Takip basladi, durdurmak icin bir tusa basip gonderin"));
  unsigned long bas = millis(), sonYazi = 0, sonGorme = millis();
  hedefSecili = false;
  while (millis() - bas < 15000) {
    if (Serial.available() && Serial.read() > ' ') break;   // satır sonu karakteri durdurmasın
    kameraGuncelle();
    int sol = 0, sag = 0;
    bool var = enIyiKutuBul(hedef);
    if (var) {
      sonGorme = millis();
      if (hedef.w >= KUTU_YAKIN_GENISLIK) {
        fren();
        Serial.println(F("Kutuya ulasildi"));
        return;
      }
      int hata = hedef.x - KAMERA_ORTA_X;
      int taban = abs(hata) > 70 ? 0 : HIZ_YAVAS;
      int fark = constrain((int)(hata * KP_HIZALAMA), -40, 40);
      sol = taban + fark;
      sag = taban - fark;
    }
    if (var || millis() - sonGorme > 300) motorlar(sol, sag);
    if (millis() - sonYazi > 300) {
      sonYazi = millis();
      if (!var) Serial.println(F("kutu gorunmuyor"));
      else {
        Serial.print(F("kutu ")); Serial.print(hedef.x < KAMERA_ORTA_X ? F("SOLDA") : F("SAGDA"));
        Serial.print(F(" x=")); Serial.print(hedef.x);
        Serial.print(F(" w=")); Serial.print(hedef.w);
        Serial.print(F("  motor sol=")); Serial.print(sol);
        Serial.print(F(" sag=")); Serial.println(sag);
      }
    }
    bekle(20);
  }
  dur();
  Serial.println(F("Takip bitti"));
}

void odometriYazdir() {
  odometriGuncelle();
  Serial.print(F("x=")); Serial.print(odoX, 0);
  Serial.print(F(" mm  y=")); Serial.print(odoY, 0);
  Serial.print(F(" mm  yon=")); Serial.print(odoTeta * RAD_TO_DEG, 1);
  Serial.print(F(" der  yol=")); Serial.print(odoYol, 0);
  Serial.print(F(" mm  enk sol/sag=")); Serial.print(solSayac);
  Serial.print(F("/")); Serial.println(sagSayac);
}
