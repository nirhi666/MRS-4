#include "leds.h"

void setup()
{
  Serial.begin(9600);
  initializeLeds();

  Serial.println("MRS-4 - LED TEST");
}

void loop()
{
  Serial.println("Individual LED test");

  for (byte i = 0; i < 4; i++)
  {
    setLed(i);
    delay(1000);
  }

  Serial.println("All LEDs ON");
  setAllLeds();
  delay(2000);

  Serial.println("All LEDs OFF");
  clearAllLeds();
  delay(2000);

  Serial.println("Binary test 0-15");
  show1();

  Serial.println("Accelerating light show");
  show2(5);

  delay(3000);
}