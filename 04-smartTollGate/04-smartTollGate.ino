#include <Wire.h>

#include <LiquidCrystal_I2C.h>

#include <Servo.h>

 

// Initialize the 16x2 I2C LCD (Common addresses are 0x27 or 0x3F)

LiquidCrystal_I2C lcd(0x27, 16, 2);

 

// --- Pin Definitions (Change these to match your wiring) ---

const int trigPin = 9;

const int echoPin = 10;

const int servoPin = 6;

const int buzzerPin = 5;

 

const int redLed = 2;

const int yellowLed = 3;

const int greenLed = 4;

 

// --- Settings ---

const int detectionDistance = 20; // Distance in cm to trigger the gate

const int closedAngle = 0; // Servo angle when gate is down (STOP)

const int openAngle = 90; // Servo angle when gate is up (GO)

 

Servo barrierServo;

 

void setup() {

  Serial.begin(9600);

  

  // Initialize LCD

  lcd.init();

  lcd.backlight();

  

  pinMode(trigPin, OUTPUT);

  pinMode(echoPin, INPUT);

  pinMode(buzzerPin, OUTPUT);

  

  pinMode(redLed, OUTPUT);

  pinMode(yellowLed, OUTPUT);

  pinMode(greenLed, OUTPUT);

  

  barrierServo.attach(servoPin);

  

  // Start with the gate closed, Red LED on, and idle message

  barrierServo.write(closedAngle);

  setTrafficLight(HIGH, LOW, LOW);

  updateLCD("GATE CLOSED", "STOP - WAIT");

}

 

void loop() {

  long distance = getDistance();

  

  Serial.print("Distance: ");

  Serial.print(distance);

  Serial.println(" cm");

 

  if (distance > 0 && distance <= detectionDistance) {

    openGate();

    

    // Keep the gate open as long as the vehicle is still there

    while (getDistance() > 0 && getDistance() <= detectionDistance) {

      delay(200);

    }

    

    // Countdown before closing

    updateLCD("VEHICLE CLEARED", "CLOSING IN 2s...");

    delay(2000); 

    closeGate();

  }

  

  delay(100);

}

 

// --- Helper Functions ---

 

long getDistance() {

  digitalWrite(trigPin, LOW);

  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);

  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) return 999;

  return duration * 0.034 / 2;

}

 

void openGate() {

  setTrafficLight(LOW, HIGH, LOW);

  updateLCD("CAR DETECTED!", "OPENING GATE...");

  

  // Quick double-beep to signal gate is opening

  beep(1000, 100);

  delay(80);

  beep(1500, 100);

  delay(520); // Remaining wait time before raising arm

  

  barrierServo.write(openAngle);

  setTrafficLight(LOW, LOW, HIGH);

  updateLCD("GATE OPEN", "PROCEED ->");

}

 

void closeGate() {

  setTrafficLight(LOW, HIGH, LOW);

  updateLCD("CAUTION!", "CLOSING GATE...");

  

  // Single lower-pitched beep to warn gate is closing

  beep(600, 250);

  delay(550); // Remaining wait time before lowering arm

  

  barrierServo.write(closedAngle);

  setTrafficLight(HIGH, LOW, LOW);

  updateLCD("GATE CLOSED", "STOP - WAIT");

}

 

void beep(int frequency, int duration) {

  tone(buzzerPin, frequency, duration);

  delay(duration);

  noTone(buzzerPin); // Ensures the buzzer strictly turns off

}

 

void setTrafficLight(int redState, int yellowState, int greenState) {

  digitalWrite(redLed, redState);

  digitalWrite(yellowLed, yellowState);

  digitalWrite(greenLed, greenState);

}

 

void updateLCD(String line1, String line2) {

  lcd.clear();

  lcd.setCursor(0, 0);

  lcd.print(line1);

  lcd.setCursor(0, 1);

  lcd.print(line2);

}
