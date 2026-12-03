// Zadanie 3. Przycisk i dzwonek
// S1 zapala LED1, S2 uruchamia brzęczyk, a S3 włącza oba.

const byte S1 = A1;
const byte S2 = A2;
const byte S3 = A3;
const byte LED_PIN = 13;
const byte BRZECZYK_PIN = 3;

void setup() {
  digitalWrite(LED_PIN, HIGH);
  digitalWrite(BRZECZYK_PIN, HIGH);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BRZECZYK_PIN, OUTPUT);
  pinMode(S1, INPUT_PULLUP);
  pinMode(S2, INPUT_PULLUP);
  pinMode(S3, INPUT_PULLUP);
}

void loop() {
  bool s1Wcisniety = digitalRead(S1) == LOW;
  bool s2Wcisniety = digitalRead(S2) == LOW;
  bool s3Wcisniety = digitalRead(S3) == LOW;

  if (s1Wcisniety || s3Wcisniety) {
    digitalWrite(LED_PIN, LOW);
  } else {
    digitalWrite(LED_PIN, HIGH);
  }

  if (s2Wcisniety || s3Wcisniety) {
    digitalWrite(BRZECZYK_PIN, LOW);
  } else {
    digitalWrite(BRZECZYK_PIN, HIGH);
  }
}
