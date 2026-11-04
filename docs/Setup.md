# Setup

This repo is **FolkraceCore**: the part of the firmware that is the same
for every robot (sensors, motors, PID wall following, BLE/Serial tuning).
It isn't set up for any robot. Each robot is its own project with a
copy of this core and a small `robot_config.h` describing the robot.

```
library.json              makes this repo a PlatformIO library
src/                      the core
  Folkrace.h              what a robot project calls: setup(), loop(), useAlgorithm()
  config.h                shared settings, includes the robot's robot_config.h
examples/basic/           smallest robot project - copy it to start yours
  main.cpp
  robot_config.h
platformio.ini            builds examples/basic, to check the core compiles
```

## Making a robot project

Every robot is its own PlatformIO project (it can be in a private repo)
with the whole firmware in it: a copy of this repo's `src/` in
`src/core/`, plus the robot's own files.

```
robot1/
├── platformio.ini
└── src/
    ├── core/                 copy of this repo's src/ - don't edit it there
    ├── main.cpp              calls Folkrace::setup() / Folkrace::loop()
    └── robot_config.h        this robot's features and pins
```

1. Copy this repo's `src/` folder to `robot1/src/core/`.
2. Copy `examples/basic/main.cpp` and `examples/basic/robot_config.h`
   into `robot1/src/`, and change the include in `main.cpp` to
   `#include "core/Folkrace.h"`.
3. Give the robot a `platformio.ini`:

```ini
[env:robot1]
platform = https://github.com/pioarduino/platform-espressif32/releases/download/stable/platform-espressif32.zip
board = esp32dev
framework = arduino
monitor_speed = 115200
lib_deps =
    pololu/VL53L0X@^1.3.1
build_flags =
    -I src
```

`-I src` lets `src/core` find the robot's `robot_config.h`.

```bash
cd robot1
pio run -t upload
```

## Getting a new version of the core

Replace the robot's `src/core/` with a fresh copy of this repo's `src/`.
Keep changes to the core in this repo, not in a robot's copy, so every
robot can get them. A script that does the copy for every robot folder
saves doing it by hand.

## Your own driving algorithm

Without one, the robot drives with the built-in PID wall-follower. To
use your own, write a step function in your robot project and register
it in `setup()`:

```cpp
#include "core/Folkrace.h"

Folkrace::DriveCommand myStep(int left, int front, int right, float dt) {
  return {150, (right - left) / 3};   // {speed, steer}, steer > 0 = right
}

void setup() {
  Folkrace::setup();
  Folkrace::useAlgorithm(myStep);
}

void loop() {
  Folkrace::loop();
}
```
