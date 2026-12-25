// Watches a door contact: a reed switch that its magnet closes. For anything that opens and
// shuts: a door, a gate, a letterbox, a medicine box. It keeps the time that it has been open,
// counts the openings, and says when there is something new to report. It knows nothing about
// the radio.
#pragma once
#include <Arduino.h>
#include <stdint.h>

class ContactWatch {
 public:
  // The contact goes between this pin and GND, with 1 k in one wire.
  explicit ContactWatch(uint8_t pin) : pin_(pin) {}

  // Looks at the contact. Call it often. leftOpenMs: open for this long is too long, 0 for never.
  void look(uint32_t leftOpenMs) {
    const uint32_t now = millis();
    const bool open = settled();
    if (!known_) {
      known_ = true;  // already open at power-up is not an opening
    } else if (open && !now_.open) {
      now_.opens++;
    } else {
      // A step is never longer than a radio round. The limit is for the jump that the board's
      // clock makes every seven weeks.
      const uint32_t step = now - lookedAt_;
      if (open && openMs_ < kLongest) openMs_ += step < kLongestStep ? step : kLongestStep;
    }
    if (!open) openMs_ = 0;
    now_.open = open;
    now_.leftOpen = open && leftOpenMs > 0 && openMs_ >= leftOpenMs;
    lookedAt_ = now;
  }

  bool isOpen() const { return now_.open; }
  bool leftOpen() const { return now_.leftOpen; }
  uint32_t opens() const { return now_.opens; }  // since power-up

  // True while the receiver has not heard the latest. An opening that was over before it could
  // be reported counts too.
  bool news() const { return !everTold_ || !(now_ == told_); }

  // Call sending() when a report is made up, and sent() when it is known whether it arrived.
  void sending() { onItsWay_ = now_; }
  void sent(bool arrived) {
    if (!arrived) return;
    told_ = onItsWay_;
    everTold_ = true;
  }

 private:
  static constexpr uint32_t kLongest = 0x7FFFFFFF, kLongestStep = 60000;

  struct State {
    bool open = false, leftOpen = false;
    uint32_t opens = 0;
    bool operator==(const State& o) const { return open == o.open && leftOpen == o.leftOpen && opens == o.opens; }
  };

  bool readOpen() const {
    // The pull-up is on for a moment only: through a closed contact it would drain the battery.
    pinMode(pin_, INPUT_PULLUP);
    delayMicroseconds(50);
    const bool open = digitalRead(pin_) == HIGH;
    pinMode(pin_, INPUT_PULLDOWN);  // no current either way, and never floating
    return open;
  }

  // A change counts only if it lasts, because a reed switch chatters when a door bangs.
  bool settled() const {
    const bool open = readOpen();
    if (known_ && open == now_.open) return open;
    for (int i = 0; i < 3; i++) {
      delay(15);
      if (readOpen() != open) return known_ ? now_.open : true;
    }
    return open;
  }

  const uint8_t pin_;
  bool known_ = false, everTold_ = false;
  State now_, onItsWay_, told_;
  uint32_t openMs_ = 0, lookedAt_ = 0;
};
