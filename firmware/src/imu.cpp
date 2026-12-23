#include "imu.h"
#include "cypher_config.h"
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
#include <math.h>

namespace {
    Adafruit_MPU6050 mpu;

    float tiltAngle;
    float timeDifference;
    unsigned long previousTime;

    float angularVelocity;
}
void initialiseIMU() {
    mpu.begin();
    mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
    mpu.setGyroRange(MPU6050_RANGE_250_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_44_HZ);
}

void readSensor() {
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    Serial.println(a.gyro.x);

    delay(100);
}

float tilt() {
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    angularVelocity = g.gyro.x + imuGyroError;

    timeDifference = (micros() - previousTime) / 1000000.0f;
    previousTime = micros();

    const float gyroWeight = imuTimeConstant / (imuTimeConstant + timeDifference);

    tiltAngle = gyroWeight * (tiltAngle + angularVelocity * timeDifference) + (1.0f - gyroWeight) * atan2f(a.acceleration.y + imuYAxisError, a.acceleration.z + imuZAxisError);
    return tiltAngle;
}

float getAngularVelocity() {
    return angularVelocity;
}

float getTiltAngle() {
    return tiltAngle;
}