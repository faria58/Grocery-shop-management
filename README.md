# Grocery Shop RFID Point of Sale

An ESP32 + UHF-RFID self-checkout station for a small grocery shop. Tag
each product, scan it into a cart, ring up the sale, and stock levels
update automatically - no barcode scanner or POS terminal software
required.

Sibling project to
[rfid-library-system](../rfid-library-system) - same reader hardware,
completely different application (inventory + sales instead of
issue/return).

## How it works

Two physical buttons, four actions - short press vs. long hold on each:

| Button | Short press | Long hold |
|---|---|---|
| **CART** | Scan an item, add it to the cart (deducts stock immediately) | **RESTOCK mode**: scan an item, add `RESTOCK_QUANTITY` units to its stock |
| **CHECKOUT** | **Finalize** the sale: print a receipt, clear the cart | **Cancel** the sale: restore stock for everything in the cart, clear it |

Stock is deducted (and saved to flash) the instant an item is scanned
into the cart - not held back until checkout. That way a power cut
mid-sale still leaves the shelf-side stock count accurate; cancelling a
sale explicitly puts it back.

Hold both buttons at power-on for `FACTORY_RESET_HOLD_MS` (default 3s)
to wipe saved stock and reset every item to its compiled-in starting
quantity.

### Example session (Serial Monitor output)

```
===== ADD TO CART - scan an item =====
EPC  : E2801190200051187E26CB52
Added: Rice 5kg  (19 left in stock)
Cart total: $4.50

===== ADD TO CART - scan an item =====
EPC  : E200206490090073172062B8
Added: Cooking Oil 1L  (29 left in stock)
Cart total: $6.30

===== SALE FINALIZED =====
---------- RECEIPT ----------
Rice 5kg  x1  @$4.50  = $4.50
Cooking Oil 1L  x1  @$1.80  = $1.80
------------------------------
TOTAL: $6.30
------------------------------
```

## Hardware

| Part | Notes |
|---|---|
| ESP32 dev board | |
| J4210U UHF RFID reader | UART interface |
| UHF RFID tags | One per product (or per product line, if you tag shelf labels rather than individual units) |
| 2x momentary button | CART / CHECKOUT, wired to GND |
| Relay / LED / buzzer on `CONTROL_GPIO` | Physical confirmation - success/error/cancel each get a distinct pulse pattern |

### Wiring

Edit [`pins.h`](grocery_pos/pins.h) to match your build.

| Signal | Default pin |
|---|---|
| Control output (feedback) | GPIO 5 |
| Cart button | GPIO 18 |
| Checkout button | GPIO 19 |
| UHF reader RX/TX | GPIO 16 / 17 (UART2) |

## Setting up your product catalog

Edit [`items.cpp`](grocery_pos/items.cpp):

```cpp
Item items[] = {
  { "E2801190200051187E26CB52", "Rice 5kg", 450, 20 },
  // EPC,                        name,       priceCents, startingStock
};
```

- **`priceCents`** is an integer in minor currency units (cents), not a
  float - `450` = $4.50 with the default `CURRENCY_MINOR_UNITS`. This
  avoids floating-point rounding drift across a day of totals. Change
  `CURRENCY_SYMBOL` / `CURRENCY_MINOR_UNITS` in `config.h` for your
  currency.
- **`startingStock`** only matters the first time the device boots (or
  right after a factory reset) - after that, real stock is loaded from
  flash.
- **Always append new products at the end of the array.** Saved stock is
  keyed by each item's position in the list - inserting one in the
  middle shifts every later item's saved stock count. See the note in
  `storage.h`.

### Finding a tag's EPC

Flash the sketch, open the Serial Monitor, press CART, and scan a blank
tag. You'll see `REJECTED: tag not in the product catalog` along with
the `EPC:` line above it - copy that hex string into `items.cpp`.

## Building

1. Open `grocery_pos/grocery_pos.ino` in the Arduino IDE (or as a
   PlatformIO project).
2. Install the `J4210U` library plus the ESP32 core (provides
   `Preferences`/`HardwareSerial` built in).
3. Adjust `pins.h` for your wiring and `config.h` for reader/timing/
   currency settings.
4. Add your products to `items.cpp`.
5. Build and flash.

No network credentials are needed anywhere in this project, so
`config.h` is committed as-is.

## Project structure

```
grocery_pos/
├── grocery_pos.ino          # setup()/loop() - ties everything together
├── config.h                 # tunable constants (timings, currency, reader settings)
├── pins.h                   # every hardware pin assignment
├── items.h / items.cpp      # the product catalog - edit this to add products
├── rfid.h / rfid.cpp        # J4210U reader wrapper
├── storage.h / storage.cpp  # flash (NVS) persistence for stock levels
├── feedback.h / feedback.cpp # CONTROL_GPIO success/error/cancel pulse patterns
├── button.h / button.cpp    # short-press vs. long-hold button logic
├── cart.h / cart.cpp        # in-memory cart + receipt printing
└── pos.h / pos.cpp          # the four button actions (add/restock/finalize/cancel)
```

## Design notes / lessons carried over from the library-system sibling

Building the [rfid-library-system](../rfid-library-system) project
first surfaced two bugs worth avoiding here from the start:

- **NVS key length.** ESP32 `Preferences` keys cap at 15 characters, but
  EPCs run 24+ hex characters. Using an EPC directly as a storage key
  silently fails on every save. This project keys stock by each item's
  array index (`"i0"`, `"i1"`, ...) instead - see `storage.h`.
- **Header array copies.** Declaring the product array `static` in a
  shared header would give every `.cpp` file that includes it its own
  private copy, so different modules could silently disagree about
  stock levels. `items[]` is `extern`-declared in `items.h` and defined
  once in `items.cpp`.

> Not yet verified against physical hardware - the reader/storage
> integration mirrors the proven approach from the library-system
> project, but the cart/checkout logic is new. Bench-test before
> deploying, especially the stock deduct-on-scan / restore-on-cancel
> flow.

## Ideas for extending this

- A small display (OLED/e-paper) showing the running cart total live,
  instead of only in the serial log
- Low-stock alerts (buzzer pattern when an item drops below a threshold)
- Daily sales totals persisted separately from stock counts
- Barcode fallback for untagged items via a cheap USB/serial scanner

## License

MIT - see [LICENSE](LICENSE).
