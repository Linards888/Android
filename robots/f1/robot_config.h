#pragma once

/* ============================================================
 *  ROBOT: F1
 * ============================================================
 *  ESP32 DevKit (WROOM-32), one BLDC drive motor through an ESC,
 *  steering servo, 2x VL53L0X ToF (45 deg left, 45 deg right).
 *
 *  Build / upload:  pio run -e f1 -t upload
 * ============================================================
 */

#define ROBOT_NAME     "F1"   // BLE name the phone app sees

//Select one or multiple
#define Is_Sharp       0
#define Is_TOF         1
#define Is_vl53l8cx    0

//Select only one and servo if necesary
#define DCOneMotor      0
#define DCTwoMotors     0
#define DCtank          0
#define BLDCOneMotor    1
#define BLDCTwoMotors   0
#define BLDCtank        0
#define Is_servo        1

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
inline TOFSensor Front     = {-1, 0x30, 0};
inline TOFSensor Right     = {19, 0x31, 45};
inline TOFSensor Left      = {18, 0x32, -45};
inline TOFSensor RightSide = {-1, 0x33, 90};
inline TOFSensor LeftSide  = {-1, 0x34, -90};

// ---- Motors ----
// Name = {SIGNAL_PIN}
inline BLDCMotorPins Motor = {32};
inline SteeringPins Steering = {15};
