// Dwa krótkie błyski, potem dłuższa przerwa.
const byte LED1 = 13;

void setup() {
  digitalWrite(LED1, HIGH);
  pinMode(LED1, OUTPUT);
}

void loop() {
  digitalWrite(LED1, LOW);
  delay(150);
  digitalWrite(LED1, HIGH);
  delay(150);

  digitalWrite(LED1, LOW);
  delay(150);
  digitalWrite(LED1, HIGH);
  delay(1000);
}
