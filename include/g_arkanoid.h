#pragma once
#include <Arduino.h>
#include "config.h"
#include "utility.h"
#include "buttons.h"
#include "timerMinim.h"

void newGameArkan();
void arkanoidRoutine();
bool checkBlocks();
void redrawBlock(byte blockX, byte blockY);
void generateBlocks();
void gameOverArkan();
void shelfRight();
void shelfLeft();
void arkanoidRoutine();