# 03 — Ultrasonic HC-SR04

## What it does
Measures the distance to a nearby object and prints the result in centimeters to the Serial Monitor.

## Components
See [components.md](./components.md).

## Wiring
Use the connection table and [the wiring diagram](./wiring.svg). This example is for a 5 V Arduino Uno and a standard HC-SR04 module.

| HC-SR04 pin | Connect to |
|---|---|
| VCC | Arduino 5V |
| GND | Arduino GND |
| TRIG | Arduino D9 |
| ECHO | Arduino D10 |

After uploading, open the Serial Monitor and set it to **9600 baud**. Keep the sensor's transducers clear and point them toward a reasonably flat target.

## How it works
The sketch sends a 10-microsecond pulse on TRIG. The sensor returns an ECHO pulse whose duration represents the sound's round trip. The sketch converts that time to distance using approximately 0.0343 cm per microsecond and divides by two. A timeout reports when no echo arrives.

## What I learned / What went wrong
- The Serial Monitor baud rate must match `Serial.begin(9600)`.
- The distance is based on the sound's round trip, so the calculation divides by two.
- No echo can mean the target is out of range, angled, soft, or the sensor wiring is incorrect.
- This wiring assumes a 5 V-compatible Echo input; check voltage compatibility before connecting the module to a 3.3 V board.
