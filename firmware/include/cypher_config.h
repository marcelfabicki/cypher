#pragma once

// Pin assignments

constexpr int lowerLeftServoPin = 18;
constexpr int lowerRightServoPin = 33;
constexpr int upperLeftServoPin = 19;
constexpr int upperRightServoPin = 32;

// Variable assignments
constexpr float upperLegLength = 80.1;
constexpr float lowerLegLength = 136.25;

constexpr float pi = 3.14159;

constexpr float upperServoError = -7.0f;
constexpr float lowerServoError = -4.0f;

constexpr double imuGyroError = 0.08443;
constexpr float imuYAxisError = 0.08;
constexpr float imuZAxisError = - 0.22;

constexpr float imuTimeConstant = 0.4f;