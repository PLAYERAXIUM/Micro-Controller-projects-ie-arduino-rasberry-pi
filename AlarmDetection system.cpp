#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Pins
const int led = 9;
const int buzzer = 10;
const int trigPin = 7;
const int echoPin = 6;
// Timing
const int ledDelayTime = 105;
const int ledRepeat = 30;
const int buzzerDelayTime = 300;
const int loopDelay = 200;        // ms between readings
const int distanceThreshold = 10; // cm change to trigger alarm
const unsigned long cooldownTime = 3000; // ms to ignore new triggers

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Variables
long baselineDistance = 0;
bool baselineSet = false;
unsigned long lastTriggerTime = 0;

void setup() {
  pinMode(led, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  lcd.init();
  lcd.backlight();
  Serial.begin(9600);
}

void loop() {
  long distance = getDistanceCM();

  if (!baselineSet) {
    baselineDistance = distance;
    baselineSet = true;
    Serial.print("Baseline distance set: ");
    Serial.println(baselineDistance);
  }

  Serial.print("Distance: ");
  Serial.println(distance);

  unsigned long currentTime = millis();

  // Only trigger if distance change exceeds threshold AND cooldown has passed
  if (abs(distance - baselineDistance) > distanceThreshold && 
      currentTime - lastTriggerTime > cooldownTime) {
    motionDetected();
    lastTriggerTime = currentTime; // start cooldown
    // baselineDistance = distance; // optional: keep baseline fixed
  }

  delay(loopDelay);
}

// Measure distance
long getDistanceCM() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  long distance = duration * 0.034 / 2;
  return distance;
}

// Alarm functions
void motionDetected() {
  lcdToggle();
  ledToggle();
   delay(600);
   Serial.println("Motion detected!");
  lcd.clear();
}

void ledToggle() {
  for (int i = 0; i < ledRepeat; i++) {
    digitalWrite(led, HIGH);
    delay(ledDelayTime);
    digitalWrite(led, LOW);
    delay(ledDelayTime);
  }
}

void buzzerToggle() {
  for (int j = 0; j < ledRepeat; j++) {
    tone(buzzer, 1000);
    delay(buzzerDelayTime);
    noTone(buzzer);
    delay(100);
  }
}

void lcdToggle() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Warning INTRUDER!");
}
