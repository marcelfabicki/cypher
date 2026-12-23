#include "pid_control.h"
#include "imu.h"
#include "cypher_config.h"
#include <Wire.h>
#include <Arduino.h>
#include "wheel_control.h"


float proportionalTorque;
float Kp = 71;
float Kd = 1.4f;
float Kv = 0.005f;
float Ki = 0.0005f;
float targetAngle = 0;
float velocityIntegral = 0;

float angleError;

char term;
int arrowTerm = 0;

float timeDifference;
unsigned long previousTime = 0;

float outputTorque() {
    unsigned long currentTime = micros();
    timeDifference = (currentTime - previousTime) / 1000000.0f;

    if (previousTime == 0 || timeDifference > 0.02f) {
        timeDifference = 0;
    }

    previousTime = currentTime;

    float velocity = getWheelVelocity();

    velocityIntegral += velocity * timeDifference;
    velocityIntegral = constrain(velocityIntegral, -10.0f, 10.0f);

    targetAngle = constrain(Kv * velocity + Ki * velocityIntegral, -0.035f, 0.035f);

    angleError = targetAngle - tilt();

    return Kp * angleError + Kd * -getAngularVelocity();
}

void changeTerm (float change) {
    if (term == 'p') {
        Kp = Kp + change;
        Serial.print("P Value: ");
        Serial.println(Kp);
    }
    else if (term == 'd') {
        Kd = Kd + change;
        Serial.print("D Value: ");
        Serial.println(Kd);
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
                changeTerm(term == 'p' ? 1.0f : 0.05f);
            }
            if (input == 66) {
                changeTerm(term == 'p' ? -1.0f : -0.05f);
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
