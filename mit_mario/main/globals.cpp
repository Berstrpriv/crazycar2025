#include "globals.h"

// WiFi config values
const char *SSID = "WLAN15197844";
const char *WiFiPassword = "W4hvzk8ujwwp";
IPAddress local_IP(192, 168, 1, 150);
IPAddress gateway(192, 168, 1, 1);
IPAddress subnet(255, 255, 255, 0);
WiFiUDP Udp;
unsigned int localPort = 20777; 

const char* udpAddress = "192.168.1.200"; //IP vom pc
const int udpPort = 12345;
WiFiUDP udp;

// ToF
Adafruit_VL53L0X lox = Adafruit_VL53L0X();
TwoWire tofwire = TwoWire(1);
int tof_meas = 0;
VL53L0X_RangingMeasurementData_t measure;

// MPU
MPU6050 mpu(Wire);
float anglex = 0;
float angley = 0;
float anglez = 0;

// Servo and ESC
Servo myservo;
int servoPin = 18;
int value = 90;
Servo esc;
int escPin = 17;
int speed = 1500;
int prev_throttle = 0;

// Lidar pins
const uint8_t LIDAR_GPIO_EN = 19; 
const uint8_t LIDAR_GPIO_RX = 16;
const uint8_t LIDAR_GPIO_TX = 15;
const uint8_t LIDAR_GPIO_PWM = 13;

HardwareSerial LidarSerial(1);
LDS *lidar;
int lidar_values[180] = {};
int angle_values[180] ={};


// HAL
const int halPin = 4; 
int hal_value = 0;

//PID
unsigned long lastTime = 0;
float Kp = 20.0;
float Ki = 10;
float Kd = 1;
float setpoint = 500.0; // desired wheel speed [pulses per second or RPM]
float input = 0;
float output = 0;
float error, lastError = 0;
float integral = 0;


// Tasks
TaskHandle_t backgroundTaskHandle = NULL;
TaskHandle_t mpuupdatehandle = NULL;
TaskHandle_t tofupdatehandle = NULL;
TaskHandle_t halupdatehandle = NULL;

// Other globals
int enable_logging = 0;
String valor;
BLEServer* pServer = NULL;
BLECharacteristic* pCharacteristic = NULL;
int throttle = 0;
int throttle_class = 0;
int steering = 0;
