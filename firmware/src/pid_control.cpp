#include "pid_control.h"
#include "imu.h"
#include "cypher_config.h"
#include <Wire.h>
#include <Arduino.h>


float proportionalTorque;
float pConstant = 80;
float dConstant = 0.50f;
float targetAngle = 0;
float previousAngleError;
float angleErrorRate;
float angleError;

char term;
int arrowTerm = 0;

float timeDifference;
unsigned long previousTime = 0;

float getAngleErrorRate() {
    angleError = targetAngle - tilt();

    timeDifference = (micros() - previousTime) / 1000000.0f;
    previousTime = micros();

    angleErrorRate = (angleError - previousAngleError) / timeDifference;
    previousAngleError = angleError;

    //if (!(angleErrorRate > 0.05) && !(angleErrorRate < -0.05)) {
    //    angleErrorRate = 0;
    //}

    return angleErrorRate;
}

float outputTorque() {
    angleError = targetAngle - tilt();


    return pConstant * (angleError) + dConstant * getAngleErrorRate();
}

void changeTerm (float change) {
    if (term == 'p') {
        pConstant = pConstant + change;
        Serial.print("P Value: ");
        Serial.println(pConstant);
    }
    else if (term == 'd') {
        dConstant = dConstant + change;
        Serial.print("D Value: ");
        Serial.println(dConstant);
    }
}

void tuning() {
    if (Serial.available() > 0) {
        int input = Serial.read();

        if (arrowTerm == 1) {
            arrowTerm = 2;
            return;
        }

        if (arrowTerm == 2) {
            if (input == 65) {
                changeTerm(0.05);
            }
            if (input == 66) {
                changeTerm(-0.05);
            }
            arrowTerm = 0;
            return;
        }

        if (input == 27) {
            arrowTerm = 1;
            return;
        }

        if (input == 'p') {
            term = 'p';
            Serial.println("Changing P term");
            return;
        }

        if (input == 'd') {
            term = 'd';
            Serial.println("Changing D term");
            return;
        }
        Serial.println("Invalid input");
    }
}
