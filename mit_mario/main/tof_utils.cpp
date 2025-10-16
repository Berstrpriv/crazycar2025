#include "tof_utils.h"

void tof_init() {
  tofwire.begin(46, 9);  // Custom I2C pins for ESP32-S3
  if (!lox.begin(0x29, false,  &tofwire, Adafruit_VL53L0X::VL53L0X_Sense_config_t::VL53L0X_SENSE_HIGH_SPEED)) {
    Serial.println(F("Failed to boot VL53L0X"));
    while(1);
  }
  lox.startRangeContinuous();
}

void tof_measure_once() {
  // lox.rangingTest(&measure, false);
  //   if (lox.isRangeComplete()) {
  //     tof_meas = lox.readRange());
  //   }
  //   tof_meas = measure.RangeMilliMeter;
  // } else {
  //   Serial.println(" out of range ");
  // }
}
