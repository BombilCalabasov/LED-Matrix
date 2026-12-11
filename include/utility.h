#pragma once
#include <Arduino.h>
#include "config.h"

void displayScore(byte score);
void drawDigit3x5(byte digit, byte X, byte Y, CRGB color);
void drawDigit3x5_s(byte digit, byte X, byte Y, CRGB color);
void drawDigit5x7(byte digit, byte X, byte Y, CRGB color);
uint32_t gammaCorrection(uint32_t color);
uint32_t expandColor(uint16_t color);
void fillAll(CRGB color);
void drawPixelXY(int8_t x, int8_t y, CRGB color);
uint32_t getPixColor(int thisSegm);
uint32_t getPixColorXY(int8_t x, int8_t y);
uint16_t getPixelNumber(int8_t x, int8_t y);