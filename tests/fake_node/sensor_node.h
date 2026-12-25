// Stands in for the shared sensor_node.h: settings, a battery, and no radio.
#pragma once
#include "Arduino.h"
#include "config.h"
#include "sensor_link.h"

void prepareSensor();
void measure(sensorlink::Report& report, float chipC);
bool reportNow();
void reported(bool delivered);

enum Link : uint8_t { kHomeReceiver = 0, kLorawan = 1 };
struct FakeSettings { uint8_t link = kHomeReceiver; };
extern FakeSettings settings;
extern uint16_t silentUplinks;
constexpr uint16_t LINK_CHECK_EVERY = 24;

extern uint16_t fakeBatteryMv;
extern int32_t fakeHours, fakeOpenMin, fakeBuzzer;  // -1: as in config.h
inline uint16_t readBatteryMv() { return fakeBatteryMv; }
inline int32_t setting(uint8_t code) {
  if (code == sensorlink::kExpectedHours && fakeHours >= 0) return fakeHours;
  if (code == sensorlink::kDoorDelayMin && fakeOpenMin >= 0) return fakeOpenMin;
  if (code == sensorlink::kBuzzer && fakeBuzzer >= 0) return fakeBuzzer;
  for (const sensorlink::Item& i : PRODUCT_SETTINGS) if (i.code == code) return i.value;
  return 0;
}
inline void beginNode() { prepareSensor(); }
inline void runNode() {}
