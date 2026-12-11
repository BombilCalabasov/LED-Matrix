#pragma once
#include <Arduino.h>
#include "config.h"
#include "utility.h"
#include "timerMinim.h"

#if (USE_FONTS == 1)
#include "fonts.h"
#endif

void fillString(String text, uint32_t color);
void drawLetter(uint8_t index, uint8_t letter, int16_t offset, uint32_t color);
uint8_t getFont(uint8_t font, uint8_t row);

