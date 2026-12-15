#ifndef SPEDENSPELIT_H
#define SPEDENSPELIT_H

#include <Arduino.h>
#include <avr/io.h>
#include <avr/interrupt.h>

void initializeTimer();
void initializeGame();
void checkGame(byte lastButtonPress);
void startTheGame();
void stopTheGame();

#endif
