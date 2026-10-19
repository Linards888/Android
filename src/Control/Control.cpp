#include "../Utils/Libraries.h"

int dist_left, dist_front, dist_right;

// ---- Sensors ----

int capDistance(uint16_t mm, int cap) {
  if (mm == 0xFFFF || mm > cap) return cap;
  return mm;
}

void readDistances() {
#if Is_TOF
  dist_left  = capDistance(Tof::read(Left),  errorleftdist);
  dist_front = capDistance(Tof::read(Front), frontslowdist);
  dist_right = capDistance(Tof::read(Right), errorrightdist);
#else
  dist_left  = capDistance(Sharp::read(SharpLeft),  errorleftdist);
  dist_front = capDistance(Sharp::read(SharpFront), frontslowdist);
  dist_right = capDistance(Sharp::read(SharpRight), errorrightdist);
#endif
}

float frontCloseness(int front) {
  if (front >= frontslowdist) return 0.0f;
  if (front <= minwalldistFront || frontslowdist <= minwalldistFront) return 1.0f;
  return (float)(frontslowdist - front) / (frontslowdist - minwalldistFront);
}

// ---- Motors ----

void applyDrive(int speed, int steer) {
#if Is_servo
  Drive::steer(steer);
  #if DCOneMotor || BLDCOneMotor
    Drive::drive(speed);
  #else
    Drive::drive(speed, speed);
  #endif
#else
  // Differential drive: to turn right the left side goes faster.
  int left  = constrain(speed + steer, -maxspeed, maxspeed);
  int right = constrain(speed - steer, -maxspeed, maxspeed);
  Drive::drive(left, right);
#endif
}
