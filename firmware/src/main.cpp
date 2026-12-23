#include <Arduino.h>
#include "leg_control.h"
#include "imu.h"
#include "wheel_control.h"
#include "pid_control.h"
#include "Wire.h"

float mainTimeDifference;
unsigned long mainPreviousTime = 0;

void setup() {
    Serial.begin(115200);
    delay(200);

    Wire.begin(21, 22, 400000);
    Wire1.begin(5, 15, 400000);


   // initialiseServos();
  //  homeServos();
   // initialiseIMU();
   // initialiseMotors();
   // delay(1000);
   // setTimedLegPosition(40.53, -210, 2000);
  // delay(2000);
}

float loopTime() {
    mainTimeDifference = (micros() - mainPreviousTime) / 1000000.0f;
    mainPreviousTime = micros();
    return mainTimeDifference;
}

void loop() {
   //tuning();
  // float torque = outputTorque();
  // driveMotors(torque, -torque);
    //Serial.print(">torque:");
    //Serial.println(torque, 6);
   //Serial.print(">tilt:");
   //Serial.println(tilt(), 6);
}