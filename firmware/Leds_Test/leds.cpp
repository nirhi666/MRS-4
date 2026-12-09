#include "leds.h"

const byte ledPins[] = {A2, A3, A4, A5};

void initializeLeds()
{
  for (byte i = 0; i < 4; i++)
  {
    pinMode(ledPins[i], OUTPUT);
  }

  clearAllLeds();
}

void setLed(byte ledNumber)
{
  clearAllLeds();

  if (ledNumber < 4)
  {
    digitalWrite(ledPins[ledNumber], HIGH);
  }
}

void clearAllLeds()
{
  for (byte i = 0; i < 4; i++)
  {
    digitalWrite(ledPins[i], LOW);
  }
}

void setAllLeds()
{
  for (byte i = 0; i < 4; i++)
  {
    digitalWrite(ledPins[i], HIGH);
  }
}

void show1()
{
  // Binaariluvut 0-15
  for (byte number = 0; number < 16; number++)
  {
    for (byte i = 0; i < 4; i++)
    {
      digitalWrite(ledPins[i], bitRead(number, i));
    }

    delay(500);
  }

  clearAllLeds();
}

void show2(int rounds)
{
  // Kiihtyva valoshow
  int speed = 400;

  for (int round = 0; round < rounds; round++)
  {
    clearAllLeds();

    for (byte i = 0; i < 4; i++)
    {
      digitalWrite(ledPins[i], HIGH);
      delay(speed);
    }

    speed = max(50, speed - 70);
  }

  clearAllLeds();
}