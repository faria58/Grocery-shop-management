// storage.h
// -----------------------------------------------------------------------
// Wraps ESP32 Preferences (NVS flash) to persist stock counts.
//
// Keys are the item's array INDEX ("i0", "i1", ...), not its EPC - NVS
// keys are capped at 15 characters, and EPCs run 24+ hex characters, so
// keying on the EPC directly would silently fail on every save. This
// bit us in an earlier version of this codebase (the library-management
// sibling project); items.cpp/storage.cpp are written this way from the
// start here.
//
// Caveat: because the key is positional, inserting or removing an item
// from the MIDDLE of items[] in items.cpp shifts every later item's
// saved stock count. Append new items at the end.
// -----------------------------------------------------------------------
#pragma once
#include <Arduino.h>
#include "items.h"

class Storage {
public:
  bool begin(const char* namespaceName);
  bool isReady() const { return _ready; }

  // Loads saved stock into every entry of itemList (keyed by array
  // index). Items with no saved value keep their compiled-in starting
  // stock from items.cpp (first boot / after a factory reset).
  void loadAll(Item* itemList, int count);

  // Persists the current stock count for itemList[index].
  bool saveStock(int index, const Item& item);

  // Wipes every saved key in this namespace.
  bool clearAll();

private:
  bool _ready = false;
};

extern Storage storage;
