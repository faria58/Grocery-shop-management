#include "feedback.h"
#include "config.h"

Feedback feedback;

void Feedback::begin(int pin) {
  _pin = pin;
  pinMode(_pin, OUTPUT);
  digitalWrite(_pin, HIGH); // idle
}

void Feedback::success() {
  digitalWrite(_pin, LOW);
  delay(SUCCESS_PULSE_MS);
  digitalWrite(_pin, HIGH);
}

void Feedback::error() {
  for (int i = 0; i < ERROR_PULSE_COUNT; i++) {
    digitalWrite(_pin, LOW);
    delay(ERROR_PULSE_MS);
    digitalWrite(_pin, HIGH);
    delay(ERROR_PULSE_MS);
  }
}

void Feedback::cancel() {
  for (int i = 0; i < CANCEL_PULSE_COUNT; i++) {
    digitalWrite(_pin, LOW);
    delay(CANCEL_PULSE_MS);
    digitalWrite(_pin, HIGH);
    delay(CANCEL_PULSE_MS);
  }
}
