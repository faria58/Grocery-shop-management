// config.h
// -----------------------------------------------------------------------
// Tunable constants. Nothing secret lives here (no network credentials
// in this project), so this file is committed as-is - just edit it
// directly, no config.h.example/gitignore dance needed.
// -----------------------------------------------------------------------
#pragma once

#define UHF_READER_BAUD 57600
#define SERIAL_LOG_BAUD 115200

// Preferences (NVS flash) namespace used to persist stock levels.
#define PREFS_NAMESPACE "grocery"

// UHF reader settings, passed to J4210U::SetSettings().
#define UHF_SCAN_TIME 300
#define UHF_BEEP_ON 1

// Debounce delay for button reads, milliseconds.
#define BUTTON_DEBOUNCE_MS 30

// How long a button must be held before it counts as a "long hold"
// (restock / cancel) instead of a short press (add to cart / finalize).
#define HOLD_THRESHOLD_MS 900

// How many units a single RESTOCK scan adds to an item's stock.
#define RESTOCK_QUANTITY 10

// Feedback pulse patterns on CONTROL_GPIO.
#define SUCCESS_PULSE_MS 400
#define ERROR_PULSE_MS 120
#define ERROR_PULSE_COUNT 3
#define CANCEL_PULSE_MS 250
#define CANCEL_PULSE_COUNT 2

// Currency: prices are stored as integer minor units (e.g. cents/paisa)
// to avoid floating point rounding in totals. This symbol is just for
// printing receipts - change it to match your currency.
#define CURRENCY_SYMBOL "$"
// Set to 100 for currencies with 2 decimal places (most), or 1 for a
// currency with no minor unit.
#define CURRENCY_MINOR_UNITS 100

// Max simultaneous distinct items in one cart before FINALIZE/CANCEL is
// required to clear it.
#define MAX_CART_LINES 32

// Max EPC hex-string length this build supports.
#define MAX_EPC_HEX_LEN 64

// Hold both buttons at boot for this long to wipe all saved stock
// levels back to their compiled-in starting values (factory reset).
// Set to 0 to disable.
#define FACTORY_RESET_HOLD_MS 3000
