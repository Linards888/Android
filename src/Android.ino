#include "Utils/DeltaTime.h"
#include "Utils/RobotState.h"
#include "Utils/PIDAlgorithm.h"
#include "Utils/Libraries.h"

// Private race algorithm: a separate private repo, cloned into
// lib/folkrace-algorithm (gitignored). Without it, the robot uses the
// public PID wall-follower below.
#if __has_include(<MyAlgorithm.h>)
  #include <MyAlgorithm.h>
  #define HAS_MY_ALGORITHM 1
#else
  #define HAS_MY_ALGORITHM 0
#endif

Preferences pref;
static DeltaTime dt;
static PIDC pid{kp, ki, kd};

unsigned long countdownStartTime = 0;
const unsigned long COUNTDOWN_DURATION = 5000; //milliseconds
RobotState currentState = IDLE;

// How often the PID runs. ToF sensors only give a new reading every
// ~33ms anyway; this mostly keeps dt sane with fast Sharp sensors.
const unsigned long CONTROL_PERIOD_MS = 10;
// Below this much left/right difference (mm) the front-wall turn keeps
// going the way it was already turning, instead of flip-flopping.
const int TURN_DEADBAND_MM = 30;

void setup() {
  Serial.begin(115200);

  pref.begin("Folkrace");
  ParamRegistry::load(pref);

  Drive::setup();

#if Is_TOF
  Tof::setupAll();
#endif

#if Is_Sharp
  Sharp::setupAll();
#endif

#if Is_blueTooth
  RobotBLE::begin();
#endif

  // ---- Manual parameter overrides ----
  // Every tunable in src/Params/Params.h is a plain global
  // Anything you set here wins last.
  // kp = 1.2f;
}

void loop(){
  Commands::pollSerial();

  switch (currentState){
    case IDLE:
      Drive::stop();
    break;
    case CALIBRATION:
      Serial.println("calibration not implemented yet");
      currentState = IDLE;
    break;
    case READY:
    break;
    case FORWARD:
    break;
    case BACKWARDS:
    break;
    case COUNTDOWN:
      if (millis() - countdownStartTime >= COUNTDOWN_DURATION) {
        pid.reset();
        dt.reset();
#if HAS_MY_ALGORITHM
        MyAlgorithm::reset();
#endif
        currentState = RUNNING;
      }
    break;
    case RUNNING:
      static unsigned long lastControlMs = 0;
      static int turnDir = 1; // +1 right, -1 left
      static unsigned long lastLogMs = 0;

      unsigned long now = millis();
      if (now - lastControlMs < CONTROL_PERIOD_MS) return;
      lastControlMs = now;

      readDistances();
      dt.update();

#if HAS_MY_ALGORITHM
      {
        MyAlgorithm::Output out = MyAlgorithm::step(dist_left, dist_front, dist_right, dt.get());
        applyDrive(out.speed, out.steer);
      }
#else

      // 1. Wall following: stay in the middle between the left and right walls.
      float error = kright * dist_right - kleft * dist_left;
      error = constrain(error, (float)-constraindelta, (float)constraindelta);
      float correction = pid.update(error, dt.get(), constrainpid);

      // 2. Front wall: the closer it is, the slower we go and the harder we
      //    turn - towards whichever side has more room.
      float closeness = frontCloseness(dist_front);
      if (error > TURN_DEADBAND_MM) turnDir = 1;
      else if (error < -TURN_DEADBAND_MM) turnDir = -1;

      int speed = fspeed - (int)(closeness * (fspeed - minspeed));
      int steer = (int)(correction + closeness * kfront * turnDir);

      applyDrive(speed, steer);

      if (debugState.logPid && now - lastLogMs >= debugState.logPidIntervalMs) {
        lastLogMs = now;
        Serial.printf("L=%d F=%d R=%d err=%.0f pid=%.0f close=%.2f speed=%d steer=%d\n",
                      dist_left, dist_front, dist_right, error, correction, closeness, speed, steer);
      }
#endif
    break;

  }

}
