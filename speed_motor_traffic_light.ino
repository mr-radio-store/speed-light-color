/*
Detect RPM motor based on color light

Wire Connection
1. OLED Display (SSD1306 128x64 I2C)
OLED Pin	Connect to Arduino
VCC	5V
GND	GND
SCL	A5 (for UNO)
SDA	A4 (for UNO)
2. Battery (7.4V):
  + → VCC (L298N)
  - → GND (L298N) + GND (Arduino)
3. Motor Driver (L298N / H-Bridge-like circuit)
Assuming a single DC motor:
Motor Driver Pin	Connect to Arduino
IN1	Pin 8
IN2	Pin 9
ENA	Pin 10 (PWM)
GND	GND
VCC	5V (or external 9-12V)
Motor Output A/B	Connected to motor
⚠️ Note: Ensure motor driver has sufficient power. 
For large motors, use an external power supply and 
common ground between Arduino and driver.
4. Traffic Light LEDs
    Motor control: in1 = 8, in2 = 9, enA = 10
    Traffic light LEDs (outputs):
        Green LED: Pin 4
        Yellow LED: Pin 5
        Red LED: Pin 6
Make sure LEDs are connected through 220Ω resistors to limit current.
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Motor pins
const int in1 = 8;
const int in2 = 9;
const int enA = 10;

// Traffic light LEDs (output)
const int pinGreen = 4;
const int pinYellow = 5;
const int pinRed = 6;

int currentSpeed = 0;
int objectX = 0;
unsigned long lastChange = 0;
const unsigned long interval = 2000;  // 2 seconds

void setup() {
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(enA, OUTPUT);

  pinMode(pinGreen, OUTPUT);
  pinMode(pinYellow, OUTPUT);
  pinMode(pinRed, OUTPUT);

  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW); // Forward

  // OLED init
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true); // Freeze on OLED error
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Random Speed & Light");
  display.display();

  randomSeed(analogRead(A3)); // Random seed
  delay(1000);
}

void loop() {
  unsigned long now = millis();
  if (now - lastChange >= interval) {
    lastChange = now;

    // Random level: 0 = slow (green), 1 = medium (yellow), 2 = fast (red)
    int level = random(0, 3);

    // Set speed and LEDs
    switch (level) {
      case 0: // Slow
        currentSpeed = 77;
        digitalWrite(pinGreen, HIGH);
        digitalWrite(pinYellow, LOW);
        digitalWrite(pinRed, LOW);
        break;
      case 1: // Medium
        currentSpeed = 153;
        digitalWrite(pinGreen, LOW);
        digitalWrite(pinYellow, HIGH);
        digitalWrite(pinRed, LOW);
        break;
      case 2: // Fast
        currentSpeed = 255;
        digitalWrite(pinGreen, LOW);
        digitalWrite(pinYellow, LOW);
        digitalWrite(pinRed, HIGH);
        break;
    }

    analogWrite(enA, currentSpeed);
  }

  // Move object
  objectX += map(currentSpeed, 0, 255, 0, 4);
  if (objectX > 120) objectX = 0;

  // OLED Display
  display.clearDisplay();
  display.setCursor(0, 0);
  display.print("Speed: ");
  display.print(map(currentSpeed, 0, 255, 0, 100));
  display.println("%");

  display.drawRect(10, 12, 100, 10, SSD1306_WHITE);
  display.fillRect(10, 12, map(currentSpeed, 0, 255, 0, 100), 10, SSD1306_WHITE);

  display.fillRect(objectX, 40, 8, 8, SSD1306_WHITE);

  display.display();
  delay(100);
}
