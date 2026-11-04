# Setup

## Project layout

```
platformio.ini            one [env:<robot>] per robot
robots/
  folkh1/robot_config.h   ESP32-C3 SuperMini, L298N, 3x ToF
  f1/robot_config.h       ESP32 DevKit, BLDC + ESC, servo, 2x ToF
src/                      shared code, the same for every robot
  config.h                shared settings, includes the robot's robot_config.h
lib/folkrace-algorithm/   optional private algorithm (not in this repo)
```

All robots are built from the same `main` branch. What makes a robot
different (its features, pins, BLE name) is only in its
`robots/<robot>/robot_config.h`.

## Building and uploading

Install [PlatformIO](https://platformio.org/install/ide?install=vscode), then:

```bash
pio run                            # build every robot
pio run -e folkh1 -t upload        # build + upload one robot
pio device monitor -e folkh1       # serial monitor
```

In VS Code, pick the robot in the PlatformIO environment switcher in the
status bar, then press Upload.

Run `pio run` before committing: it checks that a change made for one
robot didn't break the others. GitHub Actions runs the same check on
every push.

## Adding a robot

1. Copy a folder in `robots/`, e.g. `robots/f1` to `robots/f2`.
2. Edit `robots/f2/robot_config.h`: name, features, pins.
3. Add a block to `platformio.ini`:

   ```ini
   [env:f2]
   board = esp32dev
   build_flags =
       -I robots/f2
   ```

4. `pio run -e f2 -t upload`

Tuned values (PID gains, speeds) are stored on the robot itself (see
[Calibration](Calibration.md)), so `robot_config.h` only holds hardware.

## Private algorithm

The public firmware drives with a PID wall-follower. A private algorithm
can live in its own private repo and be cloned into
`lib/folkrace-algorithm` (gitignored here):

```bash
git clone https://github.com/<you>/folkrace-algorithm.git lib/folkrace-algorithm
```

If `lib/folkrace-algorithm` has a `MyAlgorithm.h`, the firmware uses it
in the RUNNING state instead of the PID. Without the folder, everything
builds with the public PID. The interface it has to provide:

```cpp
namespace MyAlgorithm {
  struct Output { int speed; int steer; };   // steer > 0 = turn right
  void reset();                              // race start
  Output step(int left, int front, int right, float dt);  // mm, seconds
}
```
