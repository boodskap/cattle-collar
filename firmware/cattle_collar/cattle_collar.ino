// Cattle activity collar: tells the home receiver or a LoRaWAN gateway how active a cow was in the
// last hour and how long it has been still. It does not diagnose anything. For a Seeed XIAO nRF52840
// Sense, whose accelerometer is built in, with a Wio-SX1262 radio.
#include "sensor_node.h"

#include "herd_watch.h"
#include "motion_chip.h"
#include "sample_store.h"

constexpr uint32_t CHECK_EVERY_MS = 600000;  // how often the accelerometer's settings are checked
constexpr uint32_t RETRY_MS = 60000;         // a chip that doesn't answer is started again after this time
constexpr uint32_t SILENT_MS = 60000;        // no sample for this long is a fault
constexpr uint32_t FAULT_AFTER_MS = 300000;  // this long without good samples is told

struct State {
  bool tooStill, fault;
  bool operator!=(const State& o) const { return tooStill != o.tooStill || fault != o.fault; }
};

HerdWatch watch;
MotionChip chip;
Window window;
State sent = {}, told = {};  // what the last report said, and what is known to have arrived
bool measuring = false;
uint32_t lastGood = 0, lastStart = 0, lastCheck = 0;

bool sensorFault() { return millis() - lastGood >= FAULT_AFTER_MS; }

State stateNow() { return {!sensorFault() && watch.tooStill(setting(sensorlink::kStillAlarmMin)), sensorFault()}; }

void startMeasuring() {
  lastStart = lastCheck = millis();
  window.clear();
  chip.powerOff();  // a chip that hangs starts afresh
  delay(5);
  chip.powerOn();
  chip.open();
  measuring = store::start(chip);
  chip.close();
  if (!measuring) chip.powerOff();
}

void takeSample(int16_t x, int16_t y, int16_t z) {
  window.add(x, y, z);
  if (!window.full()) return;
  const float shake = window.shakeMg(store::MG_PER_STEP), gravity = window.gravityMg(store::MG_PER_STEP);
  window.clear();
  // A chip that feels no gravity is broken. Its samples would look like a cow that lies still.
  if (gravity < 500 || gravity > 2000) return;
  lastGood = millis();
  watch.look(shake, lastGood, activeMg(setting(sensorlink::kSensitivity)));
}

void fetchSamples() {
  const uint32_t now = millis();
  if (!measuring) {
    if (now - lastStart >= RETRY_MS) startMeasuring();
  } else {
    chip.open();
    bool good = store::fetch(chip, takeSample) >= 0;
    if (good && now - lastCheck >= CHECK_EVERY_MS) {
      lastCheck = now;
      good = store::healthy(chip);
    }
    chip.close();
    if (!good || (now - lastGood >= SILENT_MS && now - lastStart >= SILENT_MS)) startMeasuring();
  }
  if (now - lastGood >= SILENT_MS) watch.lost(now);
}

bool onCharger() { return NRF_POWER->USBREGSTATUS & POWER_USBREGSTATUS_VBUSDETECT_Msk; }

void prepareSensor() {
  // Charge at 100 mA in place of 50, so that the cell is full after a day on the charger.
  pinMode(PIN_CHARGING_CURRENT, OUTPUT);
  digitalWrite(PIN_CHARGING_CURRENT, LOW);
  pinMode(PIN_PDM_PWR, OUTPUT);  // the board's microphone is never used, so it stays off
  digitalWrite(PIN_PDM_PWR, LOW);
  lastGood = millis();
  watch.settle(lastGood);
  startMeasuring();
}

// sensor_node.h asks this every SLEEP_STEP_MS while the sensor sleeps.
bool reportNow() {
  fetchSamples();
  if (onCharger()) watch.settle(millis());  // it is not on a cow now
  return stateNow() != told;
}

void measure(sensorlink::Report& report, float) {
  fetchSamples();
  sent = stateNow();
  if (sent.fault) {  // nothing is known about the cow then, so nothing is said about it
    report.values.add(sensorlink::kSensorFault, 1);
    return;
  }
  const int32_t activity = watch.activity();
  if (activity >= 0) report.values.add(sensorlink::kActivity, activity);
  report.values.add(sensorlink::kStillFor, static_cast<int32_t>(watch.stillMinutes()));
  report.values.add(sensorlink::kAlarm, sent.tooStill);
}

void reported(bool delivered) {
  if (delivered) told = sent;
}

void setup() { beginNode(); }
void loop() { runNode(); }
