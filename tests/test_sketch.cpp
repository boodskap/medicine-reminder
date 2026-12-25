// Runs the sketch itself against a pretend medicine box. Runs on a computer: tests/run.sh
#include <cstdio>

#include "medicine_reminder.ino"

uint32_t fakeMs = 0;
bool fakePullUp = false;
uint16_t fakeBatteryMv = 4000;
int32_t fakeHours = -1, fakeOpenMin = -1, fakeBuzzer = -1;
int fakeBeeps = 0, fakeFlashes = 0;
FakePwm HwPWM2;
FakeSettings settings;
uint16_t silentUplinks = 0;
static bool networkThere = true;
static bool shut = true;
bool fakeMagnetNear() { return shut; }

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

constexpr uint32_t kMinute = 60000, kHour = 3600000;
static bool receiverThere = true;
static int early = 0;
static sensorlink::Report last;
static void round() {
  last = sensorlink::Report();
  measure(last, 25);
  delay(400);  // the radio
  // As in sensor_node.h: over LoRaWAN sending always works, and only an answer proves anything
  if (settings.link == kLorawan) {
    silentUplinks = silentUplinks == LINK_CHECK_EVERY && networkThere ? 1 : silentUplinks + 1;
    reported(true);
  } else {
    reported(receiverThere);
  }
}
// Sleeps as sensor_node.h does, and sends an early report at once.
static void sleepMs(uint32_t ms) {
  const uint32_t start = millis();
  while (millis() - start < ms) {
    if (reportNow()) {
      early++;
      round();
    }
    CHECK(!fakePullUp);  // never left on: it would drain the battery
    delay(SLEEP_STEP_MS);
  }
}
static void openFor(uint32_t ms) {
  shut = false;
  sleepMs(ms);
  shut = true;
  sleepMs(2000);
}
static bool says(bool missed, bool open, bool leftOpen, int count) {
  return last.values.count == 4 && last.values.list[0].code == sensorlink::kMissed && last.values.get(sensorlink::kMissed, -1) == missed &&
         last.values.get(sensorlink::kOpen, -1) == open && last.values.get(sensorlink::kLeftOpen, -1) == leftOpen &&
         last.values.get(sensorlink::kCount, -1) == count;
}
static void forget() { early = fakeBeeps = fakeFlashes = 0; }

int main() {
  setup();
  round();
  CHECK(says(false, false, false, 0));

  // Opened once a day, a little late or early: quiet
  for (int day = 0; day < 3; day++) {
    sleepMs(day % 2 ? 23 * kHour : 25 * kHour);
    openFor(20000);
    CHECK(says(false, false, false, day + 1));
  }
  CHECK(early == 6 && fakeBeeps == 0 && fakeFlashes == 0);

  // Forgotten: nothing until 26 hours after the last opening, then told once, with beeps
  forget();
  sleepMs(26 * kHour - 2 * kMinute);
  CHECK(early == 0 && fakeBeeps == 0 && fakeFlashes == 0);
  sleepMs(3 * kMinute);
  CHECK(early == 1 && says(true, false, false, 3) && fakeBeeps == 6 && fakeFlashes > 5);
  sleepMs(10 * kMinute);
  CHECK(early == 1 && fakeBeeps == 12);
  // The beeps end after two hours, and the light goes on
  sleepMs(5 * kHour);
  CHECK(early == 1 && fakeBeeps == 12 * 6);
  fakeFlashes = 0;
  sleepMs(kMinute);
  CHECK(fakeFlashes >= 12 && fakeFlashes <= 16);

  // Opened at last: quiet at once, and the receiver knows
  forget();
  openFor(20000);
  CHECK(early == 2 && says(false, false, false, 4) && fakeBeeps == 0 && fakeFlashes == 0);
  sleepMs(25 * kHour);
  CHECK(early == 2 && fakeBeeps == 0);

  // The next one that is forgotten beeps again. Without the receiver too, and it is told later
  forget();
  receiverThere = false;
  sleepMs(kHour + 15 * kMinute);
  CHECK(fakeBeeps == 12);
  receiverThere = true;
  sleepMs(2000);
  CHECK(says(true, false, false, 4));

  // Switched to silent: only the light
  fakeBuzzer = 0;
  forget();
  sleepMs(kHour);
  CHECK(fakeBeeps == 0 && fakeFlashes > 100);
  fakeBuzzer = -1;

  // Left open: warned after ten minutes. The wait counts from the opening, not from the shutting
  shut = false;
  forget();
  sleepMs(9 * kMinute);
  CHECK(early == 1 && says(false, true, false, 5));
  sleepMs(2 * kMinute);
  CHECK(early == 2 && says(false, true, true, 5));
  sleepMs(26 * kHour);
  CHECK(early == 3 && says(true, true, true, 5));  // an open lid can't tell the next opening
  shut = true;
  sleepMs(2000);
  CHECK(says(true, false, false, 5));  // shutting it is not an opening
  openFor(3000);
  CHECK(says(false, false, false, 6));

  // Twice a day, set from far away. If that makes it overdue, it beeps once and not for all the past
  sleepMs(20 * kHour);
  forget();
  fakeHours = 14;
  sleepMs(kMinute);
  CHECK(early == 1 && says(true, false, false, 6) && fakeBeeps == 6);
  fakeHours = 26;
  sleepMs(2000);
  CHECK(early == 2 && says(false, false, false, 6));

  // The longest wait
  fakeHours = 72;
  openFor(3000);
  forget();
  sleepMs(72 * kHour - kMinute);
  CHECK(early == 0);
  sleepMs(2 * kMinute);
  CHECK(early == 1 && says(true, false, false, 7));
  fakeHours = -1;
  openFor(3000);

  // The board's clock goes back to 0 at 4194303999 ms: that is not a missed medicine
  sleepMs(kHour);
  fakeMs = 4194303000u;
  sleepMs(500);
  fakeMs = 0;
  forget();
  sleepMs(24 * kHour);
  CHECK(early == 0 && fakeBeeps == 0);
  sleepMs(kHour + kMinute);
  CHECK(early == 1 && says(true, false, false, 8));
  openFor(3000);

  // LoRaWAN: a missed medicine is told again until the network has answered
  settings.link = kLorawan;
  networkThere = false;
  sleepMs(26 * kHour + kMinute);
  forget();
  sleepMs(kMinute);
  CHECK(early > 50);  // the real sensor_node.h spaces these out
  networkThere = true;
  sleepMs(2000);
  forget();
  sleepMs(kMinute);
  CHECK(early == 0 && says(true, false, false, 9));
  openFor(3000);
  settings.link = kHomeReceiver;

  // A low battery is told at the box, once for each opening, and it still reminds
  fakeBatteryMv = 3500;
  forget();
  openFor(20000);
  CHECK(fakeBeeps == 1 && fakeFlashes == 1);
  fakeBuzzer = 0;
  openFor(20000);
  CHECK(fakeBeeps == 1 && fakeFlashes == 2);
  fakeBuzzer = -1;
  sleepMs(26 * kHour + kMinute);
  CHECK(fakeBeeps == 7);
  openFor(3000);

  // An empty battery sends nothing and doesn't beep
  fakeBatteryMv = 3200;
  forget();
  sleepMs(27 * kHour);
  CHECK(early == 0 && fakeBeeps == 0 && fakeFlashes == 0);

  std::printf(failures ? "%d checks failed\n" : "All medicine box checks passed\n", failures);
  return failures != 0;
}
