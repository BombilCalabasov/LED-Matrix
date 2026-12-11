#pragma once
#include <Arduino.h>
#include <FastLED.h>
#include "config.h"
#include "utility.h"


void brightnessRoutine();
void colorsRoutine();
void snowRoutine();
void ballRoutine();
void rainbowRoutine();
void rainbowDiagonalRoutine();
void rainbowColorsRoutine();
void fireRoutine();
void generateLine();
void shiftUp();
void drawFrame(int pcnt);
void matrixRoutine();
void ballsRoutine();
void wavesRoutine();
void fader(byte step);
void fadePixel(byte i, byte j, byte step);
void starfallRoutine();
void sparklesRoutine();

