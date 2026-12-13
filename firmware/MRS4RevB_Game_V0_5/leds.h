#ifndef LEDS_H
#define LEDS_H

#include <Arduino.h>

void initializeLeds();
void setLed(byte ledNumber);
void clearAllLeds();
void setAllLeds();
void show1();
void show2();

#endif