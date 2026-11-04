# Setup

This repo is **FolkraceCore**: the part of the firmware that is the same
for every robot (sensors, motors, PID, BLE/Serial tuning).
It isn't set up for any robot. Each robot is its own project with a
copy of this core, its own `main.cpp` with the robot's logic, and a
`config.h` describing the robot.

```
library.json              makes this repo a PlatformIO library
src/                      the core (no settings - those are in each robot's config.h)
examples/basic/           a robot project - copy it to start yours
  main.cpp                setup(), loop(), state machine, wall following
  config.h                features, pins and the shared pin types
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
    ├── main.cpp              the robot's logic - this is what you change
    └── config.h              this robot's features and pins
```

1. Copy this repo's `src/` folder to `robot1/src/core/`.
2. Copy `examples/basic/main.cpp` and `examples/basic/config.h`
   into `robot1/src/`.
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
    -I src/core
```

`-I src` lets `src/core` find the robot's `config.h`; `-I src/core`
lets `main.cpp` write `#include "Utils/Libraries.h"`.

```bash
cd robot1
pio run -t upload
```

## Getting a new version of the core

Replace the robot's `src/core/` with a fresh copy of this repo's `src/`.
Keep changes to the core in this repo, not in a robot's copy, so every
robot can get them. A script that does the copy for every robot folder
saves doing it by hand.
