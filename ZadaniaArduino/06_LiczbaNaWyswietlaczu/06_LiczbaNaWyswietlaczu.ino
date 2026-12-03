// Zadanie 6. Liczba na wyświetlaczu
// Odczyt potencjometru z A0 pojawia się na czterech cyfrach.

#include "Wyswietlacz.h"

const byte POTENCJOMETR_PIN = A0;

void setup() {
  uruchomWyswietlacz();
}

void loop() {
  int odczyt = analogRead(POTENCJOMETR_PIN);
  ustawLiczbe(odczyt);
  odswiezWyswietlacz();
}
