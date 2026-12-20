# 02 — LCD 16×2

## What it does
Prints a two-line greeting on a standard 16×2 HD44780-compatible character LCD.

## Components
See [components.md](./components.md).

## Wiring
Use the wiring table below and [the connection diagram](./wiring.svg). The potentiometer adjusts display contrast; turn it slowly after powering the circuit.

| LCD pin | Connect to |
|---|---|
| VSS (1) | GND |
| VDD (2) | 5V |
| VO (3) | Potentiometer center pin (wiper) |
| RS (4) | Arduino D12 |
| RW (5) | GND |
| E (6) | Arduino D11 |
| D4 (11) | Arduino D5 |
| D5 (12) | Arduino D4 |
| D6 (13) | Arduino D3 |
| D7 (14) | Arduino D2 |
| LED+ / A (15) | 5V through a suitable current-limiting resistor, unless the LCD module includes one |
| LED− / K (16) | GND |
| Potentiometer outer pins | 5V and GND |

## How it works
The built-in `LiquidCrystal` library is configured with the LCD's RS, enable, and four data pins. `lcd.begin(16, 2)` sets the display size. The sketch writes one message, moves the cursor to the second row, and writes another.

## What I learned / What went wrong
- The potentiometer's center pin controls contrast; a blank-looking display can simply need contrast adjustment.
- The sketch and wiring must use the same pin mapping.
- `LiquidCrystal` is included with the Arduino IDE, so no additional library installation is normally needed.
