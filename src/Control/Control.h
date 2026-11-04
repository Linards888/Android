#pragma once
#include <Arduino.h>

// Helpers used by the RUNNING state in Folkrace.cpp: reading the
// distance sensors and turning (speed, steer) into motor commands.

// Latest distances in mm, already capped (see readDistances()).
extern int dist_left, dist_front, dist_right;

// ---- Sensors ----

// 65535 = no reading / out of range -> treat as "far away" (cap).
int capDistance(uint16_t mm, int cap);

// Reads front + 45 degree left/right sensors (ToF, or Sharp if Is_TOF is
// off) into dist_left / dist_front / dist_right.
void readDistances();

// 0.0 = front is clear (>= frontslowdist)
// 1.0 = front wall is at or closer than minwalldistFront
float frontCloseness(int front);

// ---- Motors ----

// speed: forward speed. steer: positive = turn right. Both in drive units.
void applyDrive(int speed, int steer);
