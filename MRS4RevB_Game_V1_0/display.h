#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>

void initializeDisplay();
void showMode(byte mode);
void showScore(int score);
void showResult(byte result);

#endif
