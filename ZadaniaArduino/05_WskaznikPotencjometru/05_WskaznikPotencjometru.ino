// Zadanie 5. Wskaźnik położenia potencjometru
// Zmień progi dla wybranych diod i porównaj efekt.

const byte POTENCJOMETR_PIN = A0;
const byte PINY_LED[] = {13, 12, 11, 10};
const int PROGI[] = {205, 410, 615, 820};
const byte LICZBA_LED = sizeof(PINY_LED) / sizeof(PINY_LED[0]);

void setup() {
  for (byte pin : PINY_LED) {
    digitalWrite(pin, HIGH);
    pinMode(pin, OUTPUT);
  }
}

void loop() {
  int odczyt = analogRead(POTENCJOMETR_PIN);

  for (byte i = 0; i < LICZBA_LED; i++) {
    if (odczyt >= PROGI[i]) {
      digitalWrite(PINY_LED[i], LOW);
    } else {
      digitalWrite(PINY_LED[i], HIGH);
    }
  }
}
