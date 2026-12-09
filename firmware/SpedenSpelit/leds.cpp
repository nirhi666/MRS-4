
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
  for (byte repeat = 0; repeat < 2; repeat++)
  {
    for (byte number = 0; number < 16; number++)
    {
      for (byte i = 0; i < 4; i++)
      {
        digitalWrite(ledPins[i], bitRead(number, i));
      }
      delay(300);
    }

    clearAllLeds();
    delay(500);
  }
}

void show2(int rounds)
{
  int speed = 300;

  for (int round = 0; round < rounds; round++)
  {
    for (byte i = 0; i < 4; i++)
    {
      clearAllLeds();
      setLed(i);
      delay(speed);
    }

    speed = max(50, speed - 20);
  }

  clearAllLeds();
}
