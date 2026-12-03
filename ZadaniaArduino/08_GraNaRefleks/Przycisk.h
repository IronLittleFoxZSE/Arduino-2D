#pragma once

#include <Arduino.h>

const byte PINY_PRZYCISKOW[] = {A1, A2, A3};
const byte LICZBA_PRZYCISKOW = sizeof(PINY_PRZYCISKOW) / sizeof(PINY_PRZYCISKOW[0]);
const unsigned long DRGANIA_MS = 25;

// Ten sam indeks w każdej tablicy odpowiada temu samemu przyciskowi.
bool ostatniOdczyt[LICZBA_PRZYCISKOW];
bool stabilnieWcisniety[LICZBA_PRZYCISKOW];
unsigned long czasZmianyOdczytu[LICZBA_PRZYCISKOW];

bool odczytajWcisniecie(byte przycisk) {
  return digitalRead(PINY_PRZYCISKOW[przycisk]) == LOW;
}

void uruchomPrzyciski() {
  for (byte przycisk = 0; przycisk < LICZBA_PRZYCISKOW; przycisk++) {
    pinMode(PINY_PRZYCISKOW[przycisk], INPUT_PULLUP);
    ostatniOdczyt[przycisk] = odczytajWcisniecie(przycisk);
    stabilnieWcisniety[przycisk] = ostatniOdczyt[przycisk];
    czasZmianyOdczytu[przycisk] = millis();
  }
}

// Zwraca true raz na naciśnięcie, po 25 ms stabilnego odczytu.
bool kliknieto(byte przycisk, unsigned long teraz) {
  bool odczyt = odczytajWcisniecie(przycisk);
  if (odczyt != ostatniOdczyt[przycisk]) {
    ostatniOdczyt[przycisk] = odczyt;
    czasZmianyOdczytu[przycisk] = teraz;
  }

  if (odczyt != stabilnieWcisniety[przycisk] && teraz - czasZmianyOdczytu[przycisk] >= DRGANIA_MS) {
    stabilnieWcisniety[przycisk] = odczyt;
    return odczyt;
  }
  return false;
}
