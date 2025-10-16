#include <ESP32Servo.h>

Servo esc;
int escPin = 17;
int speed = 1000;  // default throttle value
int prev_throttle = 0;

void setup() {
  Serial.begin(115200);
  esc.setPeriodHertz(50);
  esc.attach(escPin, 1000, 2000);
}

void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    int value = input.toInt();

    if (value >= 1000 && value <= 2000) {
      if(value < 1500){
        Serial.print("Throttle reverse set to: ");
        Serial.println(value);
        go_reverse(value);
      }else{
        Serial.print("Throttle forward set to: ");
        Serial.println(value);
        go_forward(value);
      }
    } else {
      Serial.println("Invalid input. Enter a value between 1000 and 2000.");
    }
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