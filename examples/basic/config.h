#pragma once
#include <stdint.h>

/* ============================================================
 *  EXAMPLE ROBOT - copy this file into your robot project
 * ============================================================
 *  ESP32 DevKit (WROOM-32), H-bridge driving two DC motors
 *  (differential drive), 3x VL53L0X ToF (front, 45 deg left,
 *  45 deg right).
 * ============================================================
 */

// ---- Shared types (the same on every robot) ----
// The main code in src/core uses these. Updates don't change this
// file, so if the main code in Android ever changes them, copy the
// change here by hand.

#define Is_Esp32       1

const float ADC_MAX = 4095.0;  // ESP32 ADC is 12-bit
const float ADC_VREF = 3.3;    // ESP32 ADC reference voltage, in volts


// Every pin global below is `inline` so this file can be included
// from several .cpp files without "multiple definition" link errors, and
// so every file sees the same object (Tof::read()/Sharp::read() match
// sensors by address). Use -1 for "not connected".

// ---- Sensor list ----
struct TOFSensor {
  int8_t pin;
  uint16_t address;
  int16_t angle;
};

struct SharpSensor {
  int8_t pin;
  int16_t angle;
};


// ---- Motor pins ----
// Only the struct(s) matching the robot's motor selection actually get
// used - see src/Motors/Drive.h for the drive(left, right) API that
// works the same way regardless of which type you picked.
//
// DC motors - driven through an H-bridge (L298N, TB6612, DRV8833, ...):
//   pwm - PWM speed pin. Set to -1 if your driver takes two PWM inputs
//         instead of a single PWM + direction pins (e.g. some DRV8871/
//         TB6612-style boards driven IN1=PWM/IN2=PWM) - then wire speed
//         through in1/in2 directly and Drive.cpp will PWM those instead.
//   in1/in2 - direction pins. Leave in2 at -1 if your driver only needs
//         a single direction pin (PWM + DIR style).
struct DCMotorPins {
  int8_t pwm;
  int8_t in1;
  int8_t in2;
};

// BLDC motors - driven through an ESC that takes a standard RC PWM/PPM
// signal (a 1000-2000us pulse), exactly like a servo.
struct BLDCMotorPins {
  int8_t signal;
};

// Steering servo (used when Is_servo is on).
struct SteeringPins {
  int8_t signal;
};

#define ROBOT_NAME     "Folkrace"   // BLE name the phone app sees

//Select one or multiple
#define Is_Sharp       0
#define Is_TOF         1
#define Is_vl53l8cx    0

//Select only one and servo if necesary
#define DCOneMotor      0
#define DCTwoMotors     1
#define DCtank          0
#define BLDCOneMotor    0
#define BLDCTwoMotors   0
#define BLDCtank        0
#define Is_servo        0

//Select features
#define Is_blueTooth   1
#define Is_IMU         0
#define Telemetry      0
#define spaceControl   0

#define ROBOT_PWM_FREQ_HZ 20000  // 20kHz - above human hearing


// ---- Pin rules (ESP32 DevKit / WROOM-32) ----
//   NEVER use 6-11    - wired to the on-module flash, the chip crashes.
//   Avoid 0, 2, 12, 15 - boot strapping pins; 12 held HIGH at power-on
//                       stops the board from booting.
//   21 / 22           - default I2C SDA / SCL, used by the ToF sensors.
//   34-39             - input only (no pull-ups) - fine for Sharp sensors.
//   Analog (Sharp)    - use ADC1 pins (32-39); ADC2 stops working while
//                       WiFi is on.

// ---- I2C bus for the ToF sensors ----
constexpr int TOF_SDA_PIN = 21;
constexpr int TOF_SCL_PIN = 22;

// ---- ToF sensors ----
// Name = {XSHUT_PIN, I2C_ADDRESS, ANGLE_DEGREES}, -1 = not connected
inline TOFSensor Front     = {13, 0x30, 0};
inline TOFSensor Right     = {16, 0x31, 45};
inline TOFSensor Left      = {17, 0x32, -45};
inline TOFSensor RightSide = {-1, 0x33, 90};
inline TOFSensor LeftSide  = {-1, 0x34, -90};

// ---- Motors ----
// Name = {PWM_PIN, IN1_PIN, IN2_PIN}
inline DCMotorPins MotorLeft  = {25, 26, 27};
inline DCMotorPins MotorRight = {14, 32, 33};
