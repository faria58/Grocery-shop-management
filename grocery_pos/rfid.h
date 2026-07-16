// rfid.h
// -----------------------------------------------------------------------
// Thin wrapper around the J4210U UHF RFID reader library.
// -----------------------------------------------------------------------
#pragma once
#include <Arduino.h>
#include <J4210U.h>
#include "config.h"

class UhfReader {
public:
  void begin(int uartNum, int rxPin, int txPin, unsigned long baud);
  bool applySettings(int scanTime, bool beepOn);

  // Scans once and, if a tag was found, writes its EPC as an uppercase
  // hex string into epcOut (at least MAX_EPC_HEX_LEN bytes) and its RSSI
  // into rssiOut. Returns false if no tag was found or the read failed.
  bool scanForTag(char* epcOut, size_t epcOutLen, int& rssiOut);

private:
  J4210U* _uhf = nullptr;
};

extern UhfReader reader;
