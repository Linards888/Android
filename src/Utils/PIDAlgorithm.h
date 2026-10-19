#pragma once
#include "Arduino.h"

// PID controller. The gains are references to the globals in Params.h,
// so changing kp/ki/kd over BLE/Serial takes effect immediately.
//
// Usage:
//   PIDC pid{kp, ki, kd};
//   pid.reset();                                   // when starting a run
//   float out = pid.update(error, dtSeconds, 150); // every control step
struct PIDC {
  float& kp;
  float& ki;
  float& kd;

  float integral = 0.0f;
  float previousError = 0.0f;
  bool hasPrevious = false;

  void reset() {
    integral = 0.0f;
    previousError = 0.0f;
    hasPrevious = false;
  }

  // error:       setpoint - measurement (any unit, here millimeters).
  // dtSeconds:   time since the previous update().
  // outputLimit: output is clamped to [-outputLimit, outputLimit]; the
  //              integral is clamped too so it can't wind up past it.
  float update(float error, float dtSeconds, float outputLimit) {
    if (dtSeconds <= 0.0f) dtSeconds = 0.001f;

    float P = kp * error;

    integral += error * dtSeconds;
    if (ki != 0.0f) {
      float maxIntegral = outputLimit / fabsf(ki);
      integral = constrain(integral, -maxIntegral, maxIntegral);
    }
    float I = ki * integral;

    // No derivative on the very first step - there's nothing to compare to.
    float D = hasPrevious ? kd * (error - previousError) / dtSeconds : 0.0f;
    previousError = error;
    hasPrevious = true;

    return constrain(P + I + D, -outputLimit, outputLimit);
  }
};
