// =====================================================================
//  FORKLIFT: MG996R servo ve "kutu oturdu" anahtarı
//  MG996R anlık 2 A'ye kadar akım çeker: Arduino'nun 5V pininden değil,
//  voltaj düşürücüden besleyin, GND ortak.
//  Anahtar (isteğe bağlı): bir ucu D4, öbür ucu GND. Kutu çatala tam oturunca basılmalı.
// =====================================================================

void catalBaslat() {
  pinMode(PIN_CATAL_ANAHTAR, INPUT_PULLUP);
  catal.write(catalAci);       // attach'ten önce yaz: servo açılışta ortaya sıçramasın
  catal.attach(PIN_SERVO);
  delay(300);
}

// Servoyu derece derece hareket ettir: kutu sarsılmaz, akım darbesi azalır
void catalGit(int hedefAci) {
  hedefAci = constrain(hedefAci, 0, 180);
  while (catalAci != hedefAci) {
    catalAci += (hedefAci > catalAci) ? 1 : -1;
    catal.write(catalAci);
    bekle(FORK_ADIM_MS);
  }
}

void catalIndir()  { catalGit(AYAR(CATAL_ALT_ACI)); }
void catalKaldir() { catalGit(AYAR(CATAL_UST_ACI)); }

bool anahtarBasili() {
  return digitalRead(PIN_CATAL_ANAHTAR) == LOW;
}

void ledAyarla() {
  digitalWrite(PIN_LED, tasinanKutu ? HIGH : LOW);
}
