#include "buttons.h"

volatile int buttonNumber = -1;

void setup()
{
  Serial.begin(9600);
  initButtonsAndButtonInterrupts();

  Serial.println("MRS-4 - BUTTON TEST");
}

void loop()
{
  noInterrupts();
  int button = buttonNumber;
  buttonNumber = -1;
  interrupts();

  if (button >= 0 && button <= 4)
  {
    Serial.print("Nappia D");
    Serial.print(button + 2);
    Serial.println(" painettu");
  }
}