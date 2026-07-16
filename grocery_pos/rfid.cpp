#include "rfid.h"

UhfReader reader;

void UhfReader::begin(int uartNum, int rxPin, int txPin, unsigned long baud) {
  static HardwareSerial uhfSerial(uartNum);
  uhfSerial.begin(baud, SERIAL_8N1, rxPin, txPin);

  static J4210U uhfInstance(&uhfSerial, baud);
  _uhf = &uhfInstance;
}

bool UhfReader::applySettings(int scanTime, bool beepOn) {
  if (!_uhf) return false;

  ReaderInfo ri;
  ri.ScanTime = scanTime;
  ri.BeepOn = beepOn ? 1 : 0;

  if (!_uhf->SetSettings(&ri)) {
    Serial.println("FAILED TO SET READER SETTINGS");
    return false;
  }
  Serial.println("READER SETTINGS UPDATED");
  return true;
}

bool UhfReader::scanForTag(char* epcOut, size_t epcOutLen, int& rssiOut) {
  if (!_uhf) return false;

  int n = _uhf->Inventory(false);
  if (n <= 0) {
    Serial.println("NO TAG FOUND");
    return false;
  }

  ScanData* sd = _uhf->GetResult(0); // first detected tag only
  if (sd == nullptr) {
    Serial.println("FAILED TO READ TAG");
    return false;
  }

  if (sd->epclen <= 0 || sd->epclen > 32) {
    Serial.println("INVALID EPC LENGTH");
    return false;
  }

  size_t neededLen = (size_t)sd->epclen * 2 + 1;
  if (neededLen > epcOutLen) {
    Serial.println("EPC BUFFER TOO SMALL - increase MAX_EPC_HEX_LEN in config.h");
    return false;
  }

  bytes2hex(sd->EPCNUM, sd->epclen, epcOut);
  rssiOut = sd->RSSI;

  Serial.print("EPC  : ");
  Serial.println(epcOut);

  return true;
}
