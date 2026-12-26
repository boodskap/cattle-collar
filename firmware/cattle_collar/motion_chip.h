// Power and wires of the accelerometer that is built into the Seeed XIAO nRF52840 Sense.
#pragma once
#include <Arduino.h>
#include <Wire.h>

struct MotionChip {
  static constexpr uint8_t ADDRESS = 0x6A;

  void powerOn() {
    // The pin feeds the chip directly, so it needs its strong setting.
    nrf_gpio_cfg(g_ADigitalPinMap[PIN_LSM6DS3TR_C_POWER], NRF_GPIO_PIN_DIR_OUTPUT, NRF_GPIO_PIN_INPUT_DISCONNECT, NRF_GPIO_PIN_NOPULL, NRF_GPIO_PIN_H0H1, NRF_GPIO_PIN_NOSENSE);
    nrf_gpio_pin_set(g_ADigitalPinMap[PIN_LSM6DS3TR_C_POWER]);
    delay(25);  // it needs 15 ms to start
  }
  void powerOff() {
    Wire1.end();
    // Nothing may feed the chip through its data lines while it is off.
    nrf_gpio_cfg_default(g_ADigitalPinMap[PIN_WIRE1_SDA]);
    nrf_gpio_cfg_default(g_ADigitalPinMap[PIN_WIRE1_SCL]);
    nrf_gpio_pin_clear(g_ADigitalPinMap[PIN_LSM6DS3TR_C_POWER]);
  }
  // The wires draw current while they are in use, so they are opened only for a fetch.
  void open() {
    Wire1.begin();
    Wire1.setClock(400000);
  }
  void close() { Wire1.end(); }

  bool write(uint8_t name, uint8_t value) {
    Wire1.beginTransmission(ADDRESS);
    Wire1.write(name);
    Wire1.write(value);
    return Wire1.endTransmission() == 0;
  }
  bool read(uint8_t first, uint8_t* data, uint8_t count) {
    Wire1.beginTransmission(ADDRESS);
    Wire1.write(first);
    if (Wire1.endTransmission(false) != 0 || Wire1.requestFrom(ADDRESS, count) != count) return false;
    for (uint8_t i = 0; i < count; i++) data[i] = Wire1.read();
    return true;
  }
};
