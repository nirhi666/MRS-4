#include "buttons.h"

extern volatile int buttonNumber;

static byte previousState;
static unsigned long lastPress[5];
const unsigned long debounceTime = 30;

void initButtonsAndButtonInterrupts(void)
{
  // Alustetaan D2-D6 painonappituloiksi
  for (byte pin = 2; pin <= 6; pin++)
  {
    pinMode(pin, INPUT_PULLUP);
    lastPress[pin - 2] = millis() - debounceTime;
  }

  noInterrupts();

  previousState = PIND;

  // Valitaan keskeytysnastat D2-D6
  PCMSK2 |= 0b01111100;

  // Nollataan mahdollinen odottava keskeytys
  PCIFR = (1 << PCIF2);

  // Otetaan portin D keskeytykset käyttöön
  PCICR |= (1 << PCIE2);

  interrupts();
}

ISR(PCINT2_vect)
{
  byte currentState = PIND;
  byte fallingEdges = previousState & ~currentState;

  previousState = currentState;

  unsigned long now = millis();

  for (byte pin = 2; pin <= 6; pin++)
  {
    if (fallingEdges & (1 << pin))
    {
      if (now - lastPress[pin - 2] >= debounceTime)
      {
        buttonNumber = pin - 2;
        lastPress[pin - 2] = now;
      }
    }
  }
}