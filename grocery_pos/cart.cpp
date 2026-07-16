#include "cart.h"

Cart cart;

bool Cart::addOne(int itemIdx) {
  for (CartLine& line : _lines) {
    if (line.itemIdx == itemIdx) {
      line.quantity++;
      return true;
    }
  }
  if (isFull()) return false;
  _lines.push_back({itemIdx, 1});
  return true;
}

long Cart::totalCents() const {
  long total = 0;
  for (const CartLine& line : _lines) {
    total += items[line.itemIdx].priceCents * line.quantity;
  }
  return total;
}

void Cart::clear() {
  _lines.clear();
}

void Cart::printReceipt() const {
  char priceStr[16];
  char lineTotalStr[16];

  Serial.println("---------- RECEIPT ----------");
  for (const CartLine& line : _lines) {
    const Item& it = items[line.itemIdx];
    formatPrice(it.priceCents, priceStr, sizeof(priceStr));
    formatPrice(it.priceCents * line.quantity, lineTotalStr, sizeof(lineTotalStr));

    Serial.print(it.name);
    Serial.print("  x");
    Serial.print(line.quantity);
    Serial.print("  @");
    Serial.print(priceStr);
    Serial.print("  = ");
    Serial.println(lineTotalStr);
  }

  char totalStr[16];
  formatPrice(totalCents(), totalStr, sizeof(totalStr));
  Serial.println("------------------------------");
  Serial.print("TOTAL: ");
  Serial.println(totalStr);
  Serial.println("------------------------------");
}
