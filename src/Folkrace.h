#pragma once

// ============================================================
//  Folkrace core - the part of the firmware that is the same
//  for every robot.
// ------------------------------------------------------------
//  A robot project provides:
//    - robot_config.h (features + pins), found through a
//      build flag like -I robots/<robot>
//    - a main.cpp that calls Folkrace::setup() / loop()
//  See examples/basic for a complete one.
// ============================================================

namespace Folkrace {

// speed: forward speed. steer: positive = turn right. Both in drive units.
struct DriveCommand {
  int speed;
  int steer;
};

// Called every control period while RUNNING, with the latest distances
// in mm and the time since the last call in seconds.
using AlgorithmStep = DriveCommand (*)(int left, int front, int right, float dt);
// Called once when the countdown ends, right before the race starts.
using AlgorithmReset = void (*)();

// Call from setup() / loop() in your main.cpp.
void setup();
void loop();

// Drive with your own algorithm instead of the built-in PID
// wall-follower. Call it in setup(); pass nullptr to go back to the PID.
void useAlgorithm(AlgorithmStep step, AlgorithmReset reset = nullptr);

}
