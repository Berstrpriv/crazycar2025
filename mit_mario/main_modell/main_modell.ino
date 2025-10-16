#include "globals.h"
#include "wifi_utils.h"
#include "ble_callbacks.h"
#include "lidar_utils.h"
#include "imu_utils.h"
#include "hal_utils.h"
#include "tof_utils.h"
#include "tasks.h"

#include "model.h"



void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.print("ESP IDF version ");
  Serial.println(ESP_IDF_VERSION_MAJOR);

  // Initialize sensors and peripherals
  tof_init();
  imu_init();
  myservo.attach(servoPin); 
  esc.setPeriodHertz(50);
  esc.attach(escPin, 1000, 2000);
  setupLidar();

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

  // BLE init and characteristics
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

  // Create FreeRTOS tasks
  xTaskCreatePinnedToCore(backgroundTask, "Background Task", 2048, NULL, 1, &backgroundTaskHandle, 1);
  xTaskCreatePinnedToCore(tofupdate, "Tof update Task", 2048, NULL, 1, &tofupdatehandle, 1);
  xTaskCreatePinnedToCore(mpuupdate, "Mpu update Task", 2048, NULL, 1, &mpuupdatehandle, 1);
  xTaskCreatePinnedToCore(predictupdate, "Predict Task", 2048, NULL, 1, &predictupdatehandle, 1);
}

void loop() {
  lidar->loop();
}
