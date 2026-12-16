#pragma once
#include <FastLED.h>

#define DEF_BRIGHTNESS 150        // стандартная маскимальная яркость (0-255)
#define CURRENT_LIMIT 2000    // лимит по току в миллиамперах, автоматически управляет яркостью (пожалей свой блок питания!) 0 - выключить лимит

#define WIDTH 17              // ширина матрицы
#define HEIGHT 13             // высота матрицы
#define SEGMENTS 1            // диодов в одном "пикселе" (для создания матрицы из кусков ленты)

#define COLOR_ORDER GRB       // порядок цветов на ленте. Если цвет отображается некорректно - меняйте. Начать можно с RGB

#define MATRIX_TYPE 0         // тип матрицы: 0 - зигзаг, 1 - параллельная
#define CONNECTION_ANGLE 0    // угол подключения: 0 - левый нижний, 1 - левый верхний, 2 - правый верхний, 3 - правый нижний
#define STRIP_DIRECTION 1     // направление ленты из угла: 0 - вправо, 1 - вверх, 2 - влево, 3 - вниз
// при неправильной настрйоке матрицы вы получите предупреждение "Wrong matrix parameters! Set to default"
// шпаргалка по настройке матрицы здесь! https://alexgyver.ru/matrix_guide/

#define MCU_TYPE 2            // микроконтроллер: 
//                            0 - AVR (Arduino NANO/MEGA/UNO)
//                            1 - ESP8266 (NodeMCU, Wemos D1)
//                            2 - STM32 (Blue Pill)

// ******************** ЭФФЕКТЫ И РЕЖИМЫ ********************
#define D_TEXT_SPEED 80      // скорость бегущего текста по умолчанию (мс)
#define D_EFFECT_SPEED 80    // задержка в мс для прорисовки эффектов, а не скорость эффектов (мс)
#define D_GAME_SPEED 250      // скорость игр по умолчанию (мс)
#define D_GIF_SPEED 80        // скорость гифок (мс)
#define DEMO_GAME_SPEED 60    // скорость игр в демо режиме (мс)

extern bool AUTOPLAY;         // 0 выкл / 1 вкл автоматическую смену режимов (откл. можно со смартфона)
extern int AUTOPLAY_PERIOD;     // время между авто сменой режимов (секунды)
#define IDLE_TIME 10          // время бездействия кнопок или Bluetooth (в секундах) после которого запускается автосмена режимов и демо в играх

// о поддерживаемых цветах читай тут https://alexgyver.ru/gyvermatrixos-guide/
#define GLOBAL_COLOR_1 CRGB::Green    // основной цвет №1 для игр
#define GLOBAL_COLOR_2 CRGB::Orange   // основной цвет №2 для игр

#define SCORE_SIZE 0          // размер символов счёта в игре. 0 - маленький для 8х8 (шрифт 3х5), 1 - большой (шрифт 5х7)
#define FONT_TYPE 1           // (0 / 1) два вида маленького шрифта в выводе игрового счёта

// ************** ОТКЛЮЧЕНИЕ КОМПОНЕНТОВ СИСТЕМЫ (для экономии памяти) *************
// внимание! отключение модуля НЕ УБИРАЕТ его эффекты из списка воспроизведения!
// Это нужно сделать вручную во вкладке custom, удалив ненужные функции

#define USE_BUTTONS 1         // использовать физические кнопки управления играми (0 нет, 1 да)
#define BT_MODE 0             // использовать блютус (0 нет, 1 да)
#define USE_NOISE_EFFECTS 1   // крутые полноэкранные эффекты (0 нет, 1 да) СИЛЬНО ЖРУТ ПАМЯТЬ!!!11
#define USE_FONTS 1           // использовать буквы (бегущая строка) (0 нет, 1 да)
#define USE_CLOCK 0           // использовать часы (0 нет, 1 да)
#define TEST_BLINK 1          // Моргание светодиодиком на плате

// Порт, к которому подключён bluetooth-модуль (HC-05).
// В platformio.ini включён USB CDC (-D PIO_FRAMEWORK_ARDUINO_ENABLE_CDC и -D USBCON),
// поэтому имя Serial в этом ядре указывает на USB-виртуальный COM-порт (SerialUSB),
// а не на аппаратный USART1. Модуль же подключён к PA9/PA10 - это Serial1.
// В Arduino IDE был выбран режим "U(S)ART support: Enabled (generic Serial)",
// там Serial означал именно USART1, поэтому bluetooth и работал.
#if (MCU_TYPE == 2)
#define BT_SERIAL Serial1
#else
#define BT_SERIAL Serial
#endif

// игры
#define USE_SNAKE 0           // игра змейка (0 нет, 1 да)
#define USE_TETRIS 0          // игра тетрис (0 нет, 1 да)
#define USE_MAZE 0            // игра лабиринт (0 нет, 1 да)
#define USE_RUNNER 0          // игра бегалка-прыгалка (0 нет, 1 да)
#define USE_FLAPPY 0          // игра flappy bird
#define USE_ARKAN 0           // игра арканоид

// ****************** ПИНЫ ПОДКЛЮЧЕНИЯ *******************
// Arduino (Nano, Mega)
#if (MCU_TYPE == 0)
#define LED_PIN 6           // пин ленты
#define BUTT_UP 3           // кнопка вверх
#define BUTT_DOWN 5         // кнопка вниз
#define BUTT_LEFT 2         // кнопка влево
#define BUTT_RIGHT 4        // кнопка вправо
#define BUTT_SET 7          // кнопка выбор/игра

// пины подписаны согласно pinout платы, а не надписям на пинах!
// esp8266 - плату выбирал Wemos D1 R1
#elif (MCU_TYPE == 1)
#define LED_PIN 2           // пин ленты
#define BUTT_UP 14          // кнопка вверх
#define BUTT_DOWN 13        // кнопка вниз
#define BUTT_LEFT 0         // кнопка влево
#define BUTT_RIGHT 12       // кнопка вправо
#define BUTT_SET 15         // кнопка выбор/игра

// STM32 (BluePill) - плату выбирал STM32F103C
#elif (MCU_TYPE == 2)
#define LED_PIN PB12         // пин ленты
#define BUTT_UP PA1          // кнопка вверх
#define BUTT_DOWN PA3        // кнопка вниз
#define BUTT_LEFT PA0        // кнопка влево
#define BUTT_RIGHT PA2       // кнопка вправо
#define BUTT_SET PA4         // кнопка выбор/игра
#endif

// ******************************** ДЛЯ РАЗРАБОТЧИКОВ ********************************
#define DEBUG 0
#define NUM_LEDS WIDTH * HEIGHT * SEGMENTS

#define RUNNING_STRING 0
#define CLOCK_MODE 1
#define GAME_MODE 2
#define MADNESS_NOISE 3
#define CLOUD_NOISE 4
#define LAVA_NOISE 5
#define PLASMA_NOISE 6
#define RAINBOW_NOISE 7
#define RAINBOWSTRIPE_NOISE 8
#define ZEBRA_NOISE 9
#define FOREST_NOISE 10
#define OCEAN_NOISE 11
#define SNOW_ROUTINE 12
#define SPARKLES_ROUTINE 13
#define MATRIX_ROUTINE 14
#define STARFALL_ROUTINE 15
#define BALL_ROUTINE 16
#define BALLS_ROUTINE 17
#define RAINBOW_ROUTINE 18
#define RAINBOWDIAGONAL_ROUTINE 19
#define FIRE_ROUTINE 20
#define IMAGE_MODE 21

#if (MCU_TYPE == 1)
#define FASTLED_INTERRUPT_RETRY_COUNT 0
#define FASTLED_ALLOW_INTERRUPTS 0
#include <ESP8266WiFi.h>
#endif

// ****************** ТАЙМИНГИ ЛЕНТЫ WS2812 (STM32) ******************
// ВАЖНО: ничего настраивать не нужно, используется штатный WS2812 из FastLED.
//
// Рабочая конфигурация для этой платы - ровно та, что была в Arduino IDE:
// контроллер WS2812 (chipsets.h) с номиналами C_NS(250), C_NS(625), C_NS(375),
// что на 72 МГц даёт T1=18, T2=45, T3=27 циклов. Библиотека FastLED-stm32patch,
// на которой лента работала, содержит те же самые числа, поэтому штатный WS2812
// воспроизводит проверенное поведение один в один.
//
// Драйвер clockless_arm_stm32.h сам вычитает ADJ=20 из периода и T1+T2, поэтому
// фактические длительности получаются короче номиналов:
//   T0H = T1-ADJ/2 = 8 циклов  (~110 нс)
//   T1H = T1+T2-ADJ = 43 цикла (~600 нс)
//   период = T1+T2+T3-ADJ = 70 циклов (~970 нс)
// Это НОРМАЛЬНО и проверено на реальной ленте.
//
// Не пытайтесь "улучшить" эти числа до паспортных 400/800 нс: у конкретной
// ленты короткий T0H является рабочим, а увеличение T0H до ~300-400 нс
// приводит к тому, что нулевые биты читаются как единичные. В результате
// любой цвет превращается в 0xFFFFFF - лента светится ровным белым.

// ****************** ДИАГНОСТИКА ******************
// 0 - обычная работа прошивки
// 1 - самотест ленты: чистые красный / зелёный / синий / выключено
//     раз в секунду, в обход всей логики эффектов
// 2 - тот же самотест, но сигнал формирует собственный битбэнг-код
//     (см. main.cpp), FastLED не используется
// Режимы 1 и 2 нужны только для отладки ленты, в боевом режиме должен быть 0.
#define LED_DRIVER_TEST 0

// globals, defined in main.cpp
extern CRGB leds[NUM_LEDS];
extern int globalBrightness;
extern byte modeCode;    // 0 бегущая, 1 часы, 2 игры, 3 нойс маднесс и далее, 21 гифка или картинка,
extern int8_t thisMode;
extern bool loadingFlag;
extern bool gamemodeFlag;
extern bool BTcontrol;  // флаг контроля с блютус. Если false - управление с кнопок
extern bool fullTextFlag;
extern uint32_t autoplayTime;
extern uint32_t autoplayTimer;
extern byte breathBrightness;
extern String runningText;
extern String runningText1;
extern String runningText2;
extern byte globalSpeed;
extern uint32_t globalColor;
extern int gameSpeed;
extern int effects_speed;
extern bool mazeMode;
extern byte frameNum;
extern int8_t hrs, mins, secs;
extern bool dotFlag;
extern bool clockSet;

constexpr uint8_t maxDim = (WIDTH > HEIGHT) ? WIDTH : HEIGHT;
