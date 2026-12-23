#pragma once

// Servo pins
constexpr int lowerLeftServoPin = 18;
constexpr int lowerRightServoPin = 33;
constexpr int upperLeftServoPin = 19;
constexpr int upperRightServoPin = 32;

// Motor driver pins
constexpr int rightMotorPinA = 25;
constexpr int rightMotorPinB = 26;
constexpr int rightMotorPinC = 27;
constexpr int leftMotorPinA = 14;
constexpr int leftMotorPinB = 12;
constexpr int leftMotorPinC = 13;
constexpr int motorEnablePin = 4;

// I2C
constexpr int wireSdaPin = 21;
constexpr int wireSclPin = 22;
constexpr int wire1SdaPin = 5;
constexpr int wire1SclPin = 15;
constexpr int i2cFrequency = 400000;

// Wheel motors
constexpr int motorPolePairs = 11;
constexpr float supplyVoltage = 11.1f;
constexpr float motorVoltageLimit = 9.0f;
constexpr float motorAlignmentVoltage = 4.0f;

// Leg dimensions
constexpr float upperLegLength = 80.1;
constexpr float lowerLegLength = 136.25;

constexpr float pi = 3.14159;

// Servo calibration
constexpr float minUpperServoAngle = 7.5f;
constexpr float upperServoError = -7.0f;
constexpr float lowerServoError = -4.0f;

// IMU calibration and filtering
constexpr double imuGyroError = 0.08443;
constexpr float imuYAxisError = 0.08;
constexpr float imuZAxisError = - 0.22;

constexpr float imuTimeConstant = 0.4f;

// Controller gains
constexpr float defaultKp = 71.0f;
constexpr float defaultKd = 1.4f;
constexpr float Kv = 0.005f;
constexpr float Ki = 0.0005f;

// Controller limits
constexpr float maxTargetAngle = 0.035f; // rad
constexpr float maxVelocityIntegral = 10.0f; // rad
