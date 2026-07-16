// cart.h
// -----------------------------------------------------------------------
// The current transaction's cart: a running list of (item, quantity)
// lines and a total. Pure data + presentation - it doesn't touch stock
// or flash storage itself; pos.cpp decides when to deduct/restore stock
// and calls into this just to track what's been scanned and print the
// receipt.
// -----------------------------------------------------------------------
#pragma once
#include <Arduino.h>
#include <vector>
#include "items.h"
#include "config.h"

struct CartLine {
  int itemIdx;
  int quantity;
};

class Cart {
public:
  bool isEmpty() const { return _lines.empty(); }
  bool isFull() const { return (int)_lines.size() >= MAX_CART_LINES; }

  // Adds one unit of the item at itemIdx, merging into an existing line
  // if that item's already in the cart. Returns false if the cart is
  // full of distinct items and this would need a new line.
  bool addOne(int itemIdx);

  long totalCents() const;
  const std::vector<CartLine>& lines() const { return _lines; }

  void clear();
  void printReceipt() const;

private:
  std::vector<CartLine> _lines;
};

extern Cart cart;
