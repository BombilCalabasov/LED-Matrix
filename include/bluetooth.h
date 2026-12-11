#pragma once
#include <Arduino.h>
#include "config.h"
#include "utility.h"
#include "buttons.h"
#include "timerMinim.h"
#include "runningText.h"
#include "effects.h"
#include "noise_effects.h"
#include "g_arkanoid.h"
#include "g_flappy.h"
#include "g_maze.h"
#include "g_runner.h"
#include "g_snake.h"
#include "g_tetris.h"
#include "custom.h"

void bluetoothRoutine();
void effects();
void games();
void parsing();
uint32_t HEXtoInt(String hexValue);
void bluetoothRoutine();