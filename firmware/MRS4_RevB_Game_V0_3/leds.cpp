#include "leds.h"

const byte leds[] = { A2, A3, A4, A5 };

void initializeLeds() {
  for (byte i = 0; i < 4; i++) {
    pinMode(leds[i], OUTPUT);
    digitalWrite(leds[i], LOW);
  }
}

void setAllLeds() {
  for (byte i = 0; i < 4; i++) {
    digitalWrite(leds[i], HIGH);
  }
}
void clearAllLeds() {
  for (byte i = 0; i < 4; i++) {
    digitalWrite(leds[i], LOW);
  }
}
void setLed(byte ledNumber) {
    clearAllLeds();

    if (ledNumber < 4) {
        digitalWrite(leds[ledNumber], HIGH);
    }
}