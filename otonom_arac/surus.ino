// =====================================================================
//  SÜRÜŞ: L298N motorlar, enkoder, odometri, düz git / yerinde dön
//  Hızlar yüzde (-100..100). Açılar: sola (saat yönü tersi) dönüş +.
// =====================================================================

void motorBaslat() {
  pinMode(PIN_SOL_PWM, OUTPUT);
  pinMode(PIN_SOL_IN1, OUTPUT);
  pinMode(PIN_SOL_IN2, OUTPUT);
  pinMode(PIN_SAG_PWM, OUTPUT);
  pinMode(PIN_SAG_IN3, OUTPUT);
  pinMode(PIN_SAG_IN4, OUTPUT);
  motorYaz(PIN_SOL_PWM, PIN_SOL_IN1, PIN_SOL_IN2, 0, false);
  motorYaz(PIN_SAG_PWM, PIN_SAG_IN3, PIN_SAG_IN4, 0, false);
}

void enkoderBaslat() {
#if ENKODER_VAR
  pinMode(PIN_ENK_SOL, INPUT_PULLUP);
  pinMode(PIN_ENK_SAG, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PIN_ENK_SOL), solEnkoderISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(PIN_ENK_SAG), sagEnkoderISR, CHANGE);
#endif
  oncekiOdoMs = millis();
}

// Tek kanallı enkoder yönü bilemez; yönü son motor komutundan alıyoruz
void solEnkoderISR() {
  unsigned long t = micros();
  if (t - solSonKesme < ENK_DEBOUNCE_US) return;
  solSonKesme = t;
  solSayac += solYon;
}

void sagEnkoderISR() {
  unsigned long t = micros();
  if (t - sagSonKesme < ENK_DEBOUNCE_US) return;
  sagSonKesme = t;
  sagSayac += sagYon;
}

void motorYaz(uint8_t pinPwm, uint8_t pinA, uint8_t pinB, int hiz, bool ters) {
  hiz = constrain(hiz, -100, 100);
  if (ters) hiz = -hiz;
  if (hiz == 0) {
    digitalWrite(pinA, LOW);
    digitalWrite(pinB, LOW);
    analogWrite(pinPwm, 0);
    return;
  }
  int pwm = map(abs(hiz), 1, 100, PWM_MIN, PWM_MAX);
  digitalWrite(pinA, hiz > 0 ? HIGH : LOW);
  digitalWrite(pinB, hiz > 0 ? LOW : HIGH);
  analogWrite(pinPwm, pwm);
}

void motorlar(int sol, int sag) {
  hatIsle();            // telefondan "dur" geldiyse buradan geri dönülmez
  odometriGuncelle();   // önceki komutla gidilen yolu hesaba kat (enkodersiz mod için şart)
  sol = constrain(sol, -100, 100);
  sag = constrain(sag, -100, 100);
  if (sol != 0 || sag != 0) sonHareketMs = millis();
  solKomut = sol;
  sagKomut = sag;
  if (sol != 0) solYon = sol > 0 ? 1 : -1;
  if (sag != 0) sagYon = sag > 0 ? 1 : -1;
  motorYaz(PIN_SOL_PWM, PIN_SOL_IN1, PIN_SOL_IN2, sol, SOL_MOTOR_TERS);
  motorYaz(PIN_SAG_PWM, PIN_SAG_IN3, PIN_SAG_IN4, (int)(sag * SAG_TRIM), SAG_MOTOR_TERS);
}

void dur() {
  motorlar(0, 0);
}

// delay() yerine: beklerken jiroskop ve enkoder okunmaya devam eder
void bekle(unsigned long ms) {
  unsigned long bas = millis();
  while (millis() - bas < ms) {
    hatIsle();
    odometriGuncelle();
    delay(2);
  }
}

// Aktif fren: iki uç da HIGH -> motor kısa devre frenler. Daha az kayma, daha doğru mesafe.
void fren() {
  odometriGuncelle();
  solKomut = 0;
  sagKomut = 0;
  digitalWrite(PIN_SOL_IN1, HIGH);
  digitalWrite(PIN_SOL_IN2, HIGH);
  digitalWrite(PIN_SAG_IN3, HIGH);
  digitalWrite(PIN_SAG_IN4, HIGH);
  analogWrite(PIN_SOL_PWM, 255);
  analogWrite(PIN_SAG_PWM, 255);
  bekle(60);
  dur();
  bekle(40);            // frenleme sırasında dönen tekeri de say
}

float aciNormalize(float a) {
  while (a > PI) a -= TWO_PI;
  while (a < -PI) a += TWO_PI;
  return a;
}

// Enkodersiz: komuttan tekerin hızı (mm/s). Teker hızı PWM ile artar, küçük PWM'de motor dönmez.
float hizTahmini(int komut) {
  if (komut == 0) return 0;
  const float bosluk = PWM_MIN * 0.6;
  float pwm = map(abs(komut), 1, 100, PWM_MIN, PWM_MAX);
  float v = TAM_HIZ_MM_S * (pwm - bosluk) / (PWM_MAX - bosluk);
  return komut > 0 ? v : -v;
}

// Enkoder ayarda açık ama sayım gelmiyorsa (takılı değil, kablosu çıkmış) süre tahminine geç.
// Yoksa don() ve git() hedefe hiç varamaz, robot zaman aşımına kadar dönüp durur.
void enkoderDenetle(long fSol, long fSag, unsigned long gecenMs) {
  if (fSol != 0) enkSolCalisti = true;
  if (fSag != 0) enkSagCalisti = true;
  if (enkSolCalisti && enkSagCalisti) return;
  if (abs(solKomut) < HIZ_INCE || abs(sagKomut) < HIZ_INCE) return;
  enkBosMs += min(gecenMs, 50UL);
  if (enkBosMs > 400) {
    enkoderYok = true;
    Serial.println(F("DIKKAT: enkoder sayim vermiyor, mesafe sureden tahmin edilecek"));
  }
}

// Odometri: mesafe enkoderden (yoksa süreden), dönüş jiroskoptan (yoksa tekerlerden)
void odometriGuncelle() {
  float dSol = 0, dSag = 0;
  unsigned long simdi = millis();
  unsigned long gecen = simdi - oncekiOdoMs;
  oncekiOdoMs = simdi;
#if ENKODER_VAR
  noInterrupts();
  long s = solSayac;
  long g = sagSayac;
  interrupts();
  if (!enkoderYok) {
    enkoderDenetle(s - oncekiSol, g - oncekiSag, gecen);
    dSol = (s - oncekiSol) * MM_PER_SAYIM;
    dSag = (g - oncekiSag) * MM_PER_SAYIM;
  }
  oncekiSol = s;
  oncekiSag = g;
#endif
  if (enkoderYok) {
    dSol = hizTahmini(solKomut) * gecen / 1000.0;
    dSag = hizTahmini(sagKomut) * gecen / 1000.0;
  }
  float ds = (dSol + dSag) / 2.0;
  float dTeta = (dSag - dSol) / TEKER_ARASI_MM;

  float jiroTeta;
  if (jiroFark(jiroTeta)) {
    // Robot duruyorsa jiroskop kaymasını (2 derece/s altı) açıya ekleme. Elle çevrilirse say.
    bool duruyor = solKomut == 0 && sagKomut == 0 && millis() - sonHareketMs > 500 && fabs(jiroSonHiz) < 0.035;
    dTeta = duruyor ? 0 : jiroTeta;
  }

  odoX += ds * cos(odoTeta + dTeta / 2.0);
  odoY += ds * sin(odoTeta + dTeta / 2.0);
  odoTeta = aciNormalize(odoTeta + dTeta);
  odoYol += ds;
  odoDonus += dTeta;
}

// Düz git. mm > 0 ileri, mm < 0 geri.
// cizgiKontrol / engelKontrol: ileri giderken çizgi veya engel görürse durur.
HareketSonuc git(int mm, int hiz, bool cizgiKontrol, bool engelKontrol) {
  odometriGuncelle();
  float basYol = odoYol;
  float hedefTeta = odoTeta;
  int yon = mm >= 0 ? 1 : -1;
  float beklenenSn = abs(mm) / (TAM_HIZ_MM_S * hiz / 100.0);
  unsigned long zamanAsimi = 1000UL + (unsigned long)(beklenenSn * 2500.0);
  unsigned long bas = millis();
  HareketSonuc sonuc = TAMAM;

  while (fabs(odoYol - basYol) < abs(mm)) {
    if (millis() - bas > zamanAsimi) break;
    if (yon < 0 && arkaKapaliMi()) break;       // arkada çizgi ya da engel var, dur
    if (cizgiKontrol && yon > 0 && cizgiVarMi()) { sonuc = CIZGI; break; }
    // Kameraya 100 ms'de bir bak ki engel şeridi de kontrol edilsin
    if (engelKontrol && yon > 0 && millis() - sonKameraMs > 100) kameraGuncelle();
    if (engelKontrol && yon > 0 && engelVarMi()) { sonuc = ENGEL; break; }
    float hata = aciNormalize(hedefTeta - odoTeta);   // + ise sola düzeltmeli
    int duz = constrain((int)(hata * KP_DUZ), -30, 30);
    motorlar(yon * hiz - duz, yon * hiz + duz);
    bekle(5);
  }
  fren();
  return sonuc;
}

// Yerinde dön. derece > 0 sola, < 0 sağa.
void don(float derece, int hiz) {
  if (fabs(derece) < 2) return;
  if (fabs(derece) > 15) donmekIcinUzaklas();
  odometriGuncelle();
  float basDonus = odoDonus;
  float hedefAci = fabs(derece) * DEG_TO_RAD;
  int yon = derece > 0 ? 1 : -1;
  float beklenenSn = (hedefAci * TEKER_ARASI_MM / 2.0) / (TAM_HIZ_MM_S * hiz / 100.0);
  unsigned long zamanAsimi = 1000UL + (unsigned long)(beklenenSn * 2500.0);
  unsigned long bas = millis();

  while (millis() - bas < zamanAsimi) {
    float donulen = (odoDonus - basDonus) * yon;
    if (donulen >= hedefAci - donPay) break;
    // Son 20 derecede yavaşla, hedefi aşmasın
    int h = (hedefAci - donulen < 0.35) ? max(HIZ_INCE, hiz / 2) : hiz;
    motorlar(-yon * h, yon * h);
    bekle(3);
  }
  fren();
  // Fren sırasında ne kadar kaydığını öğren, bir dahaki dönüşte o kadar erken dur
  if (hedefAci > 0.35) {
    float tasma = (odoDonus - basDonus) * yon - hedefAci;
    donPay = constrain(donPay + 0.3 * constrain(tasma, -0.1, 0.1), 0.0, 0.15);
  }
}

// Mutlak yöne dön (odometri yönüne göre). Fren kaymasını ikinci bir küçük dönüşle düzeltir.
void yoneDon(float hedefTeta, int hiz) {
  for (int i = 0; i < 2; i++) {
    odometriGuncelle();
    don(aciNormalize(hedefTeta - odoTeta) * RAD_TO_DEG, i == 0 ? hiz : HIZ_INCE);
  }
}
