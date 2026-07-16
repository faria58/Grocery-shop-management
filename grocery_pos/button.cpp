#include "button.h"
#include "config.h"

void HoldButton::begin(int pin) {
  _pin = pin;
  pinMode(_pin, INPUT_PULLUP); // button wired to GND when pressed
}

PressAction HoldButton::update() {
  bool pressed = (digitalRead(_pin) == LOW);

  if (pressed && !_wasPressed) {
    _pressStart = millis();
    _longFired = false;
  } else if (pressed && _wasPressed && !_longFired) {
    if (millis() - _pressStart >= HOLD_THRESHOLD_MS) {
      _longFired = true;
      _wasPressed = pressed;
      return PressAction::Long;
    }
  } else if (!pressed && _wasPressed) {
    unsigned long heldFor = millis() - _pressStart;
    _wasPressed = pressed;
    if (_longFired) return PressAction::None; // already handled on the way down
    if (heldFor >= BUTTON_DEBOUNCE_MS) return PressAction::Short;
    return PressAction::None; // bounce
  }

  _wasPressed = pressed;
  return PressAction::None;
}

bool checkFactoryResetCombo(int pinA, int pinB, unsigned long holdMs) {
  if (holdMs == 0) return false;
  if (digitalRead(pinA) != LOW || digitalRead(pinB) != LOW) return false;

  Serial.println("Both buttons held at boot - hold for factory reset...");

  unsigned long start = millis();
  while (millis() - start < holdMs) {
    if (digitalRead(pinA) != LOW || digitalRead(pinB) != LOW) {
      Serial.println("Released early - factory reset cancelled.");
      return false;
    }
    delay(10);
  }
  return true;
}
