#include "tasks.h"
#include "imu_utils.h"
#include "tof_utils.h"
#include "globals.h"

int lidarDataSelection[ml_samples] = {5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,138,150,151,152,153,180,183,184};
void send_udpupdate(){
  for (int i = 0; i < 180; i++) {
      all_data[i] = lidar_values[i];
  }
  all_data[180] = int(anglex);
  all_data[181] = int(angley);
  all_data[182] = int(anglez);
  all_data[183] = int(tof_meas);
  all_data[184] = int(throttle_class);

  for (int i = 0; i < ml_samples; i++) {
    selectedData[i] = all_data[lidarDataSelection[i]];
  }
}

void tofupdate(void *parameter) {
  lox.startRangeContinuous();
  while (true) {
    // tof_measure_once();
    // lox.rangingTest(&measure, false);
    lox.startRange();
    // lox.readRangeResult();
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

void backgroundTask(void *parameter) {
  while (true) {
    if(enable_logging){ //means we are in the green area in the controll app
      switch (throttle_class) { //5 different classes for throttle?
        case 0: vTaskDelay((400 - 0) / portTICK_PERIOD_MS); break;
        case 1: vTaskDelay((400 - 50) / portTICK_PERIOD_MS); break;
        case 2: vTaskDelay((400 - 100) / portTICK_PERIOD_MS); break;
        case 3: vTaskDelay((400 - 150) / portTICK_PERIOD_MS); break;
        case 4: vTaskDelay((400 - 200) / portTICK_PERIOD_MS); break; //Slowest class
      }
      if(tof_meas < 400){ //Throttle overwrite test
        vTaskDelay((400 - 100));
        esc.writeMicroseconds(1500);
        vTaskDelay(100 / portTICK_PERIOD_MS);
        esc.writeMicroseconds(1575);
      }else{
        vTaskDelay((300));
        esc.writeMicroseconds(1500);
        vTaskDelay(100 / portTICK_PERIOD_MS);
        esc.writeMicroseconds(1578);
      }
    }else{
      vTaskDelay(100 / portTICK_PERIOD_MS);
      esc.writeMicroseconds(1500);
    }
  }
}

void predictupdate(void *parameter) {
  while (true) {
    vTaskDelay(10 / portTICK_PERIOD_MS);
    if(enable_logging){
      steering = clf.predict(selectedData);
    }
    switch (steering) {
      case 0: myservo.write(17); break;
      case 1: myservo.write(35); break;
      case 2: myservo.write(50); break;
      case 3: myservo.write(65); break;
      case 4: myservo.write(85); break;
      case 5: myservo.write(90); break;
      case 6: myservo.write(95); break;
      case 7: myservo.write(110); break;
      case 8: myservo.write(125); break;
      case 9: myservo.write(135); break;
      case 10: myservo.write(153); break;
    }
  }
}
