// items.h
// -----------------------------------------------------------------------
// The product catalog. Edit items.cpp to add/remove/re-price items -
// nothing else in the project should need to change.
//
// `epc` must be the exact hex string the reader reports for that tag
// (see the "Finding a tag's EPC" section in README.md).
//
// `priceCents` is in integer minor currency units (e.g. cents), not a
// float, to avoid rounding errors creeping into totals over a day of
// sales. Divide by CURRENCY_MINOR_UNITS (config.h) when printing.
// -----------------------------------------------------------------------
#pragma once
#include <Arduino.h>

struct Item {
  const char* epc;
  const char* name;
  long priceCents;
  int stock; // runtime state, restored from flash at boot - don't hand-edit
};

// Declared `extern` and defined once in items.cpp - NOT `static` here,
// since a `static` array in a header gives every .cpp file that includes
// it its own separate copy, silently breaking any code that expects one
// shared item list.
extern Item items[];
extern const int numItems;

// Looks up an item by its scanned EPC (case-insensitive). Returns
// nullptr if the tag isn't in the catalog.
Item* findItemByEPC(const char* scannedEPC);

// Returns the index of `item` within items[] (used for storage keying
// and cart line references). `item` must be a pointer previously
// returned by findItemByEPC().
int itemIndex(const Item* item);

// Prints the whole catalog (name, price, current stock) to Serial.
void printCatalog();

// Checks for duplicate EPCs in the catalog (a common copy-paste mistake
// when adding items by hand) and logs a warning for each. Returns the
// number found.
int validateNoDuplicateEPCs();

// Formats priceCents as e.g. "$12.50" into `out` (must be at least 16
// bytes).
void formatPrice(long priceCents, char* out, size_t outLen);
