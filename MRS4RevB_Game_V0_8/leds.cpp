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

void show1() {
  for (byte number = 0; number < 16; number++) {

    for (byte i = 0; i < 4; i++) {
      digitalWrite(leds[i], bitRead(number, i));
    }
    Serial.print("BINARY: ");
    Serial.println(number);
    delay(500);
  }

  clearAllLeds();
}
void show2() {
  int speed = 400;

  for (byte round = 0; round < 5; round++) {
    clearAllLeds();

    for (byte i = 0; i < 4; i++) {
      digitalWrite(leds[i], HIGH);
      Serial.print("LEDS: ");
      Serial.println((1 << (i + 1)) - 1);
      delay(speed);
    }

    speed = max(50, speed - 70);
  }

  clearAllLeds();
}
