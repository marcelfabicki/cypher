#include "pid_control.h"
#include "imu.h"
#include "cypher_config.h"
#include <Wire.h>


float proportionalTorque;
float pConstant = 170;
float dConstant = 3.5f;
float targetAngle = 0;
float previousAngleError;
float angleErrorRate;
float angleError;

float timeDifference;
unsigned long previousTime = 0;

float getAngleErrorRate() {
    angleError = targetAngle - tilt();

    timeDifference = (micros() - previousTime) / 1000000.0f;
    previousTime = micros();

    angleErrorRate = (angleError - previousAngleError) / timeDifference;
    previousAngleError = angleError;

    if (!(angleErrorRate > 0.08) && !(angleErrorRate < -0.08)) {
        angleErrorRate = 0;
    }

    return angleErrorRate;
}

float outputTorque() {
    angleError = targetAngle - tilt();


    return pConstant * (angleError) + dConstant * getAngleErrorRate();
}
