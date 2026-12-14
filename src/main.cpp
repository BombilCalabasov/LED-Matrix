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
String runningText1 = "ВСЕ БУДЕТ ХОРОШО!";
String runningText2 = "CКОРО ЛЕТО!";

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

// Добавлено для устранения ошибки компиляции с невозможностью использовать _write
extern "C" int _write(int file, char *ptr, int len) {
    return len;
}

#if (LED_DRIVER_TEST == 2)
// **************** НЕЗАВИСИМЫЙ БИТБЭНГ-ДРАЙВЕР WS2812 ****************
// Полностью игнорирует FastLED: сам формирует сигнал на PB12 через регистры.
// Нужен, чтобы отделить проблемы библиотеки FastLED от проблем железа.
#define DWT_CTRL_REG   (*(volatile uint32_t *)0xE0001000UL)
#define DWT_CYCCNT_REG (*(volatile uint32_t *)0xE0001004UL)
#define DEMCR_REG      (*(volatile uint32_t *)0xE000EDFCUL)
#define GPIOB_BSRR_REG (*(volatile uint32_t *)0x40010C10UL)
#define GPIOB_BRR_REG  (*(volatile uint32_t *)0x40010C14UL)
#define WS_PIN_MASK    (1UL << 12)   // PB12

void dwtInit() {
  DEMCR_REG |= (1UL << 24);      // TRCENA
  DWT_CYCCNT_REG = 0;
  DWT_CTRL_REG |= 1UL;           // CYCCNTENA
}

static inline __attribute__((always_inline)) void wsDelayCycles(uint32_t c) {
  uint32_t start = DWT_CYCCNT_REG;
  while ((DWT_CYCCNT_REG - start) < c) { }
}

static inline __attribute__((always_inline)) void wsSendByte(uint8_t b) {
  for (uint8_t i = 0; i < 8; i++) {
    // t0 фиксируем ДО установки уровня: накладные расходы на обращения
    // к регистрам входят в интервал и не искажают длительности
    uint32_t t0 = DWT_CYCCNT_REG;
    GPIOB_BSRR_REG = WS_PIN_MASK;        // HIGH
    bool one = b & 0x80;
    // T0H ~6 циклов (~83 нс), T1H ~44 цикла (~610 нс) - как у штатного WS2812
    uint32_t hiCycles = one ? 44 : 6;
    while ((DWT_CYCCNT_REG - t0) < hiCycles) { }
    GPIOB_BRR_REG = WS_PIN_MASK;         // LOW
    // период ~70 циклов (~970 нс), как у штатного WS2812
    while ((DWT_CYCCNT_REG - t0) < 70) { }
    b <<= 1;
  }
}

void wsShowAll() {
  noInterrupts();
  for (int i = 0; i < NUM_LEDS; i++) {
    wsSendByte(leds[i].g);   // порядок GRB, как у WS2812
    wsSendByte(leds[i].r);
    wsSendByte(leds[i].b);
  }
  interrupts();
  delayMicroseconds(300);    // пауза сброса
}
#endif


void setup() {
#if (BT_MODE == 1)
  BT_SERIAL.begin(9600);   // HC-05 на аппаратном UART (см. BT_SERIAL в config.h)
#endif

#if (MCU_TYPE == 2) && (TEST_BLINK == 1)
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
  // Штатный WS2812 из FastLED - та же конфигурация, что работала в Arduino IDE
  // (см. подробный комментарий в config.h). Свои тайминги здесь не нужны.
  FastLED.addLeds<WS2812, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS).setCorrection( TypicalLEDStrip );
  FastLED.setBrightness(DEF_BRIGHTNESS);
  if (CURRENT_LIMIT > 0) FastLED.setMaxPowerInVoltsAndMilliamps(5, CURRENT_LIMIT);
  FastLED.clear();
  FastLED.show();
  randomSeed(analogRead(0) + analogRead(1));    // пинаем генератор случайных чисел

#if (LED_DRIVER_TEST == 2)
  // битбэнг-драйверу нужен пин и счётчик тактов ядра
  pinMode(PB12, OUTPUT);
  dwtInit();
#endif
}

#if (MCU_TYPE == 2) && (TEST_BLINK == 1)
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

#if (LED_DRIVER_TEST == 1)
// самотест драйвера ленты: чистые цвета в обход логики эффектов
void ledDriverTestRoutine() {
  static uint32_t testTimer = 0;
  static byte step = 0;
  if (millis() - testTimer < 1000) return;
  testTimer = millis();

  CRGB c;
  switch (step & 3) {
    case 0:  c = CRGB(255, 0, 0);   break;   // красный
    case 1:  c = CRGB(0, 255, 0);   break;   // зелёный
    case 2:  c = CRGB(0, 0, 255);   break;   // синий
    default: c = CRGB(0, 0, 0);     break;   // выключено
  }
  fill_solid(leds, NUM_LEDS, c);
  FastLED.show();
  step++;
}
#endif

#if (LED_DRIVER_TEST == 2)
// самотест через независимый битбэнг: те же чистые цвета, но сигнал
// формирует наш код, а не FastLED
void ledBitbangTestRoutine() {
  static uint32_t testTimer = 0;
  static byte step = 0;
  if (millis() - testTimer < 1000) return;
  testTimer = millis();

  CRGB c;
  switch (step & 3) {
    case 0:  c = CRGB(255, 0, 0);   break;   // красный
    case 1:  c = CRGB(0, 255, 0);   break;   // зелёный
    case 2:  c = CRGB(0, 0, 255);   break;   // синий
    default: c = CRGB(0, 0, 0);     break;   // выключено
  }
  fill_solid(leds, NUM_LEDS, c);
  wsShowAll();
  step++;
}
#endif

void loop() {
#if (MCU_TYPE == 2) && (TEST_BLINK == 1)
  ledIndicatorRoutine();   // мигание бортовым светодиодом
#endif
#if (LED_DRIVER_TEST == 1)
  ledDriverTestRoutine();
  return;
#endif
#if (LED_DRIVER_TEST == 2)
  ledBitbangTestRoutine();
  return;
#endif
  customRoutine();
  bluetoothRoutine();
}
