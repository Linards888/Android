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
it as a git submodule, so it stays a normal checkout of this repo:

```
my-robots/
├── platformio.ini            one [env:<robot>] per robot
├── lib/FolkraceCore/         ← this repo, as a git submodule
├── robots/
│   ├── robot1/robot_config.h
│   └── robot2/robot_config.h
└── src/main.cpp              calls Folkrace::setup() / Folkrace::loop()
```

```bash
git init my-robots
cd my-robots
git submodule add https://github.com/Linards888/Android.git lib/FolkraceCore
```

Copy `examples/basic/main.cpp` to `src/main.cpp`, and
`examples/basic/robot_config.h` to `robots/<robot>/robot_config.h`, then
add one env per robot to `platformio.ini`:

```ini
[env]
platform = https://github.com/pioarduino/platform-espressif32/releases/download/stable/platform-espressif32.zip
framework = arduino
monitor_speed = 115200

[env:robot1]
board = esp32dev
build_flags =
    -I robots/robot1
```

`-I robots/robot1` is what picks the robot: the core includes the
`robot_config.h` it finds there.

```bash
pio run                       # build every robot
pio run -e robot1 -t upload   # build + upload one robot
```

## Getting a new version of the core

In the robot project:

```bash
git submodule update --remote lib/FolkraceCore
pio run
git commit -am "Update FolkraceCore"
```

## Changing the core from a robot project

`lib/FolkraceCore` is a real checkout of this repo, so you can edit it
in place, build your robots with the change, and then commit and push it
from inside that folder:

```bash
cd lib/FolkraceCore
git switch main
git commit -am "Add ..."
git push
cd ../..
git commit -am "Update FolkraceCore"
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
