// button.h
// -----------------------------------------------------------------------
// Non-blocking short-press vs. long-hold detection, so each of the two
// physical buttons can drive two different actions:
//   - Held past HOLD_THRESHOLD_MS -> fires Long immediately (no need to
//     release first).
//   - Released before that, but after the debounce window -> fires
//     Short on release.
//   - Anything shorter than the debounce window -> ignored (bounce).
// -----------------------------------------------------------------------
#pragma once
#include <Arduino.h>

enum class PressAction { None, Short, Long };

class HoldButton {
public:
  void begin(int pin);
  PressAction update(); // call every loop() iteration

private:
  int _pin = -1;
  bool _wasPressed = false;
  bool _longFired = false;
  unsigned long _pressStart = 0;
};

// Call once near the top of setup(), before anything else reads these
// pins. If both are held down continuously for holdMs, returns true and
// the caller should factory-reset. Returns false immediately if either
// button isn't held at boot, or holdMs is 0.
bool checkFactoryResetCombo(int pinA, int pinB, unsigned long holdMs);
