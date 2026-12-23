#include <Arduino.h>
#include "cypher_config.h"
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

  Wire.begin(wireSdaPin, wireSclPin, i2cFrequency);
  Wire1.begin(wire1SdaPin, wire1SclPin, i2cFrequency);


  initialiseServos();
  homeServos();
  initialiseIMU();
  initialiseMotors();
  delay(1000);
  setTimedLegPosition(40.6, -210, 2000);
  delay(2000);
}

float loopTime() {
  mainTimeDifference = (micros() - mainPreviousTime) / 1000000.0f;
  mainPreviousTime = micros();
  return mainTimeDifference;
}

void loop() {
  tuning();
  float torque = outputTorque();
  driveMotors(torque, -torque);

  //Serial.println(loopTime(), 6);
    //Serial.print(">torque:");
    //Serial.println(torque, 6);
   //Serial.print(">tilt:");
   //Serial.println(tilt(), 6);
}