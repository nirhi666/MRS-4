// MRS-4 Rev. B
// Interactive Hardware Test
// Alvajarvi Engineering 2026

#include <TM1637Display.h>
#include "leds.h"
#include "buttons.h"

#define CLK 10
#define DIO 11

TM1637Display display(CLK, DIO);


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
byte mode = 1;

volatile byte randomNumbers[100];
volatile byte userNumbers[100];
volatile byte randomIndex = 0;
volatile byte userIndex = 0;
byte checkedIndex = 0;
byte displayedIndex = 0;

volatile bool newTimerInterrupt = false;
uint16_t timerCompareValue = 15624;

const byte startButton = 6;
bool lastStartState = LOW;

ISR(TIMER1_COMPA_vect) {
  if (gameRunning && randomIndex < 100) {
    randomNumbers[randomIndex] = random(0, 4);
    randomIndex++;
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

  display.setBrightness(7);
  showMode();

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

  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1 = 0;

  OCR1A = 15624;

  TCCR1B |= (1 << WGM12);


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
    byte nextLed = randomNumbers[displayedIndex];


    clearAllLeds();
    delay(100);
    setLed(nextLed);

    Serial.print(displayedIndex);
    Serial.print(" : ");
    Serial.println(nextLed);
    displayedIndex++;
  }


  if (buttonEvents & (1 << 6)) {
    if (mode == 2 || mode == 3) {

      if (mode == 2) {
        show1();
        Serial.println("SHOW: 2");
      } else {
        show2();
        Serial.println("SHOW: 3");
      }

      mode = 1;
      showMode();
      Serial.println("MODE: 1");
      readButtonEvents();
      return;
    }
    startTheGame();
  }




  if (timeToCheckGameStatus) {
    timeToCheckGameStatus = false;
    checkGame();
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
        showMode();
      }
    }
  }
}
void showMode() {
  const uint8_t spede[] = { 0x6D, 0x73, 0x79, 0x5E };
  const uint8_t mode2[] = { 0x54, 0x5C, 0x5E, 0x5B };
  const uint8_t mode3[] = { 0x54, 0x5C, 0x5E, 0x4F };

  if (mode == 1) {
    display.setSegments(spede);
  } else if (mode == 2) {
    display.setSegments(mode2);
  } else if (mode == 3) {
    display.setSegments(mode3);
  }
}
void checkGame() {
  while (gameRunning && checkedIndex < userIndex) {
    byte index = checkedIndex;
    checkedIndex++;
    if (index < displayedIndex && userNumbers[index] == randomNumbers[index]) {
      counter++;
      if (counter % 10 == 0) {
        timerCompareValue = ((timerCompareValue + 1UL) * 5 / 6) - 1;
        TCNT1 = 0;
        OCR1A = timerCompareValue;
      }
      display.showNumberDec(counter, true);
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
}
void startTheGame() {
  gameRunning = false;
  TIMSK1 &= ~(1 << OCIE1A);
  counter = 0;
  randomIndex = 0;
  userIndex = 0;
  checkedIndex = 0;
  displayedIndex = 0;
  timeToCheckGameStatus = false;

  timerCompareValue = 15624;
  OCR1A = timerCompareValue;
  TCNT1 = 0;


  newTimerInterrupt = false;
  TIFR1 = (1 << OCF1A);
  gameRunning = true;
  TIMSK1 |= (1 << OCIE1A);
  TCCR1B |= (1 << CS12) | (1 << CS10);


  display.showNumberDec(0, true);
  Serial.println("GAME STARTED");
}
void stopTheGame() {
  gameEndedAt = millis();
  gameRunning = false;
  TIMSK1 &= ~(1 << OCIE1A);
  newTimerInterrupt = false;
  clearAllLeds();
}