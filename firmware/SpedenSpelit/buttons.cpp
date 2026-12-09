
#include "buttons.h"

extern volatile int buttonNumber;

volatile byte previousPortD;

void initButtonsAndButtonInterrupts(void)
{
  for (byte pin = 2; pin <= 6; pin++)
  {
    pinMode(pin, INPUT_PULLUP);
  }

  previousPortD = PIND;

  // Enable interrupts for pins D2-D6
  PCMSK2 |= 0b01111100;

  // Clear pending interrupt
  PCIFR = (1 << PCIF2);

  // Enable Port D pin change interrupts
  PCICR |= (1 << PCIE2);
}

ISR(PCINT2_vect)
{
  byte currentPortD = PIND;

  byte pressed = previousPortD & ~currentPortD;

  previousPortD = currentPortD;

  for (byte pin = 2; pin <= 6; pin++)
  {
    if (pressed & (1 << pin))
    {
      buttonNumber = pin - 2;
      break;
    }
  }
}
