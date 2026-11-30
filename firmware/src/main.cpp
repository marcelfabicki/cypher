#include <Arduino.h>
#include "leg_control.h"
#include "imu.h"
#include "wheel_control.h"
#include "pid_control.h"


void setup() {
    Serial.begin(115200);
    delay(500);
    initialiseServos();
    homeServos();
    delay(2000);
    initialiseIMU();
    delay(3000);
    setTimedLegPosition(42.5, -210, 2000);
    initialiseMotors();
    delay(500);
}

void loop() {
   driveMotors(outputTorque(), outputTorque());
   Serial.print(">torque:");
   Serial.println(outputTorque(), 6);
   //Serial.print(">tilt:");
   //Serial.println(tilt(), 6);
}