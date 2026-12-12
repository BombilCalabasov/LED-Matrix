/*
  Скетч к проекту "Адресная матрица"
  Гайд по постройке матрицы: https://alexgyver.ru/matrix_guide/
  Страница проекта (схемы, описания): https://alexgyver.ru/GyverMatrixBT/
  Подробное описание прошивки: https://alexgyver.ru/gyvermatrixos-guide/
  Исходники на GitHub: https://github.com/AlexGyver/GyverMatrixBT/
  Нравится, как написан код? Поддержи автора! https://alexgyver.ru/support_alex/
  Автор: AlexGyver Technologies, 2018
  https://AlexGyver.ru/
*/

// GyverMatrixOS
// Версия прошивки 1.12, совместима с приложением GyverMatrixBT версии 1.12 и выше
// 1.12 - поправлен косяк с кнопкой SET на wemos/nodemcu

// ************************ МАТРИЦА *************************
// если прошивка не лезет в Arduino NANO - отключай режимы! Строка 60 и ниже
#include <Arduino.h>
#include <FastLED.h>
#include "config.h"



CRGB leds[NUM_LEDS];
String runningText = "С НОВЫМ 2027 ГОДОМ!";

// static const byte maxDim = fl::max(WIDTH, HEIGHT);
// static const byte maxDim = (WIDTH > HEIGHT) ? WIDTH : HEIGHT;

byte globalSpeed = 200;
uint32_t globalColor = 0x00ff00;   // цвет при запуске зелёный

bool loadingFlag = true;
byte frameNum;
int gameSpeed = DEMO_GAME_SPEED;





bool mazeMode = false;
int effects_speed = D_EFFECT_SPEED;
int8_t hrs = 10, mins = 25, secs;
bool dotFlag;

bool clockSet = false;


#include "timerMinim.h"
timerMinim effectTimer(D_EFFECT_SPEED);
timerMinim gameTimer(DEMO_GAME_SPEED);
timerMinim scrollTimer(D_TEXT_SPEED);
timerMinim idleTimer((long)IDLE_TIME * 1000);
timerMinim changeTimer(70);
timerMinim halfsecTimer(500);

#if (USE_CLOCK == 1 && (MCU_TYPE == 0 || MCU_TYPE == 1))
#include <Wire.h>
#include "RTClib.h"

RTC_DS3231 rtc;
// RTC_DS1307 rtc;
#endif


#include "bitmap2.h"
// #include "buttonMinim.h"
// #include "timerMinim.h"
#include "bluetooth.h"
#include "buttons.h"
#include "clockMode.h"
#include "custom.h"
#include "effects.h"
#include "g_arkanoid.h"
#include "g_flappy.h"
#include "g_maze.h"
#include "g_runner.h"
#include "g_snake.h"
#include "g_tetris.h"
#include "noise_effects.h"
#include "runningText.h"
#include "utility.h"

uint8_t buttons = 4;   // 0 - верх, 1 - право, 2 - низ, 3 - лево, 4 - не нажата
bool controlFlag = false;
bool gameDemo = true;
bool idleState = true; 
int8_t thisMode = 0;
byte breathBrightness;
int globalBrightness = DEF_BRIGHTNESS;
bool fullTextFlag = false;
byte modeCode = 0;    // 0 бегущая, 1 часы, 2 игры, 3 нойс маднесс и далее, 21 гифка или картинка,
// loadingFlag = true;
bool gamemodeFlag = false;
bool BTcontrol = false;  // флаг контроля с блютус. Если false - управление с кнопок
uint32_t autoplayTime = ((long)AUTOPLAY_PERIOD * 1000);
uint32_t autoplayTimer;
bool AUTOPLAY = 1;         // 0 выкл / 1 вкл автоматическую смену режимов (откл. можно со смартфона)
int AUTOPLAY_PERIOD = 10; 


void setup() {
#if (BT_MODE == 1)
  Serial.begin(9600);
#endif

#if (MCU_TYPE == 2)
  // индикатор рабочего режима: бортовой светодиод Blue Pill (PC13)
  pinMode(PC13, OUTPUT);
  digitalWrite(PC13, HIGH);    // LED выключен (активный низкий уровень)
#endif

#if (MCU_TYPE == 1)
  WiFi.setSleepMode(WIFI_NONE_SLEEP);
#endif

#if (USE_CLOCK == 1 && (MCU_TYPE == 0 || MCU_TYPE == 1))
  rtc.begin();
  if (rtc.lostPower()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
  DateTime now = rtc.now();
  secs = now.second();
  mins = now.minute();
  hrs = now.hour();
#endif

  // настройки ленты
  FastLED.addLeds<WS2812, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS).setCorrection( TypicalLEDStrip );
  FastLED.setBrightness(DEF_BRIGHTNESS);
  if (CURRENT_LIMIT > 0) FastLED.setMaxPowerInVoltsAndMilliamps(5, CURRENT_LIMIT);
  FastLED.clear();
  FastLED.show();
  randomSeed(analogRead(0) + analogRead(1));    // пинаем генератор случайных чисел
}

#if (MCU_TYPE == 2)
// индикатор рабочего режима: PC13 мигает 1 с вкл / 1 с выкл,
// чтобы видеть, что прошивка запустилась, даже без подключённой ленты
void ledIndicatorRoutine() {
  static uint32_t blinkTimer = 0;
  static bool ledState = false;
  if (millis() - blinkTimer >= 1000) {
    blinkTimer = millis();
    ledState = !ledState;
    // PC13 на Blue Pill активный по низкому уровню
    digitalWrite(PC13, ledState ? LOW : HIGH);
  }
}
#endif

void loop() {
#if (MCU_TYPE == 2)
  ledIndicatorRoutine();   // мигание бортовым светодиодом
#endif
  customRoutine();
  bluetoothRoutine();
}
