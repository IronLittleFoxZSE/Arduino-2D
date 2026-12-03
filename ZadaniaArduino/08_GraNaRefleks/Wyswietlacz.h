#pragma once

#include <Arduino.h>

// Piny i maski pochodzą ze szkicu allFunctions.
const byte LATCH = 4;
const byte ZEGAR = 7;
const byte DANE = 8;
const byte MASKI_SEGMENTOW[] = {0xC0, 0xF9, 0xA4, 0xB0, 0x99, 0x92, 0x82, 0xF8, 0x80, 0x90};
const byte MASKI_POZYCJI[] = {0xF1, 0xF2, 0xF4, 0xF8};
const byte LICZBA_CYFR = 4;
const unsigned long ODSTEP_ODSWIEZENIA_US = 2000;

byte cyfry[LICZBA_CYFR] = {0, 0, 0, 0};
byte pozycjaCyfry = 0;
unsigned long ostatnieOdswiezenie = 0;

void wyslijDoWyswietlacza(byte segmenty, byte pozycja) {
  digitalWrite(LATCH, LOW);
  shiftOut(DANE, ZEGAR, MSBFIRST, segmenty);
  shiftOut(DANE, ZEGAR, MSBFIRST, pozycja);
  digitalWrite(LATCH, HIGH);
}

void uruchomWyswietlacz() {
  pinMode(LATCH, OUTPUT);
  pinMode(ZEGAR, OUTPUT);
  pinMode(DANE, OUTPUT);
  wyslijDoWyswietlacza(0xFF, 0xF0);  // Wygaszone segmenty i wszystkie pozycje.
  ostatnieOdswiezenie = micros();
}

// Obsługiwane liczby mieszczą się w zakresie 0–9999.
void ustawLiczbe(unsigned int liczba) {
  cyfry[0] = liczba / 1000;
  cyfry[1] = (liczba / 100) % 10;
  cyfry[2] = (liczba / 10) % 10;
  cyfry[3] = liczba % 10;
}

// Wywołuj w każdym obiegu loop(). Co 2 ms pokazuje kolejną cyfrę.
void odswiezWyswietlacz() {
  unsigned long teraz = micros();
  if (teraz - ostatnieOdswiezenie >= ODSTEP_ODSWIEZENIA_US) {
    ostatnieOdswiezenie = teraz;
    byte cyfra = cyfry[pozycjaCyfry];
    wyslijDoWyswietlacza(MASKI_SEGMENTOW[cyfra], MASKI_POZYCJI[pozycjaCyfry]);
    pozycjaCyfry = (pozycjaCyfry + 1) % LICZBA_CYFR;
  }
}
