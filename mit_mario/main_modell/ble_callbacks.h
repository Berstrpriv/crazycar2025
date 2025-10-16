#ifndef BLE_CALLBACKS_H
#define BLE_CALLBACKS_H

#include "globals.h"

class MotorCallback: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic_motor) override;
    void go_forward(int throttle);
    void go_reverse(int throttle);
};

class SteeringCallback: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic_steering) override;
};

#endif