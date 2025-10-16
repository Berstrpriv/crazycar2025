#ifndef GLOBALS_H
#define GLOBALS_H

#include <WiFi.h>
#include <WiFiUdp.h>
#include "esp_wifi.h"
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include "Wire.h"
#include <MPU6050_light.h>
#include <ESP32Servo.h>
#include "Adafruit_VL53L0X.h"
#include "lds_all_models.h"

// BLE UUIDs
#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID_motor "beb5483e-36e1-4688-b7f5-ea07361b26a8"
#define CHARACTERISTIC_UUID_steering "2bde1f78-5187-4823-a7e6-df08e5bb05dc"

void send_udpupdate();
// WiFi config
extern const char *SSID;
extern const char *WiFiPassword;
extern IPAddress local_IP;
extern IPAddress gateway;
extern IPAddress subnet;
extern WiFiUDP Udp;
extern unsigned int localPort;

extern const char* udpAddress;
extern const int udpPort;
extern WiFiUDP udp;

// ToF
extern Adafruit_VL53L0X lox;
extern TwoWire tofwire;
extern int tof_meas;
extern VL53L0X_RangingMeasurementData_t measure;

// MPU
extern MPU6050 mpu;
extern float anglex;
extern float angley;
extern float anglez;

// Servo and ESC
extern Servo myservo;
extern int servoPin;
extern int value;
extern Servo esc;
extern int escPin;
extern int speed;
extern int prev_throttle;

// Lidar
extern const uint8_t LIDAR_GPIO_EN;
extern const uint8_t LIDAR_GPIO_RX;
extern const uint8_t LIDAR_GPIO_TX;
extern const uint8_t LIDAR_GPIO_PWM;
extern HardwareSerial LidarSerial;
extern LDS *lidar;
extern int lidar_values[180];
extern int angle_values[180];


// HAL
extern const int halPin;
extern int hal_value;

// PID
extern unsigned long lastTime;
extern float Kp;
extern float Ki;
extern float Kd;
extern float setpoint; // desired wheel speed [pulses per second or RPM]
extern float input;
extern float output;
extern float error, lastError;
extern float integral;


// Tasks
extern TaskHandle_t backgroundTaskHandle;
extern TaskHandle_t mpuupdatehandle;
extern TaskHandle_t tofupdatehandle;
extern TaskHandle_t halupdatehandle;

// Other globals
extern int enable_logging;
extern String valor;
extern BLEServer* pServer;
extern BLECharacteristic* pCharacteristic;
extern int throttle_class;
extern int throttle;
extern int steering;

// UDP helper
void sendUDPMessage(const String &message);

#endif
