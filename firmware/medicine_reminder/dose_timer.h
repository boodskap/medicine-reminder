// Times how long ago the medicine box was opened, and says when that is too long. The box has no
// clock, so it can't know the time of day. It knows nothing about the radio, the lid or the buzzer.
#pragma once
#include <stdint.h>

class DoseTimer {
 public:
  // Call it often. opens: how often the lid was opened so far. A change starts the wait again.
  // The wait also starts when the battery is put in.
  void look(uint32_t nowMs, uint32_t opens, uint32_t longestMs) {
    if (!known_ || opens != opens_) {
      known_ = true;
      opens_ = opens;
      waitedMs_ = 0;
    } else {
      // A step is never longer than a radio round. The limit is for the jump that the board's
      // clock makes every seven weeks.
      const uint32_t step = nowMs - lookedAt_;
      if (waitedMs_ < kLongest) waitedMs_ += step < kLongestStep ? step : kLongestStep;
    }
    lookedAt_ = nowMs;
    missed_ = waitedMs_ >= longestMs;
    overdueMs_ = missed_ ? waitedMs_ - longestMs : 0;
    if (!missed_) reminders_ = 0;
  }

  bool missed() const { return missed_; }

  // True each time that it is time to beep: at once when the box is overdue, then every everyMs,
  // and at most `most` times.
  bool remind(uint32_t everyMs, uint8_t most) {
    if (!missed_ || reminders_ >= most || overdueMs_ < reminders_ * everyMs) return false;
    // After a shorter wait was set, only one beep is due, and not all that would have been.
    while (reminders_ < most && overdueMs_ >= reminders_ * everyMs) reminders_++;
    return true;
  }

  // As in contact_watch.h: news() until the receiver has heard the latest
  bool news() const { return missed_ != told_; }
  void sending() { onItsWay_ = missed_; }
  void sent(bool arrived) {
    if (arrived) told_ = onItsWay_;
  }

 private:
  static constexpr uint32_t kLongest = 0x7FFFFFFF, kLongestStep = 60000;

  bool known_ = false, missed_ = false, onItsWay_ = false, told_ = false;
  uint32_t opens_ = 0, waitedMs_ = 0, overdueMs_ = 0, lookedAt_ = 0;
  uint8_t reminders_ = 0;
};
