#include "WiFi.h" // ESP32 WiFi include
#include <WiFiUdp.h>
#include "esp_wifi.h"
#include "lds_all_models.h"
#include <math.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include "Wire.h"
#include <MPU6050_light.h>
#include <ESP32Servo.h>
#include "Adafruit_VL53L0X.h"

Adafruit_VL53L0X lox = Adafruit_VL53L0X();
TwoWire tofwire = TwoWire(1); // Use hardware I2C port 0
int tof_meas = 0;

MPU6050 mpu(Wire);
unsigned long timer = 0;
String valor;

//Servo
Servo myservo;  // create servo object to control a servo
                // 16 servo objects can be created on the ESP32

int pos = 0;    // variable to store the servo position
// Recommended PWM GPIO pins on the ESP32 include 2,4,12-19,21-23,25-27,32-33 
int servoPin = 18;
int value = 90;


//ESC
int escPin = 17;
int speed = 1500;  // default throttle value
int prev_throttle = 0;
Servo esc;



const int freq = 30000;
const int pwmChannel1 = 0;
const int pwmChannel2 = 1;
const int resolution = 8;
int dutyCycle = 200;
int throttle = 0;
int steering = 0;
char char_received = '0';
String fromSerial = "";
BLEServer* pServer = NULL;
BLECharacteristic* pCharacteristic = NULL;
int enable_logging = 0;
float anglex = 0;
float angley = 0;
float anglez = 0;
// float selectedData[ml_samples];
static int lidar_values[180] = {};


#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID_motor "beb5483e-36e1-4688-b7f5-ea07361b26a8"
#define CHARACTERISTIC_UUID_steering "2bde1f78-5187-4823-a7e6-df08e5bb05dc"

// Define the WiFi network credentials
const char *SSID = "WLAN15197844";
const char *WiFiPassword = "W4hvzk8ujwwp";

void ConnectToWiFi();
IPAddress local_IP(192, 168, 1, 150);
IPAddress gateway(192, 168, 1, 1);
IPAddress subnet(255, 255, 255, 0);
WiFiUDP Udp;
unsigned int localPort = 20777; 
void ConnectToWiFi();


// Define the UDP settings
const char* udpAddress = "192.168.1.116"; // Replace with the Python script's IP address
const int udpPort = 12345;  // The port on which the Python script is listening

WiFiUDP udp; // Create a WiFi UDP object

// Define GPIO for Lidar
const uint8_t LIDAR_GPIO_EN = 19; 
const uint8_t LIDAR_GPIO_RX = 16;
const uint8_t LIDAR_GPIO_TX = 15;
const uint8_t LIDAR_GPIO_PWM = 13;

#define SLAMTEC_RPLIDAR_A1

HardwareSerial LidarSerial(1);
LDS *lidar;

// Define your task handle
TaskHandle_t backgroundTaskHandle;
TaskHandle_t mpuupdatehandle;
TaskHandle_t tofupdatehandle;

VL53L0X_RangingMeasurementData_t measure;

void send_udpupdate(){
  String message = "";
  for (int x = 0; x < 180; x++) {
    message += String(lidar_values[x]) + ",";
  }

  message = message + String(anglex) + "," + String(angley) + "," + String(anglez) + "," + String(tof_meas) + ",";
  message = message + String(steering);
  if(enable_logging == 1){
    sendUDPMessage(message);
  }
}

void tofupdate(void *parameter) {
  while (true) {
    lox.rangingTest(&measure, false);
    if (measure.RangeStatus != 4) {  // phase failures have incorrect data
      // Serial.print("Distance (mm): "); Serial.println(measure.RangeMilliMeter);
      tof_meas = measure.RangeMilliMeter;
    } else {
      Serial.println(" out of range ");
    }
    send_udpupdate();
    vTaskDelay(50 / portTICK_PERIOD_MS);
  }
}

void mpuupdate(void *parameter) {
  while (true) {
    // Your periodic code here
    // Wait for 50 ms (1 second)
    vTaskDelay(30 / portTICK_PERIOD_MS);
    mpu.update();
    anglex = round(mpu.getAngleX());
    angley = round(mpu.getAngleY());
    anglez = round(mpu.getAngleZ());
    send_udpupdate();
  }
}

void backgroundTask(void *parameter) {
  while (true) {
    // Your periodic code here
    // Wait for 1000 ms (1 second)
    if(enable_logging){
      vTaskDelay(300 / portTICK_PERIOD_MS);
      esc.writeMicroseconds(1500);
      vTaskDelay(100 / portTICK_PERIOD_MS);
      esc.writeMicroseconds(1575);
    }else{
      vTaskDelay(100 / portTICK_PERIOD_MS);
      esc.writeMicroseconds(1500);
    }
  }
}

class MotorCallback: public BLECharacteristicCallbacks {
    // RECEIVE NUMBER FROM APP (Slider).
    void onWrite(BLECharacteristic *pCharacteristic_motor) {
      String motor = pCharacteristic_motor->getValue();
      
      if (motor.length() > 0) {
        valor = "";
        for (int i = 1; i < motor.length(); i++){
          valor = valor + motor[i];          
        }
       throttle = valor.toInt();
       //todo extend throttle input in app curr 0-255
      //  throttle = map(throttle, 0, 1024, 1500, 2000);
      //add throttle call
       enable_logging = !enable_logging;
      //  if(!enable_logging){
      //     esc.writeMicroseconds(1500);
      //  }else{
      //   go_forward(1575);
      //  }

      // if (throttle >= 1000 && throttle <= 2000 && enable_logging) {
      //   if(throttle < 1500){
      //     Serial.print("Throttle reverse set to: ");
      //     Serial.println(throttle);
      //     go_reverse(throttle);
      //   }else{
      //     Serial.print("Throttle forward set to: ");
      //     Serial.println(throttle);
      //     go_forward(throttle);
      //   }
      // } else {
      //   Serial.println("Invalid input. Enter a value between 1000 and 2000.");
      // }
       
       Serial.println(enable_logging); // Presenta valor.
     }
    }

    void go_forward(int throttle){
      if(prev_throttle < 1510){
        esc.writeMicroseconds(1510);
        delay(500);
      }
      esc.writeMicroseconds(throttle); //Writes the correct value anyways in case of rounding errors in the for loops
      prev_throttle = throttle;
    }

    void go_reverse(int throttle){
      //Should be hard limited. full reverse is insane

      //Init the reverse mode
      if(prev_throttle > 1550) {
        esc.writeMicroseconds(1300);
        delay(500);
        esc.writeMicroseconds(1500);
        delay(500);
      }
      if(throttle < 1400){
        throttle = 14000;
      }
      esc.writeMicroseconds(throttle);
      prev_throttle = throttle;
    }
};


class SteeringCallback: public BLECharacteristicCallbacks {
    // RECEIVE NUMBER FROM APP (Slider).
    void onWrite(BLECharacteristic *pCharacteristic_steering) {
      String steer = pCharacteristic_steering->getValue();
      if (steer.length() > 0) {
        valor = "";
        for (int i = 1; i < steer.length(); i++){
          valor = valor + steer[i];          
        }
       steering = valor.toInt();
      switch (steering) {
        case 0:
          myservo.write(17);   
          break;
        case 1:
          myservo.write(35);   
          break;
        case 2:
          myservo.write(50);   
          break;
        case 3:
          myservo.write(65);   
          break;
        case 4:
          myservo.write(85);   
          break;
        case 5:
          myservo.write(90);   
          break;
        case 6:
          myservo.write(95);   
          break;
        case 7:
          myservo.write(110);   
          break;
        case 8:
          myservo.write(125);   
          break;
        case 9:
          myservo.write(135);   
          break;
        case 10:
          myservo.write(153);   
          break;
      }
    }
  }
};

void ConnectToWiFi()
{
  
  WiFi.useStaticBuffers(true);
  WiFi.setMinSecurity(WIFI_AUTH_WEP);
  WiFi.mode(WIFI_STA);
  esp_wifi_set_max_tx_power(40); 
  WiFi.begin(SSID, WiFiPassword);
  //Serial.print("Connecting to "); Serial.println(SSID);

  uint8_t i = 0;
  while (WiFi.status() != WL_CONNECTED)
  {
    //Serial.print('.');
    delay(5);
 
    if ((++i % 16) == 0)
    {
      Serial.println(F(" still trying to connect"));
    }
  }

 
  Serial.print(F("Connected. My IP address is: "));
  Serial.println(WiFi.localIP());
}

void setupLidar() {
  #if defined(SLAMTEC_RPLIDAR_A1)
    lidar = new LDS_RPLIDAR_A1();
  #else
    #error "Define a Lidar model"
  #endif

  lidar->setScanPointCallback(lidar_scan_point_callback);
  lidar->setPacketCallback(lidar_packet_callback);
  lidar->setSerialWriteCallback(lidar_serial_write_callback);
  lidar->setSerialReadCallback(lidar_serial_read_callback);
  lidar->setMotorPinCallback(lidar_motor_pin_callback);
  lidar->setInfoCallback(lidar_info_callback);
  lidar->setErrorCallback(lidar_error_callback);

  delay(200);

  LidarSerial.begin(460800, SERIAL_8N1, LIDAR_GPIO_TX, LIDAR_GPIO_RX);
  delay(200);
  lidar->init();
}

void sendUDPMessage(const String &message) {
  udp.beginPacket(udpAddress, udpPort);
  udp.print(message);
  udp.endPacket();
}

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.print("ESP IDF version ");
  Serial.println(ESP_IDF_VERSION_MAJOR);

  tofwire.begin(9, 46);  // Custom I2C pins for ESP32-S3
  if (!lox.begin(0x29, true,  &tofwire)) {
    Serial.println(F("Failed to boot VL53L0X"));
    while(1);
  }
  lox.startRangeContinuous();


  Wire.begin(10,11);
  byte status = mpu.begin();
  Serial.print(F("MPU6050 status: "));
  Serial.println(status);
  while(status!=0){ } // stop everything if could not connect to MPU6050

  Serial.println(F("Calculating offsets, do not move MPU6050"));
  delay(1000);
  mpu.calcOffsets(true,true); // gyro and accelero
  Serial.println("Done!\n");


  myservo.attach(servoPin); 

  esc.setPeriodHertz(50);
  esc.attach(escPin, 1000, 2000);


  setupLidar();

  delay(200);
  Serial.print("LiDAR model ");
  Serial.print(lidar->getModelName());
  Serial.print(", baud rate ");
  Serial.print(lidar->getSerialBaudRate());
  Serial.print(", TX GPIO ");
  Serial.print(LIDAR_GPIO_TX);
  Serial.print(", RX GPIO ");
  Serial.println(LIDAR_GPIO_RX);

  LDS::result_t result = lidar->start();
  Serial.print("startLidar() result: ");
  Serial.println(lidar->resultCodeToString(result));

  if (!WiFi.config(local_IP, gateway, subnet)) {
    Serial.println("STA Failed to configure");
  }
  ConnectToWiFi();
  Udp.begin(localPort);




  BLEDevice::init("MyESP32");
  pServer = BLEDevice::createServer();
  BLEService *pService = pServer->createService(SERVICE_UUID);
  BLECharacteristic *pCharacteristic_motor = pService->createCharacteristic(
                                         CHARACTERISTIC_UUID_motor,
                                         BLECharacteristic::PROPERTY_READ |
                                         BLECharacteristic::PROPERTY_WRITE |
                                         BLECharacteristic::PROPERTY_NOTIFY |
                                         BLECharacteristic::PROPERTY_INDICATE
                                        );
  BLECharacteristic *pCharacteristic_steering = pService->createCharacteristic(
                                         CHARACTERISTIC_UUID_steering,
                                         BLECharacteristic::PROPERTY_READ |
                                         BLECharacteristic::PROPERTY_WRITE |
                                         BLECharacteristic::PROPERTY_NOTIFY |
                                         BLECharacteristic::PROPERTY_INDICATE
                                        );

  pCharacteristic_motor->setCallbacks(new MotorCallback());
  pCharacteristic_steering->setCallbacks(new SteeringCallback());
  pService->start();

  BLEAdvertising *pAdvertising = pServer->getAdvertising();
  pAdvertising->start();

  xTaskCreatePinnedToCore(
  backgroundTask,         // Task function
  "Background Task",      // Name of the task
  2048,                   // Stack size (in words)
  NULL,                   // Task input parameter
  1,                      // Priority (higher = more priority)
  &backgroundTaskHandle,  // Task handle
  1                       // Core to run the task on (0 or 1)
);

xTaskCreatePinnedToCore(
  tofupdate,         // Task function
  "Tof update Task",      // Name of the task
  2048,                   // Stack size (in words)
  NULL,                   // Task input parameter
  1,                      // Priority (higher = more priority)
  &tofupdatehandle,  // Task handle
  1                       // Core to run the task on (0 or 1)
);

xTaskCreatePinnedToCore(
  mpuupdate,         // Task function
  "Mpu update Task",      // Name of the task
  2048,                   // Stack size (in words)
  NULL,                   // Task input parameter
  1,                      // Priority (higher = more priority)
  &mpuupdatehandle,  // Task handle
  1                       // Core to run the task on (0 or 1)
);
}

void printByteAsHex(uint8_t b) {
  if (b < 16)
    Serial.print('0');
  Serial.print(b, HEX);
  Serial.print(' ');
}

void printBytesAsHex(const uint8_t * buffer, uint16_t length) {
  if (length == 0)
    return;

  for (uint16_t i = 0; i < length; i++) {
    printByteAsHex(buffer[i]);
  }
}

int lidar_serial_read_callback() {
  return LidarSerial.read();
}

size_t lidar_serial_write_callback(const uint8_t * buffer, size_t length) {
  return LidarSerial.write(buffer, length);
}

void lidar_scan_point_callback(float angle_deg, float distance_mm, float quality, bool scan_completed) {
  static int i = 0;
  static int x = 0;
  static int test_sync = 0;

  static int angle_values[180] = {};

  static int prev_angle = 0;

  if ( (int(angle_deg) <= 180)) {
    if (int(round(angle_deg)) % 1 == 0 && i < 180) {
      if (i == 0 && (distance_mm > 0)) {
        lidar_values[i] = distance_mm;
        angle_values[i] = round(angle_deg);
        i++;
      } else {
        if (angle_values[i - 1] != round(angle_deg) && (distance_mm > 0)) {
          lidar_values[i] = distance_mm;
          angle_values[i] = round(angle_deg);
          i++;
        }
      }
    }
  }

  if (scan_completed) {
    // Sort the data such that the first angle is 0 degrees
    // Only sort once you have collected 180 samples
    // Find the index of the 0-degree angle
    int zero_index = -1;
    for (int j = 0; j < 180; j++) {
      if ((int(angle_values[j]) == 0) || int(angle_values[j]) == 180) {
        zero_index = j;
        angle_values[j] = 0;
        break;
      }
    }

    // If a 0-degree angle was found
    if (zero_index != -1) {
      // Reorder the lidar and angle values to start from 0 degrees
      // Create temporary arrays to hold sorted data
      int sorted_lidar_values[180];
      int sorted_angle_values[180];

      for (int j = 0; j < 180; j++) {
        int new_index = (zero_index + j) % 180;  // Wrap around to the start once we exceed 179
        sorted_lidar_values[j] = lidar_values[new_index];
        sorted_angle_values[j] = angle_values[new_index];
      }

      int new_index = 0;
      for (int j = 1; j < 180; j++) {
        if (sorted_angle_values[j] != sorted_angle_values[new_index]) {  // If the angle is different from the last unique one
          new_index++;
          sorted_lidar_values[new_index] = sorted_lidar_values[j];
          sorted_angle_values[new_index] = sorted_angle_values[j];
        }
      }

      // Copy the sorted arrays back into the original arrays
      for (int j = 0; j < 180; j++) {
        lidar_values[j] = sorted_lidar_values[j];
        angle_values[j] = sorted_angle_values[j];
      }

      // Optionally, reset i to 0 after sorting to start a new set of data
      i = 0;
    }

    // Perform averaging by 2 for each lidar value
    // for (int j = 1; j < 179; j++) {
    //   lidar_values[j] = (lidar_values[j - 1] + lidar_values[j + 1]) / 2;  // Average current with previous and next
    // }

    // Send lidar_values over UDP after each scan
    send_udpupdate();

    x = 0; // Reset the counter for the next scan
    i = 0;
    // Serial.print("Scan completed; scans-per-second ");
    Serial.println(lidar->getCurrentScanFreqHz());
  }
}


void lidar_motor_pin_callback(float value, LDS::lds_pin_t lidar_pin) {
  int pin = (lidar_pin == LDS::LDS_MOTOR_EN_PIN) ? LIDAR_GPIO_EN : LIDAR_GPIO_PWM;

  if (value <= (float)LDS::DIR_INPUT) {
    if (value == (float)LDS::DIR_OUTPUT_PWM) {

    } else {
      pinMode(pin, (value == (float)LDS::DIR_INPUT) ? INPUT : OUTPUT);
    }
    return;
  }

  if (value < (float)LDS::VALUE_PWM) {
    digitalWrite(pin, (value == (float)LDS::VALUE_HIGH) ? HIGH : LOW);
  } else {
    int pwm_value = ((1 << 11) - 1) * value;
    ledcWrite(2, pwm_value);
  }
}

void lidar_info_callback(LDS::info_t code, String info) {
  Serial.print("LiDAR info ");
  Serial.print(lidar->infoCodeToString(code));
  Serial.print(": ");
  Serial.println(info);
}

void lidar_error_callback(LDS::result_t code, String aux_info) {
  Serial.print("LiDAR error ");
  Serial.print(lidar->resultCodeToString(code));
  Serial.print(": ");
  Serial.println(aux_info);
}

void lidar_packet_callback(uint8_t * packet, uint16_t length, bool scan_completed) {
  // You can optionally process raw packet data here
}

void loop() {
  lidar->loop();
}
