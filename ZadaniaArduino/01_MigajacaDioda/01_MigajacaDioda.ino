// Zadanie 1. Migająca dioda
// Zmień czas przerwy i sprawdź, jak wpływa na tempo migania.

const byte LED_PIN = 13;
const unsigned long PRZERWA_MS = 1000;

void setup() {
  digitalWrite(LED_PIN, HIGH);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_PIN, LOW);  // Na nakładce LOW zapala diodę.
  delay(PRZERWA_MS);
  digitalWrite(LED_PIN, HIGH);
  delay(PRZERWA_MS);
}
