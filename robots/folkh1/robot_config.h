#pragma once

/* ============================================================
 *  ROBOT: FolkH1
 * ============================================================
 *  ESP32-C3 SuperMini, L298N driving two DC gear motors
 *  (differential drive), 3x VL53L0X ToF (front, 45 deg left,
 *  45 deg right).
 *
 *  Build / upload:  pio run -e folkh1 -t upload
 * ============================================================
 */

#define ROBOT_NAME     "FolkH1"   // BLE name the phone app sees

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

// L298N is slow - above ~5kHz it loses a lot of torque.
#define ROBOT_PWM_FREQ_HZ 2000


// ---- Pin rules (ESP32-C3 SuperMini) ----
//   Usable GPIOs: 0-10, 20, 21 (20/21 = UART RX/TX).
//   2, 8, 9  - boot strapping pins. They must not be pulled LOW at
//              power-on: 9 is the BOOT button (LOW = download mode),
//              8 also drives the onboard blue LED. Used here for ToF
//              XSHUT (2) and I2C (8/9) - fine, because the ToF boards
//              have pull-ups on those lines.
//   18 / 19  - native USB D-/D+, don't use.
//   Analog (Sharp) - ADC1 is GPIO 0-4.

// ---- I2C bus for the ToF sensors ----
constexpr int TOF_SDA_PIN = 8;
constexpr int TOF_SCL_PIN = 9;

// ---- ToF sensors ----
// Name = {XSHUT_PIN, I2C_ADDRESS, ANGLE_DEGREES}, -1 = not connected
inline TOFSensor Front     = {2, 0x30, 0};
inline TOFSensor Right     = {4, 0x31, 45};
inline TOFSensor Left      = {3, 0x32, -45};
inline TOFSensor RightSide = {-1, 0x33, 90};
inline TOFSensor LeftSide  = {-1, 0x34, -90};

// ---- Motors ----
// L298N with the ENA/ENB jumpers left on (always enabled), so there is
// no PWM pin: speed is PWM'd straight onto IN1/IN2 and IN3/IN4.
// If a wheel spins the wrong way, swap its two IN pins here.
inline DCMotorPins MotorLeft  = {-1, 5, 6};   // IN1, IN2
inline DCMotorPins MotorRight = {-1, 7, 10};  // IN3, IN4
