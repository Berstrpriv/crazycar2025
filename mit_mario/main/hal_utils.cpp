#include "hal_utils.h"

void hal_update(){
  int now = millis();
  int pwmval_debug = 0;
  switch (throttle_class) { //5 different classes for throttle?
    case 0: setpoint = 70; break;
    case 1: setpoint = 80; break;
    case 2: setpoint = 90; break;
    case 3: setpoint = 100; break;
    case 4: setpoint = 120; break; //Slowest class
  }

  // if(analogRead(halPin) < 1800){
  //   now = millis();
  //   input = (now - lastTime);
  
  //   error = setpoint - input;
  //   integral += error * ((now - lastTime) / 1000.0);
  //   float derivative = (error - lastError) / ((now - lastTime) / 1000.0);

  //   output = Kp * error; 
  //   pwmval_debug = output;
  //   // Limit output to PWM range (0–255 for Arduino)
  //   output = constrain(output, 1570, 1600);
  //   // esc.writeMicroseconds(1500);
  //   // vTaskDelay(100 / portTICK_PERIOD_MS);
  //   Serial.print("PWMRAW: "); Serial.print(pwmval_debug);
  //   Serial.print(" | Speed: "); Serial.print(input);
  //   Serial.print(" | PWM: "); Serial.print(output);
  //   Serial.print(" | Error: "); Serial.println(error);

  //   lastError = error;
  //   lastTime = now;
  // }
  output = 1570;
}