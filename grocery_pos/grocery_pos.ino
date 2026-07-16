// Grocery Shop RFID Point of Sale
// =======================================================================
// ESP32 + J4210U UHF RFID reader. Two buttons drive four actions:
//
//   CART button   short press -> scan item, add to cart, deduct stock
//   CART button   long hold   -> RESTOCK mode: scan item, add stock
//   CHECKOUT btn  short press -> finalize sale: print receipt, clear cart
//   CHECKOUT btn  long hold   -> cancel sale: restore stock, clear cart
//
// Hardware & wiring: see README.md
// Adding/re-pricing products: edit items.cpp
// =======================================================================
#include <Arduino.h>
#include "config.h"
#include "pins.h"
#include "items.h"
#include "storage.h"
#include "rfid.h"
#include "feedback.h"
#include "button.h"
#include "cart.h"
#include "pos.h"

static HoldButton cartButton;
static HoldButton checkoutButton;

static void runFactoryResetIfHeld() {
  if (!checkFactoryResetCombo(CART_BUTTON_GPIO, CHECKOUT_BUTTON_GPIO, FACTORY_RESET_HOLD_MS)) {
    return;
  }

  Serial.println("\n*** FACTORY RESET TRIGGERED ***");
  storage.clearAll();
  // items[] already holds the compiled-in starting stock at this point
  // (storage.loadAll() hasn't run yet), so nothing else to reset here.
  feedback.success();
  Serial.println("Stock levels reset to compiled-in defaults.\n");
}

void setup() {
  Serial.begin(SERIAL_LOG_BAUD);
  delay(1000);

  Serial.println("\n=================================");
  Serial.println("GROCERY SHOP RFID POINT OF SALE");
  Serial.println("=================================");

  feedback.begin(CONTROL_GPIO);
  cartButton.begin(CART_BUTTON_GPIO);
  checkoutButton.begin(CHECKOUT_BUTTON_GPIO);

  // Check the factory-reset combo before doing anything else with the
  // button pins, so holding both at power-on is reliably caught.
  runFactoryResetIfHeld();

  storage.begin(PREFS_NAMESPACE);
  storage.loadAll(items, numItems);

  int duplicates = validateNoDuplicateEPCs();
  if (duplicates > 0) {
    Serial.print(duplicates);
    Serial.println(" duplicate EPC(s) found in items.cpp - fix before relying on this catalog.");
  }

  printCatalog();

  Serial.println("\nINITIALIZING UHF READER...");
  reader.begin(UHF_UART_NUM, UHF_RX_PIN, UHF_TX_PIN, UHF_READER_BAUD);
  if (reader.applySettings(UHF_SCAN_TIME, UHF_BEEP_ON)) {
    Serial.println("UHF READER READY");
  } else {
    Serial.println("UHF READER FAILED - check wiring/baud rate. Continuing anyway; scans will just keep failing until it's fixed.");
  }

  Serial.println("\nBUTTON CONTROL");
  Serial.print("CART button     -> GPIO "); Serial.println(CART_BUTTON_GPIO);
  Serial.print("  short press: add scanned item to cart");
  Serial.println();
  Serial.print("  long hold:   restock a scanned item (+");
  Serial.print(RESTOCK_QUANTITY);
  Serial.println(")");
  Serial.print("CHECKOUT button  -> GPIO "); Serial.println(CHECKOUT_BUTTON_GPIO);
  Serial.println("  short press: finalize sale (print receipt)");
  Serial.println("  long hold:   cancel sale (restore stock)");
  if (FACTORY_RESET_HOLD_MS > 0) {
    Serial.println("(hold both buttons at boot to factory reset stock levels)");
  }

  Serial.println("\nSYSTEM READY");
}

void loop() {
  switch (cartButton.update()) {
    case PressAction::Short: handleAddToCart(); break;
    case PressAction::Long:  handleRestock();    break;
    case PressAction::None:  break;
  }

  switch (checkoutButton.update()) {
    case PressAction::Short: handleFinalize(); break;
    case PressAction::Long:  handleCancel();   break;
    case PressAction::None:  break;
  }
}
