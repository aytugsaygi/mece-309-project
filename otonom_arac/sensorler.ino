// =====================================================================
//  SENSÖRLER: TCRT5000 çizgi (analog), HC-SR04 ultrasonik, engel kontrolü
// =====================================================================

void sensorBaslat() {
  pinMode(PIN_US_SOL_TRIG, OUTPUT);
  pinMode(PIN_US_SOL_ECHO, INPUT);
  pinMode(PIN_US_SAG_TRIG, OUTPUT);
  pinMode(PIN_US_SAG_ECHO, INPUT);
  pinMode(PIN_US_ARKA_TRIG, OUTPUT);
  pinMode(PIN_US_ARKA_ECHO, INPUT);
  digitalWrite(PIN_US_SOL_TRIG, LOW);
  digitalWrite(PIN_US_SAG_TRIG, LOW);
  digitalWrite(PIN_US_ARKA_TRIG, LOW);
}

// Uç boşta mı? Bağlı bir modül içteki zayıf direnci (pull-up) yener; boştaki uç 1023'e çıkar.
bool irBagliMi(uint8_t pin, int ham) {
  pinMode(pin, INPUT_PULLUP);
  delay(5);
  analogRead(pin);
  int v = analogRead(pin);
  pinMode(pin, INPUT);
  delay(5);
  return ham > 800 || v < 1000;          // ham > 800: çok koyu zemin, ayırt edilemez, bağlı say
}

// Açılışta robot düz zemindeyken (bandın üstünde değil!) zemin değerini ölç
void irKalibre() {
  long s = 0, g = 0, a = 0;
  for (int i = 0; i < 50; i++) {
    s += analogRead(PIN_IR_SOL);
    g += analogRead(PIN_IR_SAG);
    a += analogRead(PIN_IR_ARKA);
    delay(5);
  }
  irZeminSol = s / 50;
  irZeminSag = g / 50;
  irZeminArka = a / 50;
  if (!irBagliMi(PIN_IR_SOL, irZeminSol)) gunluk(F("DIKKAT: sol cizgi sensoru (A0) bagli degil"));
  if (!irBagliMi(PIN_IR_SAG, irZeminSag)) gunluk(F("DIKKAT: sag cizgi sensoru (A1) bagli degil"));
  if (!irBagliMi(PIN_IR_ARKA, irZeminArka)) {
    irArkaVar = false;                   // boştaki uç rastgele "bant" der, robot geri gidemez
    gunluk(F("Arka cizgi sensoru (A2) bagli degil"));
  }
}

bool solCizgide() {
  int v = (analogRead(PIN_IR_SOL) + analogRead(PIN_IR_SOL)) / 2;
  return abs(v - irZeminSol) > AYAR(CIZGI_ESIGI);
}

bool sagCizgide() {
  int v = (analogRead(PIN_IR_SAG) + analogRead(PIN_IR_SAG)) / 2;
  return abs(v - irZeminSag) > AYAR(CIZGI_ESIGI);
}

// Hangi sensörün gördüğünü kaçma manevrası için saklar
bool cizgiVarMi() {
  sonCizgiSol = solCizgide();
  sonCizgiSag = sagCizgide();
  return sonCizgiSol || sonCizgiSag;
}

// Geri giderken: arka sensör bantta mı, arkada yakın bir şey var mı?
bool arkaKapaliMi() {
  if (irArkaVar && !arkaCizgiYoksay) {
    int v = (analogRead(PIN_IR_ARKA) + analogRead(PIN_IR_ARKA)) / 2;
    if (abs(v - irZeminArka) > AYAR(CIZGI_ESIGI)) return true;
  }
  if (millis() - usArkaMs > 35) {
    usArkaMs = millis();
    usArkaCm = usOlc(PIN_US_ARKA_TRIG, PIN_US_ARKA_ECHO);
  }
  return !arkaCizgiYoksay && usArkaCm > 2 && usArkaCm < ARKA_MESAFE_CM;
}

int usOlc(uint8_t trig, uint8_t echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  unsigned long sure = pulseIn(echo, HIGH, US_ZAMAN_ASIMI_US);
  if (sure == 0) return 999;    // menzilde bir şey yok
  return sure / 58;
}

// Her çağrıda en fazla bir ön sensör ölçülür, 30 ms arayla sırayla: birbirlerinin yankısını duymazlar
void usGuncelle() {
  if (millis() - usSonOlcumMs < 30) return;
  usSonOlcumMs = millis();
  if (usSiradakiSol) { usSolCm = usOlc(PIN_US_SOL_TRIG, PIN_US_SOL_ECHO); usSolMs = millis(); }
  else               { usSagCm = usOlc(PIN_US_SAG_TRIG, PIN_US_SAG_ECHO); usSagMs = millis(); }
  usSiradakiSol = !usSiradakiSol;
}

// Önümüzde engel var mı: ön ultrasoniklerden biri yakın ölçtü ya da kamera engeli (veya kolonu) yakında, yolda görüyor
bool onumdeEngelVar() {
  return onumdeEngel(true);
}

// usKullan = false: yalnız kamera (kutuya yaklaşırken ultrasonik kutunun kendisini görür)
bool onumdeEngel(bool usKullan) {
  usGuncelle();
  int alt = tasinanKutu ? 14 : 2;        // kutu taşırken çok yakın yankı kutunun kendisi
  int sinir = AYAR(ENGEL_MESAFESI);
  bool solTaze = millis() - usSolMs < 120, sagTaze = millis() - usSagMs < 120;   // dönmeden önceki ölçüm sayılmaz
  if (usKullan && ((solTaze && usSolCm > alt && usSolCm < sinir) || (sagTaze && usSagCm > alt && usSagCm < sinir))) return true;
  if (millis() - sonKameraMs > 300) return false;
  for (uint8_t i = 0; i < nesneSayisi; i++) {
    const Nesne &n = nesneler[i];
    bool engel = n.id == AYAR(ID_ENGEL);
    bool kolon = n.id == AYAR(ID_KOLON);
    if (!engel && !kolon) continue;
    if (abs(n.x - KAMERA_ORTA_X) > 110) continue;                  // yolumuzda değil
    if (AYAR(KAMERA_MODU) == 1) {                                  // renk: engelin alt kenarı görüntünün altına yakınsa yakın
      if (engel && n.y + n.h / 2 > 190) return true;
      continue;
    }
    if (dikeyMesafe(n, engel ? ETIKET_ENGEL_MM : ETIKET_KOLON_MM) < 450) return true;
  }
  return false;
}
