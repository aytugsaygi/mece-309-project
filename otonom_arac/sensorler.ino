// =====================================================================
//  SENSÖRLER: TCRT5000 çizgi (analog), HC-SR04 ultrasonik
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

// Uç boşta mı? Bağlı bir modül, içteki zayıf direnci (pull-up) yener. Boştaki uç ise 1023'e çıkar.
bool irBagliMi(uint8_t pin, int ham) {
  pinMode(pin, INPUT_PULLUP);
  delay(5);
  analogRead(pin);
  int v = analogRead(pin);
  pinMode(pin, INPUT);
  delay(5);
  return ham > 800 || v < 1000;          // ham > 800: çok koyu zemin, ayırt edilemez, bağlı say
}

// Açılışta robot düz zemin üzerindeyken zemin değerini ölç.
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
  if (!irBagliMi(PIN_IR_SOL, irZeminSol)) Serial.println(F("DIKKAT: SOL cizgi sensoru (A0) bagli degil"));
  if (!irBagliMi(PIN_IR_SAG, irZeminSag)) Serial.println(F("DIKKAT: SAG cizgi sensoru (A1) bagli degil"));
  if (irArkaVar && !irBagliMi(PIN_IR_ARKA, irZeminArka)) {
    irArkaVar = false;                   // boştaki uç rastgele "çizgi" der, robot geri gidemez
    Serial.println(F("Arka cizgi sensoru (A2) bagli degil, kullanilmayacak"));
  }
  Serial.print(F("Zemin IR sol/sag: "));
  Serial.print(irZeminSol);
  Serial.print(F(" / "));
  Serial.println(irZeminSag);
}

bool solCizgide() {
  int v = (analogRead(PIN_IR_SOL) + analogRead(PIN_IR_SOL)) / 2;
  return abs(v - irZeminSol) > IR_ESIK_FARK;
}

bool sagCizgide() {
  int v = (analogRead(PIN_IR_SAG) + analogRead(PIN_IR_SAG)) / 2;
  return abs(v - irZeminSag) > IR_ESIK_FARK;
}

// Geri giderken: arka sensör çizgide mi, arkada yakın bir şey var mı?
bool arkaKapaliMi() {
#if ARKA_SENSOR_VAR
  if (irArkaVar && !arkaCizgiYoksay) {
    int v = (analogRead(PIN_IR_ARKA) + analogRead(PIN_IR_ARKA)) / 2;
    if (abs(v - irZeminArka) > IR_ESIK_FARK) return true;
  }
  if (millis() - usArkaMs > 35) {
    usArkaMs = millis();
    usArkaCm = usOlc(PIN_US_ARKA_TRIG, PIN_US_ARKA_ECHO);
  }
  return usArkaCm > 2 && usArkaCm < ARKA_MESAFE_CM;
#else
  return false;
#endif
}

// Hangi sensörün gördüğünü kaçınma manevrası için saklar
bool cizgiVarMi() {
  sonCizgiSol = solCizgide();
  sonCizgiSag = sagCizgide();
  return sonCizgiSol || sonCizgiSag;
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

// Her çağrıda en fazla bir sensör ölçülür, sensörler sırayla ve 30 ms arayla
// tetiklenir; böylece birbirlerinin yankısını duymazlar ve döngü yavaşlamaz.
void usGuncelle() {
  if (millis() - usSonOlcumMs < 30) return;
  usSonOlcumMs = millis();
  if (usSiradakiSol) usSolCm = usOlc(PIN_US_SOL_TRIG, PIN_US_SOL_ECHO);
  else               usSagCm = usOlc(PIN_US_SAG_TRIG, PIN_US_SAG_ECHO);
  usSiradakiSol = !usSiradakiSol;
}

// Engel ya da duvar: ultrasonik yakın bir şey ölçtüyse veya kamera engel şeridini yolda gördüyse.
// Gördüğümüz, haritadaki engelse ve önümüzdeki yol ondan yeterince açıksa dur demez:
// yoksa planlı olarak yanından geçerken her seferinde geri çekilirdik.
bool engelVarMi() {
  usGuncelle();
  bool yolAcik = engelBiliniyor() &&
                 parcaEngel(odoX, odoY, odoX + 330 * cos(odoTeta), odoY + 330 * sin(odoTeta)) > engelPayi() * 0.6;
  return usEngelMi(usSolCm, 1, yolAcik) || usEngelMi(usSagCm, -1, yolAcik) ||
         (kameraEngelKullan && !yolAcik && kameraEngelYakin());
}

bool usEngelMi(int cm, int yan, bool yolAcik) {
  int alt = kutuTasiniyor ? TASIMA_KOR_CM : 2;
  int esik = !engelBiliniyor() ? ENGEL_MESAFE_CM : kutuTasiniyor ? ENGEL_HARITALI_DOLU_CM : ENGEL_HARITALI_CM;
  if (cm <= alt || cm >= esik) return false;
  if (!yolAcik || cm < ENGEL_ACIL_CM) return true;
  // Ölçülen nokta haritadaki engelin üstüne düşüyorsa yok say
  float x, y;
  usNoktasi(cm, yan, x, y);
  return noktaEngel(x, y) > 180;
}

// Ön ultrasoniğin (yan: +1 sol, -1 sağ) ölçtüğü noktanın sahadaki yeri
void usNoktasi(int cm, int yan, float &x, float &y) {
  float aci = odoTeta + yan * US_ACI_DERECE * DEG_TO_RAD;
  x = odoX + US_ONDE_MM * cos(odoTeta) - yan * US_YANDA_MM * sin(odoTeta) + cm * 10.0 * cos(aci);
  y = odoY + US_ONDE_MM * sin(odoTeta) + yan * US_YANDA_MM * cos(odoTeta) + cm * 10.0 * sin(aci);
}
