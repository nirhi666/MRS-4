// MRS-4 Rev. B
// Interactive Hardware Test
// Alvajarvi Engineering 2026

#include <TM1637Display.h>
#include "leds.h"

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

bool gameRunning = false;
byte mode = 1;

byte randomNumbers[100];
byte userNumbers[100];

byte randomIndex = 0;
byte userIndex = 0;

volatile bool newTimerInterrupt = false;
uint16_t timerCompareValue = 15624;

const byte startButton = 6;
bool lastStartState = LOW;

ISR(TIMER1_COMPA_vect) {
  newTimerInterrupt = true;
}

void setup() {

  Serial.begin(9600);
  initializeLeds();

  display.setBrightness(7);
  showMode();

  for (int i = 0; i < 4; i++) {

    pinMode(buttons[i], INPUT_PULLUP);
  }

  pinMode(startButton, INPUT_PULLUP);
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


  Serial.println("MRS-4 V0.4 SYSTEM READY");
}







void loop() {

  if (newTimerInterrupt && randomIndex < 100) {
    newTimerInterrupt = false;
    byte nextLed = random(0, 4);
    if (randomIndex < 100) {
      randomNumbers[randomIndex] = nextLed;
      randomIndex++;
      if (randomIndex == 100) {
        TIMSK1 &= ~(1 << OCIE1A);
      }
    }

    clearAllLeds();
    delay(100);
    setLed(nextLed);

    Serial.print(randomIndex - 1);
    Serial.print(" : ");
    Serial.println(randomNumbers[randomIndex - 1]);
  }

  bool startState = digitalRead(startButton);

  if (startState != lastStartState) {
    delay(30);
    startState = digitalRead(startButton);

    if (startState != lastStartState) {
      if (startState == HIGH) {
        if (mode == 2 || mode == 3) {

          if (mode == 2) {
            show1();
          } else {
            show2();
            

          }

          mode = 1;
          showMode();
          lastStartState = digitalRead(startButton);
          return;
        }
        counter = 0;
        randomIndex = 0;
        userIndex = 0;
        gameRunning = true;
        timerCompareValue = 15624;
        OCR1A = timerCompareValue;
        TCNT1 = 0;


        newTimerInterrupt = false;
        TIFR1 = (1 << OCF1A);
        TIMSK1 |= (1 << OCIE1A);
        TCCR1B |= (1 << CS12) | (1 << CS10);


        display.showNumberDec(0, true);
        Serial.println("GAME STARTED");
      }

      lastStartState = startState;
    }
  }



  for (int i = 0; i < 4; i++) {

    bool state = digitalRead(buttons[i]);

    if (state != lastState[i]) {

      delay(25);
      state = digitalRead(buttons[i]);

      if (state != lastState[i]) {

        if (!gameRunning) {
          if (state == LOW) {
            mode = (i == 2) ? 1 : (i == 3) ? 3
                                           : i + 1;

            Serial.print("MODE: ");
            Serial.println(mode);
            showMode();
          }
          lastState[i] = state;
          continue;
        }

        if (state == LOW) {



          if (userIndex < 100) {
            userNumbers[userIndex] = i;
            userIndex++;
            if (userIndex <= randomIndex && userNumbers[userIndex - 1] == randomNumbers[userIndex - 1]) {
              counter = (counter + 1) % 10000;
              if (counter % 10 == 0) {
                timerCompareValue = ((timerCompareValue + 1UL) * 5 / 6) - 1;
                TCNT1 = 0;
                OCR1A = timerCompareValue;
              }


              display.showNumberDec(counter, true);
              Serial.println("OIKEIN");
              if (counter == 100) {
                gameRunning = false;
                TIMSK1 &= ~(1 << OCIE1A);
                newTimerInterrupt = false;

                clearAllLeds();

                Serial.println("MAX SCORE");
              }


            } else {
              Serial.println("VAARIN");
              gameRunning = false;
              TIMSK1 &= ~(1 << OCIE1A);
              newTimerInterrupt = false;

              clearAllLeds();
            }
          }


          Serial.print(colors[i]);
          Serial.println(" - PAINETTU");

        } else {



          Serial.print(colors[i]);
          Serial.println(" - VAPAUTETTU");
        }

        lastState[i] = state;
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
