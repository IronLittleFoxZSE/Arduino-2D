// Zadanie 4. Licznik kliknięć
// S1 dodaje 1, S2 odejmuje 1, a S3 zeruje wynik. Zakres to 0–4.

#include "Przycisk.h"

const byte PINY_LED[] = {13, 12, 11, 10};
const byte LICZBA_LED = sizeof(PINY_LED) / sizeof(PINY_LED[0]);

const byte PRZYCISK_DODAJ = 0;    // S1
const byte PRZYCISK_ODEJMIJ = 1;  // S2
const byte PRZYCISK_ZERUJ = 2;    // S3

byte wynik = 0;

void setup() {
  for (byte pin : PINY_LED) {
    digitalWrite(pin, HIGH);
    pinMode(pin, OUTPUT);
  }
  uruchomPrzyciski();
}

void loop() {
  unsigned long teraz = millis();
  bool dodajKlik = kliknieto(PRZYCISK_DODAJ, teraz);
  bool odejmijKlik = kliknieto(PRZYCISK_ODEJMIJ, teraz);
  bool zerujKlik = kliknieto(PRZYCISK_ZERUJ, teraz);

  if (zerujKlik) {
    wynik = 0;
  } else if (dodajKlik && wynik < LICZBA_LED) {
    wynik++;
  } else if (odejmijKlik && wynik > 0) {
    wynik--;
  }

  for (byte i = 0; i < LICZBA_LED; i++) {
    digitalWrite(PINY_LED[i], i < wynik ? LOW : HIGH);
  }
}
