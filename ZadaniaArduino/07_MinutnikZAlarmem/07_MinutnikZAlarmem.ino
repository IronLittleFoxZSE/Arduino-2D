// Zadanie 7. Minutnik z alarmem
// Potencjometr ustawia 1–60 s. S1 startuje, S3 wraca do ustawiania.

#include "Przycisk.h"
#include "Wyswietlacz.h"

const byte POTENCJOMETR_PIN = A0;
const byte BRZECZYK_PIN = 3;
const unsigned long ALARM_MS = 500;

enum Stan { USTAWIANIE, ODLICZANIE, ALARM, KONIEC };
Stan stan = USTAWIANIE;

const byte PRZYCISK_START = 0;  // S1
const byte PRZYCISK_RESET = 1;  // S3

unsigned long startCzasu = 0;
unsigned long czasMinutnika = 0;
unsigned long startAlarmu = 0;

void setup() {
  uruchomPrzyciski();
  uruchomWyswietlacz();
  digitalWrite(BRZECZYK_PIN, HIGH);
  pinMode(BRZECZYK_PIN, OUTPUT);
}

void loop() {
  unsigned long teraz = millis();
  bool startKlik = kliknieto(PRZYCISK_START, teraz);
  bool resetKlik = kliknieto(PRZYCISK_RESET, teraz);

  if (resetKlik) {
    digitalWrite(BRZECZYK_PIN, HIGH);
    stan = USTAWIANIE;
  }

  switch (stan) {
    case USTAWIANIE: {
      int sekundy = map(analogRead(POTENCJOMETR_PIN), 0, 1023, 1, 60);
      ustawLiczbe(sekundy);
      if (startKlik && !resetKlik) {
        czasMinutnika = sekundy * 1000UL;
        startCzasu = teraz;
        stan = ODLICZANIE;
      }
      break;
    }

    case ODLICZANIE: {
      unsigned long uplynelo = teraz - startCzasu;
      if (uplynelo >= czasMinutnika) {
        ustawLiczbe(0);
        digitalWrite(BRZECZYK_PIN, LOW);
        startAlarmu = teraz;
        stan = ALARM;
      } else {
        // Zaokrąglenie w górę, aby zero pojawiło się po upływie czasu.
        ustawLiczbe((czasMinutnika - uplynelo + 999) / 1000);
      }
      break;
    }

    case ALARM:
      if (teraz - startAlarmu >= ALARM_MS) {
        digitalWrite(BRZECZYK_PIN, HIGH);
        stan = KONIEC;
      }
      break;

    case KONIEC:
      // S3 pozwala ustawić i uruchomić kolejne odliczanie.
      break;
  }

  odswiezWyswietlacz();
}
