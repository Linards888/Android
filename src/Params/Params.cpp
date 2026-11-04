#include "Params.h"
#include "config.h"

// Starting points for a ~20cm robot on a ~1m wide track - tune on the
// real robot (see Params.h for what each one does).

// ---- PID ----
float kp = 0.3f, ki = 0.0f, kd = 0.01f;
float kleft = 1.0f, kright = 1.0f;
int maxdelta = 0, constrainpid = 150, constraindelta = 400;

// ---- Drive speeds ----
int maxspeed = 255, minspeed = 70, fspeed = 180, rspeed = 120;

// ---- Sensor thresholds ----
int errorleftdist = 800, errorrightdist = 800;
int frontslowdist = 600, minwalldistFront = 150;
int kfront = 150;

// ---- Motor / actuator tuning ----
// Same defaults the original Android.ino had these as.
int DRIVE_MAX = 255;

#ifndef ROBOT_PWM_FREQ_HZ
  #define ROBOT_PWM_FREQ_HZ 20000
#endif
int PWM_FREQ_HZ = ROBOT_PWM_FREQ_HZ;  // per robot, see the robot's config.h
int PWM_RESOLUTION_BITS = 8;  // 0-255 duty steps

int ESC_MIN_US = 1000;      // full reverse (or full-off, on ESCs with no reverse)
int ESC_NEUTRAL_US = 1500;  // stop
int ESC_MAX_US = 2000;      // full forward

int STEER_MIN_DEG = 45;
int STEER_CENTER_DEG = 90;
int STEER_MAX_DEG = 135;

int SERVO_PULSE_MIN_US = 500;   // 0 degrees
int SERVO_PULSE_MAX_US = 2500;  // 180 degrees

// ---- Debug ----
DebugState debugState;
