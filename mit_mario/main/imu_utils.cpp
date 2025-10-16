#include "imu_utils.h"

void imu_init() {
  Wire.begin(10,11);
  byte status = mpu.begin();
  Serial.print(F("MPU6050 status: "));
  Serial.println(status);
  while(status!=0){ } // stop everything if could not connect to MPU6050

  Serial.println(F("Calculating offsets, do not move MPU6050"));
  delay(1000);
  mpu.calcOffsets(true,true); // gyro and accelero
  Serial.println("Done!\n");
}

void imu_update_angles() {
  mpu.update();
  anglex = round(mpu.getAngleX());
  angley = round(mpu.getAngleY());
  anglez = round(mpu.getAngleZ());
}
