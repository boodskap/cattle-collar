// Plays made-up movements and a pretend accelerometer to the program's logic.
#include "../firmware/cattle_collar/herd_watch.h"
#include "../firmware/cattle_collar/sample_store.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>

#define CHECK(x) do { if (!(x)) { printf("Line %d: %s\n", __LINE__, #x); exit(1); } } while (0)

const float LIMIT = activeMg(5);

struct Cow {
  HerdWatch watch;
  uint32_t now;
  explicit Cow(uint32_t t0) : now(t0) { watch.settle(now); }
  void go(float mg, int minutes) {
    for (int i = 0; i < minutes * 12; i++) {
      now += 5000;
      watch.look(mg, now, LIMIT);
    }
  }
};

void playCow(uint32_t t0) {
  {  // the first minute counts for nothing
    Cow c(t0);
    CHECK(c.watch.activity() == -1);
    c.now += 5000;
    c.watch.look(500, c.now, LIMIT);
    CHECK(c.watch.activity() == -1 && c.watch.stillMinutes() == 0);
  }
  {  // grazes for an hour, then lies and chews, then sleeps
    Cow c(t0);
    c.go(150, 70);
    CHECK(c.watch.activity() == 1000);
    c.go(30, 30);  // chewing: not active, and not still
    CHECK(c.watch.activity() > 450 && c.watch.activity() < 560);
    CHECK(c.watch.stillMinutes() == 0);
    c.go(5, 40);
    CHECK(c.watch.activity() == 0);
    CHECK(c.watch.stillMinutes() == 40 && !c.watch.tooStill(180));
    c.go(5, 139);
    CHECK(!c.watch.tooStill(180));
    c.go(5, 1);
    CHECK(c.watch.tooStill(180) && c.watch.stillMinutes() == 180);
    c.go(30, 1);  // one sign of life ends the alarm
    CHECK(!c.watch.tooStill(180) && c.watch.stillMinutes() == 0);
  }
  {  // on the charger for a day: no alarm, and it starts afresh afterwards
    Cow c(t0);
    c.go(5, 200);
    CHECK(c.watch.tooStill(180));
    c.watch.settle(c.now);
    CHECK(!c.watch.tooStill(180) && c.watch.activity() == -1);
  }
  {  // time without samples counts neither as still nor as lively
    Cow c(t0);
    c.go(5, 100);
    for (int i = 0; i < 24 * 60; i++) c.watch.lost(c.now += 60000);
    CHECK(c.watch.stillMinutes() >= 98 && c.watch.stillMinutes() <= 100);
    CHECK(c.watch.activity() == -1);  // the last hour is unknown
    c.go(150, 10);
    CHECK(c.watch.activity() == 1000);
  }
  {  // still for months, as in a drawer: the alarm stays, also when the clock wraps
    Cow c(t0);
    c.go(5, 60 * 24 * 21);
    CHECK(c.watch.stillMinutes() == 60 * 24 * 21 - 1 && c.watch.tooStill(10080));
    for (int day = 0; day < 60; day++) {
      c.go(5, 60 * 24);
      CHECK(c.watch.tooStill(10080));
    }
    CHECK(c.watch.stillMinutes() == 60 * 24 * 30);
  }
}

// A pretend chip with the registers that the program uses.
struct FakeChip {
  uint8_t reg[128] = {};
  std::deque<int16_t> memory;
  bool dead = false, overrun = false;
  int transfers = 0;
  FakeChip() { reg[store::WHO_AM_I] = 0x6A; }
  bool write(uint8_t name, uint8_t value) {
    if (dead) return false;
    reg[name] = value;
    if (name == store::FIFO_CTRL5 && (value & 7) == 0) { memory.clear(); overrun = false; }
    return true;
  }
  bool read(uint8_t first, uint8_t* data, uint8_t count) {
    if (dead || count > 64) return false;
    transfers++;
    if (first == store::FIFO_STATUS1) {
      const size_t words = memory.size() & 0x7FF;
      data[0] = words & 0xFF;
      data[1] = words >> 8 | (overrun ? 0x40 : 0) | (words ? 0 : 0x10);
      data[2] = data[3] = 0;
    } else if (first == store::FIFO_DATA) {
      CHECK(count % 2 == 0);
      for (int i = 0; i < count; i += 2) {
        CHECK(!memory.empty());
        data[i] = memory.front() & 0xFF;
        data[i + 1] = static_cast<uint16_t>(memory.front()) >> 8;
        memory.pop_front();
      }
    } else {
      memcpy(data, reg + first, count);
    }
    return true;
  }
  void sample(int x, int y, int z) {
    memory.push_back(x);
    memory.push_back(y);
    memory.push_back(z);
    while (memory.size() > 2046) { memory.pop_front(); overrun = true; }
  }
};

void playChip() {
  FakeChip chip;
  CHECK(store::start(chip) && store::healthy(chip));
  int seen = 0, wrong = 0;
  auto take = [&](int16_t x, int16_t y, int16_t z) {
    if (x != seen || y != -seen || z != 8192) wrong++;
    seen++;
  };
  CHECK(store::fetch(chip, take) == 0);
  for (int i = 0; i < 625; i++) chip.sample(i, -i, 8192);  // 50 seconds, as when the radio was busy
  CHECK(store::fetch(chip, take) == 625 && seen == 625 && wrong == 0);
  for (int i = 0; i < 1000; i++) chip.sample(i, -i, 8192);
  CHECK(store::fetch(chip, take) == -1);  // it ran over
  CHECK(store::start(chip));
  CHECK(store::fetch(chip, take) == 0);
  chip.reg[store::CTRL1_XL] = 0;  // it lost its settings
  CHECK(!store::healthy(chip));
  chip.dead = true;
  CHECK(!store::start(chip) && store::fetch(chip, take) == -1 && !store::healthy(chip));
  FakeChip other;
  other.reg[store::WHO_AM_I] = 0x33;
  CHECK(!store::start(other));
}

void measureWindows() {
  Window w;
  srand(1);
  // Lying still in any position, with the chip's own noise of a few thousandths of g
  for (int i = 0; i < WINDOW_SAMPLES; i++) w.add(5000 + rand() % 41 - 20, -4000 + rand() % 41 - 20, 5100 + rand() % 41 - 20);
  CHECK(w.full() && w.shakeMg(store::MG_PER_STEP) < STILL_MG / 2);
  CHECK(fabsf(w.gravityMg(store::MG_PER_STEP) - 998) < 5);
  w.clear();
  // Head going up and down by 0.2 g once a second
  for (int i = 0; i < WINDOW_SAMPLES; i++) w.add(static_cast<int16_t>(200 / store::MG_PER_STEP * sinf(i * 6.2832f / 12.5f)), 0, 8197);
  const float shake = w.shakeMg(store::MG_PER_STEP);
  CHECK(shake > 135 && shake < 148);
  CHECK(shake > LIMIT);
  w.clear();
  // The hardest knocks, at the end of the scale, don't overflow
  for (int i = 0; i < WINDOW_SAMPLES; i++) w.add(i % 2 ? 32767 : -32768, i % 2 ? -32768 : 32767, i % 2 ? 32767 : -32768);
  CHECK(w.shakeMg(store::MG_PER_STEP) > 6900 && w.shakeMg(store::MG_PER_STEP) < 6950);
  w.clear();
  for (int i = 0; i < WINDOW_SAMPLES; i++) w.add(0, 0, 0);  // a broken chip
  CHECK(w.gravityMg(store::MG_PER_STEP) < 500);
  for (int s = 1; s < 10; s++) CHECK(activeMg(s) > activeMg(s + 1));
  CHECK(activeMg(0) == activeMg(1) && activeMg(99) == activeMg(10) && activeMg(10) > STILL_MG);
}

int main() {
  playCow(0);
  playCow(0xFFFFFFFF - 3600000);  // the clock wraps an hour later
  playChip();
  measureWindows();
  puts("All good.");
}
