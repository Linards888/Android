#pragma once
#include <stdint.h>

/* ============================================================
 *  CONFIGURATION
 * ============================================================
 *  Only things that are the same on every robot live here.
 *  Features, pins and the robot's name are in
 *  robots/<robot>/robot_config.h - platformio.ini picks which
 *  one gets included (build flag -I robots/<robot>).
 *
 *  New robot: copy a folder in robots/, edit it, and add an
 *  [env:<robot>] block to platformio.ini.
 * ============================================================
 */

#define Is_Esp32       1

const float ADC_MAX = 4095.0;  // ESP32 ADC is 12-bit
const float ADC_VREF = 3.3;    // ESP32 ADC reference voltage, in volts


// Every pin global in robot_config.h is `inline` so it can be included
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


// ---- The robot being built ----
#if !__has_include("robot_config.h")
  #error "No robot selected - build with an env from platformio.ini, e.g. pio run -e folkh1"
#endif
#include "robot_config.h"

#ifndef ROBOT_NAME
  #error "robot_config.h must #define ROBOT_NAME"
#endif

#ifndef ROBOT_PWM_FREQ_HZ
  #define ROBOT_PWM_FREQ_HZ 20000
#endif
