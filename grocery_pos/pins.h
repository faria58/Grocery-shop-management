// pins.h
// -----------------------------------------------------------------------
// Every hardware pin assignment in one place.
// -----------------------------------------------------------------------
#pragma once

// Drives whatever gives physical feedback (relay, LED, buzzer...).
// Idle = HIGH, active = LOW.
#define CONTROL_GPIO 5

// Button A: short press = add scanned item to cart, long hold = restock.
#define CART_BUTTON_GPIO 18
// Button B: short press = finalize sale, long hold = cancel sale.
#define CHECKOUT_BUTTON_GPIO 19

// UHF reader UART (J4210U), kept off UART0 so it doesn't collide with
// USB/Serial Monitor debug output.
#define UHF_UART_NUM 2
#define UHF_RX_PIN 16
#define UHF_TX_PIN 17
