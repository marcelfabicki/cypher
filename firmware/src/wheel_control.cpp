#include <Arduino.h>
#include "cypher_config.h"
#include "wheel_control.h"
#include <SimpleFOC.h>
#include <Wire.h>

namespace {
    TwoWire& I2C_1 = Wire;
    TwoWire& I2C_2 = Wire1;

    MagneticSensorI2C rightWheelEncoder(AS5600_I2C);
    MagneticSensorI2C leftWheelEncoder(AS5600_I2C);

    BLDCMotor rightWheelMotor(motorPolePairs);
    BLDCMotor leftWheelMotor(motorPolePairs);

    BLDCDriver3PWM rightWheelDriver(rightMotorPinA, rightMotorPinB, rightMotorPinC, motorEnablePin);
    BLDCDriver3PWM leftWheelDriver(leftMotorPinA, leftMotorPinB, leftMotorPinC, motorEnablePin);

}

void initialiseMotors() {
    // Initialise Encoders

    rightWheelEncoder.init(&I2C_1);
    leftWheelEncoder.init(&I2C_2);

    rightWheelEncoder.update();
    leftWheelEncoder.update();

    rightWheelMotor.linkSensor(&rightWheelEncoder);
    leftWheelMotor.linkSensor(&leftWheelEncoder);

    // Initialise Drivers
    rightWheelDriver.voltage_power_supply = supplyVoltage;
    leftWheelDriver.voltage_power_supply = supplyVoltage;


    if (!rightWheelDriver.init()) {
        Serial.println("Right wheel driver init failed");
        while (1);
    }

    if (!leftWheelDriver.init()) {
        Serial.println("Left wheel driver init failed");
        while (1);
    }

    rightWheelMotor.linkDriver(&rightWheelDriver);
    leftWheelMotor.linkDriver(&leftWheelDriver);

    // Initialise Motors
    rightWheelMotor.torque_controller = TorqueControlType::voltage;
    leftWheelMotor.torque_controller = TorqueControlType::voltage;
    rightWheelMotor.controller = MotionControlType::torque;
    leftWheelMotor.controller = MotionControlType::torque;

    rightWheelMotor.voltage_limit = motorVoltageLimit;
    leftWheelMotor.voltage_limit = motorVoltageLimit;

    rightWheelMotor.voltage_sensor_align = motorAlignmentVoltage;
    leftWheelMotor.voltage_sensor_align = motorAlignmentVoltage;

    if (!rightWheelMotor.init() ||
        !leftWheelMotor.init() ||
        !rightWheelMotor.initFOC() ||
        !leftWheelMotor.initFOC()) {
        
        digitalWrite(motorEnablePin, LOW);
        Serial.println("Motor initialization failed");

        while (true) {
            delay(100);
        }
    }

}

void driveMotors(float leftVoltage, float rightVoltage) {
    rightWheelMotor.move(rightVoltage);
    leftWheelMotor.move(leftVoltage);

    rightWheelMotor.loopFOC();
    leftWheelMotor.loopFOC();
}

float getWheelVelocity() {
    return (leftWheelMotor.shaft_velocity - rightWheelMotor.shaft_velocity) / 2.0f;
}