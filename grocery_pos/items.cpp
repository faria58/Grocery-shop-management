#include "items.h"
#include "config.h"
#include <Arduino.h>
#include <string.h>
#include <stdio.h>

// Example catalog - replace EPCs with your own tagged items. Starting
// stock counts here are only used the FIRST time the device boots (or
// after a factory reset); after that, actual stock is loaded from flash.
//
// IMPORTANT: saved stock is keyed by each item's position in this array
// (see storage.h), so always APPEND new items at the end - inserting in
// the middle shifts every later item's saved stock count.
// Prices are in integer minor units - with the default
// CURRENCY_MINOR_UNITS=100, that's cents, so 450 = $4.50.
Item items[] = {
  { "E2801190200051187E26CB52", "Rice 5kg",         450, 20 },
  { "E200206490090073172062B8", "Cooking Oil 1L",   180, 30 },
  { "E20A0017610C00961010B43A", "Sugar 1kg",         90, 40 },
  { "E200001948170047067013D3", "Milk Powder 400g", 320, 15 },
};

const int numItems = sizeof(items) / sizeof(items[0]);

int itemIndex(const Item* item) {
  return (int)(item - items);
}

Item* findItemByEPC(const char* scannedEPC) {
  for (int i = 0; i < numItems; i++) {
    if (strcasecmp(scannedEPC, items[i].epc) == 0) {
      return &items[i];
    }
  }
  return nullptr;
}

void formatPrice(long priceCents, char* out, size_t outLen) {
  long whole = priceCents / CURRENCY_MINOR_UNITS;
  long frac = priceCents % CURRENCY_MINOR_UNITS;
  if (frac < 0) frac = -frac;
  if (CURRENCY_MINOR_UNITS == 1) {
    snprintf(out, outLen, "%s%ld", CURRENCY_SYMBOL, whole);
  } else {
    snprintf(out, outLen, "%s%ld.%02ld", CURRENCY_SYMBOL, whole, frac);
  }
}

void printCatalog() {
  char priceStr[16];
  Serial.println("PRODUCT CATALOG:\n");
  for (int i = 0; i < numItems; i++) {
    formatPrice(items[i].priceCents, priceStr, sizeof(priceStr));
    Serial.print(i + 1);
    Serial.print(". ");
    Serial.print(items[i].name);
    Serial.print("  ");
    Serial.print(priceStr);
    Serial.print("  (stock: ");
    Serial.print(items[i].stock);
    Serial.println(")");
  }
}

int validateNoDuplicateEPCs() {
  int duplicates = 0;
  for (int i = 0; i < numItems; i++) {
    for (int j = i + 1; j < numItems; j++) {
      if (strcasecmp(items[i].epc, items[j].epc) == 0) {
        Serial.print("WARNING: duplicate EPC between \"");
        Serial.print(items[i].name);
        Serial.print("\" and \"");
        Serial.print(items[j].name);
        Serial.println("\" - fix items.cpp before relying on this catalog.");
        duplicates++;
      }
    }
  }
  return duplicates;
}
