// Just enough of Arduino to run the sketch on a computer. Time passes only in delay().
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

enum { LOW, HIGH, INPUT, OUTPUT, INPUT_PULLUP, INPUT_PULLDOWN, D0 = 0, D6 = 6, D7 = 7 };
enum { PWM_PRESCALER_PRESCALER_DIV_8 };
extern int fakeBeeps, fakeFlashes;
extern uint32_t fakeMs;
extern bool fakePullUp;
bool fakeMagnetNear();  // asked at every reading, so that a test can make the contact chatter
inline uint32_t millis() { return fakeMs; }
inline void delay(uint32_t ms) { fakeMs += ms; }
inline void delayMicroseconds(uint32_t) {}
inline void pinMode(uint8_t pin, uint8_t mode) { if (pin == D7) fakePullUp = mode == INPUT_PULLUP; }
inline int digitalRead(uint8_t pin) { return pin == D7 && fakePullUp && !fakeMagnetNear() ? HIGH : LOW; }
inline void digitalWrite(uint8_t pin, uint8_t level) { if (pin == D0 && level == HIGH) fakeFlashes++; }

struct FakePwm {
  void setClockDiv(int) {}
  void setMaxValue(uint16_t) {}
  void addPin(uint8_t) {}
  void begin() {}
  void writePin(uint8_t, uint16_t, bool) { fakeBeeps++; }
  void stop() {}
  void removePin(uint8_t) {}
};
extern FakePwm HwPWM2;
