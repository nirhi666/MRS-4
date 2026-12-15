#include "display.h"
#include <TM1637Display.h>

#define CLK 10
#define DIO 11

static TM1637Display display(CLK, DIO);

void initializeDisplay() {
    display.setBrightness(7);
}

void showMode(byte mode) {
    const uint8_t spede[] = {0x6D, 0x73, 0x79, 0x5E};
    const uint8_t mode2[] = {0x54, 0x5C, 0x5E, 0x5B};
    const uint8_t mode3[] = {0x54, 0x5C, 0x5E, 0x4F};

    if (mode == 1) {
        display.setSegments(spede);
    } else if (mode == 2) {
        display.setSegments(mode2);
    } else if (mode == 3) {
        display.setSegments(mode3);
    }
}

void showScore(int score) {
    display.showNumberDec(score, true);
}


void showResult(byte result) {
    showScore(result);
}