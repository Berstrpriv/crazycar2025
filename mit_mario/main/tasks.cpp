#include "tasks.h"
#include "imu_utils.h"
#include "tof_utils.h"
#include "hal_utils.h"

void send_udpupdate(){
  String message = "";
  for (int x = 0; x < 180; x++) {
    message += String(int(lidar_values[x])) + ",";
  }

  message = "<" + message + String(int(anglex)) + "," + String(int(angley)) + "," + String(int(anglez)) + "," + String(int(tof_meas)) +  "," + String(int(throttle_class)) +  "," + String(int(steering)) + ">";
  if(enable_logging == 1){
    sendUDPMessage(message);
  }
}

void tofupdate(void *parameter) {
  lox.startRangeContinuous();
  while (true) {
    lox.startRange();
    tof_meas = lox.readRangeResult();
    send_udpupdate();

    vTaskDelay(10 / portTICK_PERIOD_MS); //todo check delay?
  }
}

void mpuupdate(void *parameter) {
  while (true) {
    imu_update_angles();
    send_udpupdate();
    vTaskDelay(30 / portTICK_PERIOD_MS); //todo check delay?
  }
}

void halupdate(void *parameter) {
  while (true) {
    hal_update();
    // Serial.println(hal_value); // TODO measure time here and feed to pid?
    vTaskDelay(10 / portTICK_PERIOD_MS); //todo check delay?
  }
}

void backgroundTask(void *parameter) {
  unsigned long now = millis();
  while (true) {
    if(enable_logging){ //means we are in the green area in the controll app
      esc.writeMicroseconds(output);
    }else{
      vTaskDelay(100 / portTICK_PERIOD_MS);
      esc.writeMicroseconds(1500);
    }
  }
}
