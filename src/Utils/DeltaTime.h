#pragma once
#include <Arduino.h>

// Time between two update() calls, in seconds.
struct DeltaTime {
	unsigned long currentTime = 0;
	unsigned long oldTime = 0;
	float dt = 0.0f;

	void update() {
		currentTime = micros();
		dt = (currentTime - oldTime) / 1000000.0f;
		oldTime = currentTime;
	}

	float get() {
		return dt;
	}

	// Call when (re)starting, so the first update() doesn't return the
	// whole time since boot.
	void reset() {
		oldTime = micros();
		dt = 0.0f;
	}
};
