// ==================================================
// MRS-4 Rev. B - Modular Reaction System
// Firmware Version: 1.0
// Release Date: 15.12.2026
//
// Alvajarvi Engineering / R&D
// Developer: Marko Korpikoski
//
// OAMK - IN00FA70
// Embedded Systems & Product Development
// ==================================================

#include "display.h"
#include "SpedenSpelit.h"
#include "leds.h"
#include "buttons.h"




const byte buttons[] = { 2, 3, 4, 5 };

const char* colors[] = {
  "Punainen",
  "Keltainen",
  "Vihrea",
  "Sininen"
};

bool lastState[] = { HIGH, HIGH, HIGH, HIGH };

int counter = 0;

volatile bool gameRunning = false;
volatile bool timeToCheckGameStatus = false;
unsigned long gameEndedAt = 0;
unsigned long finalLedAt = 0;
byte mode = 1;

volatile byte randomNumbers[100];
volatile byte userNumbers[100];
volatile byte randomIndex = 0;
volatile byte userIndex = 0;
byte checkedIndex = 0;
byte displayedIndex = 0;

volatile bool newTimerInterrupt = false;
volatile uint16_t timerCompareValue = 15624;

const byte startButton = 6;
bool lastStartState = LOW;

ISR(TIMER1_COMPA_vect) {
  if (gameRunning && randomIndex < 100) {
    
    randomIndex++;

    if (randomIndex % 10 == 0 && randomIndex < 100) {
      timerCompareValue = ((timerCompareValue + 1UL) * 5 / 6) - 1;
      OCR1A = timerCompareValue;
    }
    if (randomIndex == 100) {
      TIMSK1 &= ~(1 << OCIE1A);
    }
    newTimerInterrupt = true;
  }
}

void setup() {

  Serial.begin(9600);
  initializeLeds();
  initButtonsAndButtonInterrupts();

  initializeDisplay();
  showMode(mode);

  for (int i = 0; i < 4; i++) {
  }


  lastStartState = digitalRead(startButton);


  for (int i = 0; i < 4; i++) {
    setLed(i);
    delay(100);
    clearAllLeds();
  }
  setAllLeds();

  delay(200);

  clearAllLeds();

  initializeTimer();


  Serial.println("MRS-4 SYSTEM READY");
  Serial.println("MODE: 1");
}







void loop() {

  byte buttonEvents = readButtonEvents();

  if (buttonEvents != 0) {
    Serial.print("IRQ: ");
    Serial.println(buttonEvents, HEX);
  }

  if (gameRunning && displayedIndex < randomIndex) {
    newTimerInterrupt = false;
    randomNumbers[displayedIndex] = random(0, 4);
    byte nextLed = randomNumbers[displayedIndex];


    clearAllLeds();
    delay(100);
    setLed(nextLed);

    Serial.print(displayedIndex);
    Serial.print(" : ");
    Serial.println(nextLed);
    displayedIndex++;

    if (displayedIndex == 100) {
        finalLedAt = millis();
    }
  }


  if (buttonEvents & (1 << 6)) {
    if (mode == 2 || mode == 3) {

      if (mode == 2) {
        show1();
        Serial.println("SHOW: 2");
      } else {
        show2(5);
        Serial.println("SHOW: 3");
      }

      mode = 1;
      showMode(mode);
      Serial.println("MODE: 1");
      readButtonEvents();
      return;
    }
    startTheGame();
  }




  if (timeToCheckGameStatus) {
    timeToCheckGameStatus = false;
    while (gameRunning && checkedIndex < userIndex) {
        checkGame(userNumbers[checkedIndex]);
    }
  }
  if (gameRunning && displayedIndex == 100 &&
      millis() - finalLedAt >= 1000UL) {
    Serial.println("TIMEOUT");
    stopTheGame();
  }

  if (!gameRunning && millis() - gameEndedAt >= 500) {
    for (byte i = 0; i < 4; i++) {
      if (buttonEvents & (1 << (i + 2))) {
        mode = (i == 2) ? 1 : (i == 3) ? 3
                                       : i + 1;


        Serial.print("MODE DELAY ms: ");
        Serial.println(millis() - gameEndedAt);
        Serial.print("MODE: ");
        Serial.println(mode);
        showMode(mode);
      }
    }
  }
}
void checkGame(byte lastButtonPress) {
    if (!gameRunning) {
        return;
    }

    byte index = checkedIndex++;

    if (index < displayedIndex &&
        lastButtonPress == randomNumbers[index]) {

        counter++;
        showResult(counter);
        Serial.println("OIKEIN");

        if (counter == 100) {
            stopTheGame();
            Serial.println("MAX SCORE");
        }

    } else {
        Serial.println("VAARIN");
        stopTheGame();
    }
}
void startTheGame() {
  gameRunning = false;
  TIMSK1 &= ~(1 << OCIE1A);
  initializeGame();

  timerCompareValue = 15624;
  OCR1A = timerCompareValue;
  TCNT1 = 0;


  newTimerInterrupt = false;
  TIFR1 = (1 << OCF1A);
  gameRunning = true;
  TIMSK1 |= (1 << OCIE1A);
  TCCR1B |= (1 << CS12) | (1 << CS10);


  showResult(0);
  Serial.println("GAME STARTED");
}
void stopTheGame() {
    gameRunning = false;
    TIMSK1 &= ~(1 << OCIE1A);
    gameEndedAt = millis();
    newTimerInterrupt = false;

    clearAllLeds();

    Serial.print("SCORE: ");
    Serial.println(counter);
    Serial.println("GAME OVER");
}

void initializeTimer() {
    TCCR1A = 0;
    TCCR1B = 0;
    TCNT1 = 0;

    OCR1A = 15624;

    TCCR1B |= (1 << WGM12);
}

void initializeGame() {
    counter = 0;
    randomIndex = 0;
    userIndex = 0;
    checkedIndex = 0;
    displayedIndex = 0;
    timeToCheckGameStatus = false;
}