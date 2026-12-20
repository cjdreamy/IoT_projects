# 01 — LED Blinker

## What it does
Turns the Arduino Uno's built-in LED on and off once per second.

## Components
See [components.md](./components.md).

## Wiring
No breadboard wiring is needed: the Uno's built-in LED is connected to `LED_BUILTIN` (pin 13 on an Uno). [Wiring reference](./wiring.svg).

## How it works
`setup()` configures the built-in LED pin as an output. In `loop()`, the sketch sets it HIGH, waits one second, sets it LOW, and waits another second. Since `loop()` repeats, the pattern continues.

## What I learned / What went wrong
- `setup()` runs once; `loop()` repeats continuously.
- `delay()` pauses the sketch for the specified number of milliseconds.
- This first test needs no external LED or resistor because it uses the board's built-in LED.
