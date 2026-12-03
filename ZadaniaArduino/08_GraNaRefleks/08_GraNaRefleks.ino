// Zadanie 8. Gra na refleks
// S1 zaczyna rundę, S2 mierzy reakcję, S3 zeruje grę.
// 9999 oznacza falstart, a 9998 upływ limitu 5 s na reakcję.

#include "Przycisk.h"
#include "Wyswietlacz.h"

const byte SYGNAL_LED = 13;
const unsigned long LIMIT_REAKCJI_MS = 5000;

enum Stan { GOTOWA, OCZEKIWANIE, POMIAR, WYNIK };
Stan stan = GOTOWA;

const byte PRZYCISK_START = 0;    // S1
const byte PRZYCISK_REAKCJA = 1;  // S2
const byte PRZYCISK_RESET = 2;    // S3

unsigned long startCzekania = 0;
unsigned long czasCzekania = 0;
unsigned long startPomiaru = 0;

void zakonczRunde(unsigned int wynik) {
  digitalWrite(SYGNAL_LED, HIGH);
  ustawLiczbe(wynik);
  stan = WYNIK;
}

void setup() {
  digitalWrite(SYGNAL_LED, HIGH);
  pinMode(SYGNAL_LED, OUTPUT);
  uruchomPrzyciski();
  uruchomWyswietlacz();
}

void loop() {
  unsigned long teraz = millis();
  bool startKlik = kliknieto(PRZYCISK_START, teraz);
  bool reakcjaKlik = kliknieto(PRZYCISK_REAKCJA, teraz);
  bool resetKlik = kliknieto(PRZYCISK_RESET, teraz);

  if (resetKlik) {
    digitalWrite(SYGNAL_LED, HIGH);
    ustawLiczbe(0);
    stan = GOTOWA;
  } else if (startKlik && (stan == GOTOWA || stan == WYNIK)) {
    if (stabilnieWcisniety[PRZYCISK_REAKCJA]) {
      zakonczRunde(9999);
    } else {
      // Moment naciśnięcia S1 zmienia ziarno generatora.
      randomSeed(micros() | 1UL);
      czasCzekania = random(1000L, 4001L);
      startCzekania = teraz;
      ustawLiczbe(0);
      stan = OCZEKIWANIE;
    }
  } else if (stan == OCZEKIWANIE) {
    if (reakcjaKlik) {
      zakonczRunde(9999);
    } else if (teraz - startCzekania >= czasCzekania && !odczytajWcisniecie(PRZYCISK_REAKCJA)) {
      // Gdy S2 jest właśnie naciskany, poczekaj na rozstrzygnięcie drgań styków.
      digitalWrite(SYGNAL_LED, LOW);
      startPomiaru = millis();
      stan = POMIAR;
    }
  } else if (stan == POMIAR) {
    // Po potwierdzeniu kliknięcia użyj czasu początku stabilnego naciśnięcia.
    unsigned long czasReakcji = czasZmianyOdczytu[PRZYCISK_REAKCJA] - startPomiaru;
    if (reakcjaKlik && czasReakcji < LIMIT_REAKCJI_MS) {
      zakonczRunde(czasReakcji);
    } else if (teraz - startPomiaru >= LIMIT_REAKCJI_MS + DRGANIA_MS) {
      // Zostaw czas na potwierdzenie kliknięcia tuż przed upływem limitu.
      zakonczRunde(9998);
    }
  }

  odswiezWyswietlacz();
}
