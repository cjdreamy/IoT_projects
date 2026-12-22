# 04 — Smart Toll Gate

## What it does
Detects an approaching vehicle with an ultrasonic sensor, opens a servo-powered barrier, controls red/yellow/green LEDs, displays the gate status on an I2C LCD, and alerts with a piezo buzzer.

## Components
See [components.md](./components.md).

## Wiring
Use the connection table below and [the wiring diagram](./wiring.svg). This project uses a 5 V Arduino Uno, an I2C LCD, and an HC-SR04 ultrasonic sensor.

| Component pin | Connect to |
|---|---|
| HC-SR04 VCC | 5V |
| HC-SR04 GND | GND |
| HC-SR04 TRIG | Arduino D9 |
| HC-SR04 ECHO | Arduino D10 |
| LCD VCC | 5V |
| LCD GND | GND |
| LCD SDA | Arduino A4 |
| LCD SCL | Arduino A5 |
| Servo signal | Arduino D6 |
| Servo VCC | 5V supply |
| Servo GND | Arduino GND |
| Buzzer + | Arduino D5 |
| Buzzer − | GND |
| Red LED through 220 Ω resistor | Arduino D2 |
| Yellow LED through 220 Ω resistor | Arduino D3 |
| Green LED through 220 Ω resistor | Arduino D4 |

The sketch assumes the LCD I2C address is `0x27`. If the screen stays blank, try changing it to `0x3F`. A servo should use a separate suitable 5 V supply when it cannot reliably operate from the Uno's 5 V pin; connect grounds together.

## How it works
`setup()` initializes the LCD and pins, lowers the barrier, turns on the red LED, and shows the closed-gate status. `loop()` measures distance by sending a 10-microsecond ultrasonic pulse and timing the echo. When an object is detected within 20 cm, the yellow LED, buzzer, and LCD warn of an opening gate. The servo then raises the barrier and the green LED indicates that traffic may proceed. After the vehicle leaves, the system gives a closing warning, lowers the barrier, and restores the red LED.

## What I learned / What went wrong
- The `while` loop keeps the gate open until the vehicle leaves the 20 cm detection area.
- The I2C LCD address and pin assignment must match the actual module.
- Servo power needs may exceed the Arduino 5 V pin's safe capacity.
- Ultrasonic readings can be unstable if the object is angled, soft, or out of range.

## Project photos
- [Overall view](./img1.jpg)
- [Close-up view](./img2.jpg)
