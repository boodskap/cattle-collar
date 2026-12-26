// Lets the accelerometer (LSM6DS3TR-C) of the Seeed XIAO nRF52840 Sense measure all the time in its
// low-power mode and keep the samples in its own memory (FIFO), while the processor sleeps. They
// are fetched every few seconds. The memory holds 682 samples, 54 seconds, so nothing is lost while
// the radio is busy. It knows nothing about cows and nothing about Arduino: Bus does the talking.
#pragma once
#include <stddef.h>
#include <stdint.h>

namespace store {

constexpr uint8_t FIFO_CTRL3 = 0x08, FIFO_CTRL4 = 0x09, FIFO_CTRL5 = 0x0A, WHO_AM_I = 0x0F, CTRL1_XL = 0x10, CTRL3_C = 0x12, CTRL6_C = 0x15;
constexpr uint8_t FIFO_STATUS1 = 0x3A, FIFO_DATA = 0x3E;
constexpr uint8_t ITS_NAME = 0x6A;
constexpr uint8_t ACCEL_12HZ_4G = 0x18, LOW_POWER = 0x10, KEEP_12HZ = 0x0E;
constexpr float MG_PER_STEP = 0.122f;  // in the range of 4 g
constexpr uint8_t AT_ONCE = 10;        // samples in one transfer: 60 bytes, the Wire library takes 64

// Starts measuring with an empty memory. The chip must have power already.
template <class Bus>
bool start(Bus& bus) {
  uint8_t name = 0;
  return bus.read(WHO_AM_I, &name, 1) && name == ITS_NAME &&
         bus.write(CTRL3_C, 0x44) &&              // whole samples only, and read several registers in a row
         bus.write(CTRL6_C, LOW_POWER) &&
         bus.write(CTRL1_XL, ACCEL_12HZ_4G) &&    // 12.5 samples a second, up to 4 g
         bus.write(FIFO_CTRL5, 0) &&              // empties the memory
         bus.write(FIFO_CTRL3, 0x01) &&           // keep every sample of the accelerometer
         bus.write(FIFO_CTRL4, 0) &&              // and nothing else
         bus.write(FIFO_CTRL5, KEEP_12HZ);        // when it is full, the oldest go
}

// Whether it still has the settings of start(). After a short loss of power it would not.
template <class Bus>
bool healthy(Bus& bus) {
  uint8_t name = 0, speed = 0, keep = 0;
  return bus.read(WHO_AM_I, &name, 1) && name == ITS_NAME && bus.read(CTRL1_XL, &speed, 1) && speed == ACCEL_12HZ_4G &&
         bus.read(FIFO_CTRL5, &keep, 1) && keep == KEEP_12HZ;
}

// Hands every stored sample to take(x, y, z), the oldest first, and returns how many there were.
// Returns -1 if the chip doesn't answer or its memory ran over: call start() again then.
template <class Bus, class Take>
int fetch(Bus& bus, Take take) {
  uint8_t status[4];
  if (!bus.read(FIFO_STATUS1, status, sizeof(status))) return -1;
  if (status[1] & 0x40) return -1;                                // ran over: x, y and z may be mixed up
  const int samples = ((status[1] & 0x07) << 8 | status[0]) / 3;  // it counts x, y and z singly
  if (!samples) return 0;
  if ((status[2] | (status[3] & 0x03)) != 0) return -1;           // the next one is not an x
  for (int done = 0; done < samples;) {
    uint8_t raw[AT_ONCE * 6];
    const int now = samples - done < AT_ONCE ? samples - done : AT_ONCE;
    if (!bus.read(FIFO_DATA, raw, static_cast<uint8_t>(now * 6))) return -1;
    for (int i = 0; i < now; i++) {
      const uint8_t* r = raw + 6 * i;
      take(static_cast<int16_t>(r[0] | r[1] << 8), static_cast<int16_t>(r[2] | r[3] << 8), static_cast<int16_t>(r[4] | r[5] << 8));
    }
    done += now;
  }
  return samples;
}

}  // namespace store
