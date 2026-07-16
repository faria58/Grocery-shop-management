// feedback.h
// -----------------------------------------------------------------------
// Drives CONTROL_GPIO in distinct patterns so the cashier gets physical
// confirmation (relay click, LED, buzzer) without watching the serial
// log for every scan.
// -----------------------------------------------------------------------
#pragma once
#include <Arduino.h>

class Feedback {
public:
  void begin(int pin);

  void success(); // one medium LOW pulse - item added / sale finalized
  void error();    // several short LOW pulses - rejected scan / empty cart
  void cancel();   // two medium LOW pulses - sale cancelled

private:
  int _pin = -1;
};

extern Feedback feedback;
