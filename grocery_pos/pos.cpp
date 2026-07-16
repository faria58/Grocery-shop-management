#include "pos.h"
#include "items.h"
#include "storage.h"
#include "rfid.h"
#include "feedback.h"
#include "cart.h"
#include "config.h"

static bool scanForItem(Item** outItem) {
  char epc[MAX_EPC_HEX_LEN];
  int rssi = 0;

  if (!reader.scanForTag(epc, sizeof(epc), rssi)) {
    // scanForTag() already logged the specific reason.
    feedback.error();
    return false;
  }

  Item* item = findItemByEPC(epc);
  if (item == nullptr) {
    Serial.println("REJECTED: tag not in the product catalog.");
    feedback.error();
    return false;
  }

  *outItem = item;
  return true;
}

void handleAddToCart() {
  Serial.println("\n===== ADD TO CART - scan an item =====");

  Item* item;
  if (!scanForItem(&item)) return;

  if (item->stock <= 0) {
    Serial.print("REJECTED: ");
    Serial.print(item->name);
    Serial.println(" is out of stock.");
    feedback.error();
    return;
  }

  int idx = itemIndex(item);
  if (!cart.addOne(idx)) {
    Serial.println("REJECTED: cart is full - finalize or cancel the current sale first.");
    feedback.error();
    return;
  }

  item->stock--;
  storage.saveStock(idx, *item);

  char totalStr[16];
  formatPrice(cart.totalCents(), totalStr, sizeof(totalStr));

  Serial.print("Added: ");
  Serial.print(item->name);
  Serial.print("  (");
  Serial.print(item->stock);
  Serial.println(" left in stock)");
  Serial.print("Cart total: ");
  Serial.println(totalStr);

  feedback.success();
}

void handleRestock() {
  Serial.println("\n===== RESTOCK MODE - scan an item =====");

  Item* item;
  if (!scanForItem(&item)) return;

  int idx = itemIndex(item);
  item->stock += RESTOCK_QUANTITY;
  storage.saveStock(idx, *item);

  Serial.print("Restocked ");
  Serial.print(item->name);
  Serial.print(" +");
  Serial.print(RESTOCK_QUANTITY);
  Serial.print(" -> now ");
  Serial.print(item->stock);
  Serial.println(" in stock.");

  feedback.success();
}

void handleFinalize() {
  if (cart.isEmpty()) {
    Serial.println("\nREJECTED: cart is empty - nothing to finalize.");
    feedback.error();
    return;
  }

  Serial.println("\n===== SALE FINALIZED =====");
  cart.printReceipt();
  cart.clear();
  feedback.success();
}

void handleCancel() {
  if (cart.isEmpty()) {
    Serial.println("\nNothing to cancel - cart is already empty.");
    feedback.error();
    return;
  }

  Serial.println("\n===== SALE CANCELLED - restoring stock =====");
  for (const CartLine& line : cart.lines()) {
    Item& it = items[line.itemIdx];
    it.stock += line.quantity;
    storage.saveStock(line.itemIdx, it);
    Serial.print("Restored ");
    Serial.print(line.quantity);
    Serial.print("x ");
    Serial.print(it.name);
    Serial.print(" -> now ");
    Serial.print(it.stock);
    Serial.println(" in stock.");
  }
  cart.clear();
  feedback.cancel();
}
