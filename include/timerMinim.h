#pragma once
#include "config.h"

class timerMinim
{
  public:
    timerMinim(uint32_t interval);				// объявление таймера с указанием интервала
    void setInterval(uint32_t interval);	// установка интервала работы таймера
    bool isReady();						// возвращает true, когда пришло время. Сбрасывается в false сам (AUTO) или вручную (MANUAL)
    void reset();							// ручной сброс таймера на установленный интервал

  private:
    uint32_t _timer = 0;
    uint32_t _interval = 0;
};

inline timerMinim::timerMinim(uint32_t interval) {
  _interval = interval;
  _timer = millis();
}

inline void timerMinim::setInterval(uint32_t interval) {
  _interval = interval;
}

inline bool timerMinim::isReady() {
  if ((long)millis() - _timer >= _interval) {
    _timer = millis();
    return true;
  } else {
    return false;
  }
}

inline void timerMinim::reset() {
  _timer = millis();
}

extern timerMinim effectTimer;
extern timerMinim gameTimer;
extern timerMinim scrollTimer;
extern timerMinim idleTimer;
extern timerMinim changeTimer;
extern timerMinim halfsecTimer;