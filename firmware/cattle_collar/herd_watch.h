// Turns acceleration samples from a cow's neck into three plain answers, without any Arduino code,
// so that it can be tested on a computer: how active it was, how long it has been still, and
// whether that is too long. It says nothing about health.
#pragma once
#include <math.h>
#include <stdint.h>

constexpr int WINDOW_SAMPLES = 62;    // about 5 seconds at 12.5 samples a second
// rough: nobody has measured these on an animal yet. Record real cows first, and then set them.
constexpr float STILL_MG = 15;        // below this, not even chewing or a turn of the head is felt
constexpr uint32_t SETTLE_MS = 60000; // after power-up or charging, before anything counts
constexpr int SLOTS = 12;             // activity covers the last 12 slots of 5 minutes: an hour
constexpr uint32_t SLOT_MS = 300000;
constexpr uint32_t MOST_STILL_MS = 30UL * 86400000;  // the count stops here, before the clock wraps after 49 days

// How much the neck has to shake to count as active, in thousandths of g, for a sensitivity of 1 to 10.
inline float activeMg(int32_t sensitivity) {
  static const float limits[10] = {300, 220, 160, 120, 90, 70, 55, 45, 36, 28};
  return limits[sensitivity < 1 ? 0 : sensitivity > 10 ? 9 : sensitivity - 1];
}

// One window of samples: how far they spread around their own average in all three directions
// together. Gravity is the same in every sample, so it drops out, however the collar hangs.
class Window {
 public:
  void add(int16_t x, int16_t y, int16_t z) {
    const int32_t v[3] = {x, y, z};
    for (int i = 0; i < 3; i++) {
      sum_[i] += v[i];
      squares_[i] += static_cast<int64_t>(v[i]) * v[i];
    }
    count_++;
  }
  bool full() const { return count_ >= WINDOW_SAMPLES; }
  void clear() { *this = Window(); }
  float shakeMg(float mgPerStep) const {
    if (!count_) return 0;
    int64_t spread = 0;  // count² times the variance, so that nothing is rounded
    for (int i = 0; i < 3; i++) spread += squares_[i] * count_ - sum_[i] * sum_[i];
    return sqrtf(static_cast<float>(spread)) / count_ * mgPerStep;
  }
  // The average size of the acceleration. On anything that isn't falling it is close to 1000.
  float gravityMg(float mgPerStep) const {
    if (!count_) return 0;
    float square = 0;
    for (int i = 0; i < 3; i++) {
      const float mean = static_cast<float>(sum_[i]) / count_ * mgPerStep;
      square += mean * mean;
    }
    return sqrtf(square);
  }

 private:
  int64_t sum_[3] = {}, squares_[3] = {};
  int32_t count_ = 0;
};

class HerdWatch {
 public:
  // Starts again: after power-up, and for as long as it is on the charger.
  void settle(uint32_t now) {
    *this = HerdWatch();
    settling_ = true;
    settleFrom_ = lastMove_ = slotFrom_ = lastLook_ = now;
  }

  // One window has been measured.
  void look(float shakeMg, uint32_t now, float activeLimitMg) {
    turnSlots(now);
    lastLook_ = now;
    if (settling_) {
      lastMove_ = now;
      if (now - settleFrom_ < SETTLE_MS) return;
      settling_ = false;
    }
    if (shakeMg >= STILL_MG) lastMove_ = now;
    else if (now - lastMove_ > MOST_STILL_MS) lastMove_ = now - MOST_STILL_MS;
    all_[0]++;
    if (shakeMg >= activeLimitMg) active_[0]++;
  }

  // Nothing could be measured for a while. That time must not look like a cow that lies still.
  void lost(uint32_t now) {
    turnSlots(now);
    lastMove_ += now - lastLook_;
    lastLook_ = now;
  }

  // The share of the last hour that it was active, in tenths of a percent, or -1 before there is any.
  int32_t activity() const {
    uint32_t all = 0, active = 0;
    for (int i = 0; i < SLOTS; i++) {
      all += all_[i];
      active += active_[i];
    }
    return all ? static_cast<int32_t>((active * 1000 + all / 2) / all) : -1;
  }

  uint32_t stillMinutes() const { return (lastLook_ - lastMove_) / 60000; }
  bool tooStill(int32_t alarmMinutes) const { return !settling_ && alarmMinutes > 0 && stillMinutes() >= static_cast<uint32_t>(alarmMinutes); }

 private:
  void turnSlots(uint32_t now) {
    for (int turns = 0; now - slotFrom_ >= SLOT_MS; turns++) {
      if (turns >= SLOTS) {  // so long ago that all is empty anyway
        slotFrom_ = now;
        break;
      }
      for (int i = SLOTS - 1; i > 0; i--) {
        all_[i] = all_[i - 1];
        active_[i] = active_[i - 1];
      }
      all_[0] = active_[0] = 0;
      slotFrom_ += SLOT_MS;
    }
  }

  uint16_t all_[SLOTS] = {}, active_[SLOTS] = {};  // windows in each slot, the newest first
  uint32_t slotFrom_ = 0, lastMove_ = 0, lastLook_ = 0, settleFrom_ = 0;
  bool settling_ = false;
};
