#pragma once
#include <Arduino.h>
#include "config.h"
#include "utility.h"
#include "buttons.h"
#include "timerMinim.h"

void newGameMaze();
void mazeRoutine();
void buttonsTickMaze();
void movePlayer(int8_t nowX, int8_t nowY, int8_t prevX, int8_t prevY);
void demoMaze();
bool checkPath(int8_t x, int8_t y);
void smartMaze();
void makeHoles();
void CarveMaze(char *maze, int width, int height, int x, int y);
void GenerateMaze(char *maze, int width, int height);
void SolveMaze(char *maze, int width, int height);
