// Medicine box reminder: Seeed XIAO nRF52840 + Wio-SX1262 + a magnetic contact under the lid's
// magnet. When the box was not opened for too long it beeps and flashes, and tells the home
// receiver or a LoRaWAN gateway. It also tells when the box is opened, shut or left open.
//
// This is a convenience and not a medical device. It can miss an opening, and an opened box does
// not prove that a medicine was taken.
//
// Watching the lid is in contact_watch.h, which other products share, and the waiting in
// dose_timer.h. Sleeping, radio, LoRaWAN and settings are in sensor_node.h, which all share.
#include "sensor_node.h"

#include "contact_watch.h"
#include "dose_timer.h"

constexpr uint8_t PIN_LID = D7;     // 1 k and the contact to GND
constexpr uint8_t PIN_BUZZER = D6;  // 470 ohm and a passive piezo buzzer to GND
constexpr uint8_t PIN_LIGHT = D0;   // 470 ohm and an LED to GND

ContactWatch lid(PIN_LID);
DoseTimer timer;
uint32_t flashedAt = 0;
uint32_t opensAnswered = 0;  // openings that were checked for a low battery
uint16_t silentBefore = 0;  // LoRaWAN: reports without a word from the network
bool askedNetwork = false;

void light(bool on) { digitalWrite(PIN_LIGHT, on ? HIGH : LOW); }

void beep(uint16_t hz, uint32_t ms) {
  const uint16_t top = 2000000UL / hz;
  HwPWM2.setClockDiv(PWM_PRESCALER_PRESCALER_DIV_8);  // 2 MHz
  HwPWM2.setMaxValue(top);
  HwPWM2.addPin(PIN_BUZZER);
  HwPWM2.begin();
  HwPWM2.writePin(PIN_BUZZER, top / 2, false);
  delay(ms);
  HwPWM2.stop();
  HwPWM2.removePin(PIN_BUZZER);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);
}

void look() {
  lid.look(setting(sensorlink::kDoorDelayMin) * 60000UL);
  timer.look(millis(), lid.opens(), setting(sensorlink::kExpectedHours) * 3600000UL);
}

// The reminder at the box. It needs no receiver.
void remind() {
  if (!timer.missed()) return;
  if (timer.remind(BEEP_EVERY_MS, MOST_BEEPS) && setting(sensorlink::kBuzzer)) {
    light(true);
    // The buzzer is loudest near 4000 Hz. Many older people hear the lower tone better.
    for (int i = 0; i < 3; i++) {
      beep(2000, 150);
      beep(4000, 150);
      delay(200);
    }
    light(false);
  }
  if (millis() - flashedAt >= FLASH_EVERY_MS) {
    flashedAt = millis();
    light(true);
    delay(FLASH_MS);
    light(false);
  }
}

// Says at the box that the battery is low, each time that it is opened: then somebody is there.
// Without this, a box without a receiver would fall silent one day and nobody would know.
void tellLowBattery() {
  if (lid.opens() == opensAnswered) return;
  opensAnswered = lid.opens();
  if (readBatteryMv() >= BATTERY_SAVE_MV) return;
  light(true);
  if (setting(sensorlink::kBuzzer)) {
    beep(1500, 500);
  } else {
    delay(500);
  }
  delay(1000);
  light(false);
}

void prepareSensor() {
  pinMode(PIN_LIGHT, OUTPUT);
  light(false);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);
}

// sensor_node.h asks this every SLEEP_STEP_MS while the box sleeps.
bool reportNow() {
  look();
  tellLowBattery();
  if (readBatteryMv() < BATTERY_STOP_MV) return false;
  remind();
  return lid.news() || timer.news();
}

void measure(sensorlink::Report& report, float) {
  look();
  lid.sending();
  timer.sending();
  report.values.add(sensorlink::kMissed, timer.missed());
  report.values.add(sensorlink::kOpen, lid.isOpen());
  report.values.add(sensorlink::kLeftOpen, lid.leftOpen());
  report.values.add(sensorlink::kCount, lid.opens());
  // Over LoRaWAN a sent message says nothing about whether it arrived. So ask the network to
  // answer when a missed opening has to be told.
  askedNetwork = settings.link == kLorawan && timer.news();
  if (askedNetwork) {
    silentBefore = silentUplinks;
    silentUplinks = LINK_CHECK_EVERY;
  }
}

void reported(bool delivered) {
  bool heard = delivered;
  if (askedNetwork) {
    heard = delivered && silentUplinks == 1;  // sensor_node.h sets it to 1 when the network answered
    if (!heard) silentUplinks = silentBefore + 1;
    askedNetwork = false;
  }
  lid.sent(delivered);
  timer.sent(heard);
}

void setup() { beginNode(); }
void loop() { runNode(); }
