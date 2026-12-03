// Zadanie 2. Wędrujące światło
// Sprawdź, co się zmieni po przestawieniu pinów w tablicy.

const byte PINY_LED[] = {13, 12, 11, 10};
const int LICZBA_LED = sizeof(PINY_LED) / sizeof(PINY_LED[0]);
const unsigned long KROK_MS = 180;

void pokazDiode(int pozycja) {
  for (int i = 0; i < LICZBA_LED; i++) {
    digitalWrite(PINY_LED[i], i == pozycja ? LOW : HIGH);
  }
  delay(KROK_MS);
}

void setup() {
  for (int i = 0; i < LICZBA_LED; i++) {
    digitalWrite(PINY_LED[i], HIGH);
    pinMode(PINY_LED[i], OUTPUT);
  }
}

void loop() {
  for (int i = 0; i < LICZBA_LED; i++) {
    pokazDiode(i);
  }

  // Skrajne diody zapalają się raz przy każdej zmianie kierunku.
  for (int i = LICZBA_LED - 2; i > 0; i--) {
    pokazDiode(i);
  }
}
