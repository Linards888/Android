# Setup

This repo is **FolkraceCore**: the part of the firmware that is the same
for every robot (sensors, motors, PID wall following, BLE/Serial tuning).
It isn't set up for any robot. Each robot is described by a small
`robot_config.h` in your own robot project, which uses this repo as a
library.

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

Your robots get their own repo (it can be private). The core goes into
it as a git submodule called `shared/`, and every robot is its own
PlatformIO project next to it:

```
my-robots/
├── shared/                   ← this repo, as a git submodule
├── robot1/
│   ├── platformio.ini
│   └── src/
│       ├── main.cpp          calls Folkrace::setup() / Folkrace::loop()
│       └── robot_config.h    this robot's features and pins
└── robot2/
    └── ...
```

```bash
git init my-robots
cd my-robots
git submodule add https://github.com/Linards888/Android.git shared
```

Copy `examples/basic/main.cpp` and `examples/basic/robot_config.h` into
`robot1/src/`, and give the robot a `platformio.ini`:

```ini
[env:robot1]
platform = https://github.com/pioarduino/platform-espressif32/releases/download/stable/platform-espressif32.zip
board = esp32dev
framework = arduino
monitor_speed = 115200
lib_deps =
    FolkraceCore=symlink://../shared
build_flags =
    -I src
```

`-I src` lets the core find the robot's `robot_config.h`.

Open the robot's folder (e.g. `robot1/`) in VS Code, or from a terminal:

```bash
cd robot1
pio run -t upload
```

## Getting a new version of the core

In the robot repo:

```bash
git submodule update --remote shared
git commit -am "Update shared"
```

## Changing the core from a robot repo

`shared/` is a real checkout of this repo, so you can edit it in place,
build your robots with the change, and then commit and push it from
inside that folder:

```bash
cd shared
git switch main
git commit -am "Add ..."
git push
cd ..
git commit -am "Update shared"
```

## Your own driving algorithm

Without one, the robot drives with the built-in PID wall-follower. To
use your own, write a step function in your robot project and register
it in `setup()`:

```cpp
#include <Folkrace.h>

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
