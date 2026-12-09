#include "display.h"
#include "buttons.h"
#include "leds.h"
#include "SpedenSpelit.h"

// Use these 2 volatile variables for communicating between
// loop() function and interrupt handlers
volatile int buttonNumber = -1;           // for buttons interrupt handler
volatile bool newTimerInterrupt = false;  // for timer interrupt handler

const byte MAX_SCORE = 99;

byte randomNumbers[MAX_SCORE];
byte generatedCount = 0;
byte score = 0;

bool gameRunning = false;


void setup() {
  initializeLeds();
  initializeDisplay();
  initButtonsAndButtonInterrupts();

  showResult(0);
}


void loop() {
  // Read interrupt variables safely
  noInterrupts();

  int pressedButton = buttonNumber;
  buttonNumber = -1;

  bool timerEvent = newTimerInterrupt;
  newTimerInterrupt = false;

  interrupts();

  // Handle START button
  if (pressedButton == 4) {
    startTheGame();
    return;
  }

  // Handle game buttons
  if (pressedButton >= 0 && pressedButton < 4) {
    checkGame(pressedButton);
  }

  // Generate next random LED
  if (timerEvent && gameRunning) {
    if (generatedCount < MAX_SCORE) {
      byte newNumber = random(0, 4);

      // Avoid two identical LEDs in a row
      if (generatedCount > 0) {
        while (newNumber == randomNumbers[generatedCount - 1]) {
          newNumber = random(0, 4);
        }
      }

      randomNumbers[generatedCount] = newNumber;
      generatedCount++;

      clearAllLeds();
      setLed(newNumber);
    }
  }
}


void initializeTimer(void) {
  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1 = 0;

  OCR1A = 15624;

  TCCR1B |= (1 << WGM12);

  TIMSK1 &= ~(1 << OCIE1A);
}
volatile byte timerInterruptCount = 0;

ISR(TIMER1_COMPA_vect) {
  newTimerInterrupt = true;

  timerInterruptCount++;

  if (timerInterruptCount >= 10) {
    timerInterruptCount = 0;

    OCR1A = max(3124, (int)(OCR1A * 0.9));
  }
}


void checkGame(byte nbrOfButtonPush) {
  if (!gameRunning) {
    return;
  }

  if (score < generatedCount && score < MAX_SCORE && nbrOfButtonPush == randomNumbers[score]) {
    score++;
    showResult(score);

    if (score < MAX_SCORE) {
      return;
    }
  }

  // Stop the game
  gameRunning = false;

  noInterrupts();

  TIMSK1 &= ~(1 << OCIE1A);
  TCCR1B &= ~((1 << CS12) | (1 << CS11) | (1 << CS10));
  newTimerInterrupt = false;

  interrupts();

  clearAllLeds();
}


void initializeGame() {
  noInterrupts();

  TIMSK1 &= ~(1 << OCIE1A);

  buttonNumber = -1;
  newTimerInterrupt = false;
  timerInterruptCount = 0;

  interrupts();

  generatedCount = 0;
  score = 0;
  gameRunning = false;

  for (byte i = 0; i < MAX_SCORE; i++) {
    randomNumbers[i] = 0;
  }

  clearAllLeds();
  showResult(0);
}

void startTheGame() {
  initializeGame();
  initializeTimer();

  gameRunning = true;

  noInterrupts();

  TCNT1 = 0;
  TIFR1 = (1 << OCF1A);

  TIMSK1 |= (1 << OCIE1A);

  TCCR1B |= (1 << CS12) | (1 << CS10);

  interrupts();
}
