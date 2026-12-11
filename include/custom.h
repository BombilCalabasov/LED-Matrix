#pragma once

#include <Arduino.h>
#include <FastLED.h>
#include "config.h"
#include "noise_effects.h"
#include "effects.h"
#include "g_arkanoid.h"
#include "g_flappy.h"
#include "g_runner.h"
#include "g_snake.h"
#include "g_tetris.h"
#include "g_maze.h"
#include "runningText.h"
#include "timerMinim.h"
#include "buttons.h"


void customModes();
void loadImage(uint16_t (*frame)[WIDTH]);
void imageRoutine1();
void animation1();
void nextMode();
void prevMode();
void nextModeHandler();
void prevModeHandler();
void modeFader();
void customRoutine();
void timeSet(bool type, bool dir);
void btnsModeChange();

