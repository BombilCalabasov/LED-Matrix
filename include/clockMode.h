#pragma once

#include <Arduino.h>
#include "config.h"
#include "utility.h"
#include "timerMinim.h"

bool overlayAllowed();
void clockColor();
void drawClock(byte hrs, byte mins, bool dots, byte X, byte Y);
void clockRoutine();
void clockTicker();
bool needColor();
void clockOverlayWrap(byte posX, byte posY);
void clockOverlayUnwrap(byte posX, byte posY);
bool needUnwrap();
void blackClock();
void setOverlayColors();