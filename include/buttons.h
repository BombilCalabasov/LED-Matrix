#pragma once
#include <Arduino.h>
#include "config.h"
#include "buttonMinim.h"

extern uint8_t buttons;
extern bool controlFlag;
extern bool gameDemo;
extern bool idleState;  // флаг холостого режима работы

extern buttonMinim bt_left;
extern buttonMinim bt_right;
extern buttonMinim bt_up;
extern buttonMinim bt_down;
extern buttonMinim bt_set;

bool checkButtons();