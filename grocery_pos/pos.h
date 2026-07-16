// pos.h
// -----------------------------------------------------------------------
// The point-of-sale workflow: the four actions the two buttons drive.
// Every other module here is a building block; this is where they meet.
//
// Stock is deducted (and persisted) the moment an item is scanned into
// the cart, not at finalize - that way a power loss mid-transaction
// still leaves accurate stock on the shelf side. CANCEL restores it.
// -----------------------------------------------------------------------
#pragma once

// Button A short press: scan one item, add it to the cart, deduct stock.
void handleAddToCart();

// Button A long hold: scan one item, add RESTOCK_QUANTITY to its stock.
void handleRestock();

// Button B short press: print the receipt, clear the cart. (Stock was
// already deducted+saved as items were scanned in.)
void handleFinalize();

// Button B long hold: restore stock for everything in the cart, clear it.
void handleCancel();
