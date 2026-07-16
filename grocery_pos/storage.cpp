#include "storage.h"
#include <Preferences.h>

static Preferences prefs;
Storage storage;

static void buildKey(int index, char* out, size_t outLen) {
  snprintf(out, outLen, "i%d", index);
}

bool Storage::begin(const char* namespaceName) {
  _ready = prefs.begin(namespaceName, false);
  if (!_ready) {
    Serial.println("ERROR: failed to open flash storage - stock levels will not persist across reboots.");
  }
  return _ready;
}

void Storage::loadAll(Item* itemList, int count) {
  Serial.println("\nLoading saved stock levels...\n");

  char key[8];
  for (int i = 0; i < count; i++) {
    buildKey(i, key, sizeof(key));
    // Default to the compiled-in starting stock if nothing's saved yet.
    int savedStock = _ready ? prefs.getInt(key, itemList[i].stock) : itemList[i].stock;
    itemList[i].stock = savedStock;

    Serial.print(itemList[i].name);
    Serial.print(" -> stock ");
    Serial.println(itemList[i].stock);
  }
  Serial.println();
}

bool Storage::saveStock(int index, const Item& item) {
  if (!_ready) {
    Serial.println("WARNING: flash storage unavailable - stock change will not survive a reboot.");
    return false;
  }
  char key[8];
  buildKey(index, key, sizeof(key));
  prefs.putInt(key, item.stock);
  return true;
}

bool Storage::clearAll() {
  if (!_ready) return false;
  bool ok = prefs.clear();
  Serial.println(ok ? "Flash storage cleared - stock levels reset to compiled-in defaults."
                     : "ERROR: failed to clear flash storage.");
  return ok;
}
