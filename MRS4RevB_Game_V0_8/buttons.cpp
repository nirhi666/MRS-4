#include "buttons.h"
#include <avr/interrupt.h>
extern volatile byte userNumbers[100];
extern volatile byte userIndex;
extern volatile bool gameRunning;
extern volatile bool timeToCheckGameStatus;
static volatile byte pendingButtons = 0;
static volatile byte previousPortD;
static unsigned long lastPress[5] = { 0 };


void initButtonsAndButtonInterrupts() {
  for (byte pin = 2; pin <= 6; pin++) {
    pinMode(pin, INPUT_PULLUP);
  }

  previousPortD = PIND;

  PCMSK2 |= 0b01111100;
  PCIFR = (1 << PCIF2);
  PCICR |= (1 << PCIE2);
}
ISR(PCINT2_vect) {

  byte currentPortD = PIND;
  byte changed = previousPortD ^ currentPortD;
  previousPortD = currentPortD;
  byte pressed = changed & ~currentPortD;
  byte rising = changed & currentPortD;
  byte events = (pressed & 0x3C) | (rising & 0x40);
  unsigned long now = millis();

  for (byte pin = 2; pin <= 6; pin++) {
    if (events & (1 << pin)) {
      if (now - lastPress[pin - 2] >= 30) {
        if (!gameRunning || pin == 6) {
    pendingButtons |= (1 << pin);
}
        lastPress[pin - 2] = now;
        if (gameRunning && pin <= 5 && userIndex < 100) {
          userNumbers[userIndex] = pin - 2;
          userIndex++;
          timeToCheckGameStatus = true;
        }
      }
    }
  }
}
byte readButtonEvents() {
  noInterrupts();
  byte events = pendingButtons;
  pendingButtons = 0;
  interrupts();
  return events;
}