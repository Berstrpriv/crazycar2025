#include "ble_callbacks.h"

void MotorCallback::onWrite(BLECharacteristic *pCharacteristic_motor) {
  String motor = pCharacteristic_motor->getValue().c_str();
  if (motor.length() > 0) {
    valor = "";
    for (size_t i = 1; i < motor.length(); i++){
      valor = valor + motor[i];          
    }
    throttle = valor.toInt();
    if(throttle > 200){ //roter bereich im bild -> throttle = 0, auto stoppen, nix mehr loggen}
      enable_logging = 0;
      throttle = 0;
    } else {
      enable_logging = 1;
    }
    //Throttle range from 0-200
    if(throttle < 10){
      throttle = 0;
    }

    switch (throttle) { //5 different classes for throttle?
      case 0: throttle_class = 0; break;
      case 50: throttle_class = 1; break;
      case 100: throttle_class = 2; break;
      case 150: throttle_class = 3; break;
      case 200: throttle_class = 4; break; //Slowest class
    }
  }
}

void MotorCallback::go_forward(int throttle){
  if(prev_throttle < 1510){
    esc.writeMicroseconds(1510);
    delay(500);
  }
  esc.writeMicroseconds(throttle);
  prev_throttle = throttle;
}

void MotorCallback::go_reverse(int throttle){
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

void SteeringCallback::onWrite(BLECharacteristic *pCharacteristic_steering) {
  // String steer = pCharacteristic_steering->getValue().c_str();
  // if (steer.length() > 0) {
  //   valor = "";
  //   for (size_t i = 1; i < steer.length(); i++){
  //     valor = valor + steer[i];          
  //   }
  //   steering = valor.toInt();
  //   // following lines to make sure everything covered due to nice app implementation :(
  //   if(steering < 10){
  //     steering = 0;
  //   }
  //   if(steering > 235){
  //     steering = 235;
  //   }
  //   steering = map(steering, 0, 235, 0, 10);
  //   switch (steering) {
  //     case 0: myservo.write(17); break;
  //     case 1: myservo.write(35); break;
  //     case 2: myservo.write(50); break;
  //     case 3: myservo.write(65); break;
  //     case 4: myservo.write(85); break;
  //     case 5: myservo.write(90); break;
  //     case 6: myservo.write(95); break;
  //     case 7: myservo.write(110); break;
  //     case 8: myservo.write(125); break;
  //     case 9: myservo.write(135); break;
  //     case 10: myservo.write(153); break;
  //   }
  // }
}
