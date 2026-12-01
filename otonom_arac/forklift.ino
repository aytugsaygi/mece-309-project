// =====================================================================
//  FORKLIFT: MG996R servo
//  MG996R anlık 2 A'ye kadar akım çeker. Arduino'nun 5V pininden
//  BESLEMEYİN; XL4015 voltaj düşürücüden besleyin, GND ortak.
// =====================================================================

void catalBaslat() {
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

void catalIndir()  { catalGit(FORK_ALT_DERECE); }
void catalKaldir() { catalGit(FORK_UST_DERECE); }
