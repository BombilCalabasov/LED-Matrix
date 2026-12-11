#pragma once
#include <Arduino.h>
#include "config.h"
#include "utility.h"
#include "buttons.h"
#include "timerMinim.h"

void tetrisRoutine();
void checkAndClear();
void fixFigure();
void gameOverTetris();
void newGameTetris();
void stepRight();
void stepLeft();
bool checkArea(int8_t check_type);
void redrawFigure(int8_t clr_ang, int8_t clr_pos, int8_t clr_height);
void drawFigure(byte figure, byte angle, byte x, byte y, uint32_t color);