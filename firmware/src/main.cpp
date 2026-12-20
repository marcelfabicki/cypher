#include <Arduino.h>
#include "leg_control.h"
#include "imu.h"
#include "wheel_control.h"
#include "pid_control.h"


void setup() {
    Serial.begin(115200);
    delay(200);
    initialiseServos();
    homeServos();
    initialiseIMU();
    initialiseMotors();
    delay(1000);
    setTimedLegPosition(40.45, -210, 2000);
    delay(2000);
}

void loop() {
    tuning();
    float torque = outputTorque();
    driveMotors(torque, -torque);
    //Serial.print(">torque:");
    //Serial.println(torque, 6);
   //Serial.print(">tilt:");
   //Serial.println(tilt(), 6);
}