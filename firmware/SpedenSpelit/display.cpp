
#include "display.h"

// Arduino pins
const byte resetPin = 12;
const byte shiftClock = 11;
const byte latchClock = 10;
const byte outEnable = 9;
const byte serialInput = 8;

// 7-segment number patterns (common cathode)
const byte digits[10] = {
  0b00111111, // 0
  0b00000110, // 1
  0b01011011, // 2
  0b01001111, // 3
  0b01100110, // 4
  0b01101101, // 5
  0b01111101, // 6
  0b00000111, // 7
  0b01111111, // 8
  0b01101111  // 9
};

void initializeDisplay(void)
{
  digitalWrite(outEnable, HIGH);
  pinMode(outEnable, OUTPUT);

  pinMode(resetPin, OUTPUT);
  pinMode(shiftClock, OUTPUT);
  pinMode(latchClock, OUTPUT);
  pinMode(serialInput, OUTPUT);

  digitalWrite(shiftClock, LOW);
  digitalWrite(latchClock, LOW);

  digitalWrite(resetPin, LOW);
  delayMicroseconds(10);
  digitalWrite(resetPin, HIGH);

  showResult(0);

  digitalWrite(outEnable, LOW);
}

void writeByte(uint8_t number, bool last)
{
  if (number > 9)
  {
    return;
  }

  digitalWrite(latchClock, LOW);

  shiftOut(serialInput, shiftClock,
           MSBFIRST, digits[number]);

  if (last)
  {
    digitalWrite(latchClock, HIGH);
    digitalWrite(latchClock, LOW);
  }
}

void writeHighAndLowNumber(uint8_t tens,
                           uint8_t ones)
{
  writeByte(tens, false);
  writeByte(ones, true);
}

void showResult(byte number)
{
  number = min(number, 99);

  byte tens = number / 10;
  byte ones = number % 10;

  writeHighAndLowNumber(tens, ones);
}
