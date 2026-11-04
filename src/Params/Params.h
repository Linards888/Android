#pragma once
#include <Arduino.h>

// ============================================================
//  Every tunable value the robot uses, in one place.
// ------------------------------------------------------------
//  Each one is a plain global, so it can be:
//    - read or changed directly from your main.cpp (or anywhere else
//      that includes this header) like any other variable,
//    - read or changed live over BLE/Serial (see ParamRegistry.h,
//      Commands.h) by name,
//    - saved to / loaded from flash with ParamRegistry::save()/load().
//  Defaults live in Params.cpp - change them there, not here.
//
//  Adding a new tunable: declare it here, define+default it in
//  Params.cpp, then add one line to the table in ParamRegistry.cpp so
//  BLE/Serial/flash all pick it up.
// ============================================================

// ---- PID (wall following, see the RUNNING state in Folkrace.cpp) ----
// error = kright*right - kleft*left, in mm (positive = more room on the right).
extern float kp, ki, kd;
extern float kleft, kright;     // per-side sensor gain, 1.0 = as measured
extern int maxdelta;            // not used yet
extern int constraindelta;      // error is clamped to +-this (mm)
extern int constrainpid;        // PID output is clamped to +-this (drive units)

// ---- Drive speeds (drive units, 0..DRIVE_MAX) ----
extern int maxspeed;            // no wheel is ever driven faster than this
extern int minspeed;            // speed when the front wall is at minwalldistFront
extern int fspeed;              // cruise speed when the front is clear
extern int rspeed;              // not used yet (reverse speed)

// ---- Sensor thresholds (mm) ----
// Readings farther than these (or "no wall" readings) are capped to them.
extern int errorleftdist, errorrightdist;
// Front wall: slowing down + extra turning starts at frontslowdist and is
// at full strength at minwalldistFront.
extern int frontslowdist, minwalldistFront;
extern int kfront;              // extra turn added at full front strength (drive units)

// ---- Motor / actuator tuning (consumed by src/Motors/Drive.cpp) ----
extern int DRIVE_MAX;

extern int PWM_FREQ_HZ;
extern int PWM_RESOLUTION_BITS;

extern int ESC_MIN_US;
extern int ESC_NEUTRAL_US;
extern int ESC_MAX_US;

extern int STEER_MIN_DEG;
extern int STEER_CENTER_DEG;
extern int STEER_MAX_DEG;

extern int SERVO_PULSE_MIN_US;
extern int SERVO_PULSE_MAX_US;

// ---- Debug toggles ----
// Nothing here does anything by itself yet - these are just switches +
// intervals for whatever logging you wire up in Folkrace.cpp or your main.cpp, kept
// here so they're readable/settable/saveable the same way as everything
// else.
struct DebugState {
  bool logDistance = false;
  uint16_t logDistanceIntervalMs = 200;

  bool logSensors = false;
  uint16_t logSensorsIntervalMs = 200;

  bool logPid = false;
  uint16_t logPidIntervalMs = 200;

  bool bleTelemetry = false;
  uint16_t bleTelemetryIntervalMs = 250;
};
extern DebugState debugState;
