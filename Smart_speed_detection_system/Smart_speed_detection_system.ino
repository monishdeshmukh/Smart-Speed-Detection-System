#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD address (commonly 0x27 or 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin definitions
const int IR1 = 2;
const int IR2 = 3;

const int GREEN_LED = 8;
const int RED_LED = 9;
const int BUZZER = 10;

// PROJECT SETTINGS
float distance = 0.26;     // Distance between sensors in metres
float speedLimit =3.0 ;   // Speed limit in km/h

// Buzzer PWM drive levels (0-128)
int lowVolume = 30;
int mediumVolume = 70;
int highVolume = 128;

// Timer variables
unsigned long startTime = 0;
unsigned long endTime = 0;

bool vehicleDetected = false;

int previousIR1 = HIGH;
int previousIR2 = HIGH;

void setup() {

  pinMode(IR1, INPUT);
  pinMode(IR2, INPUT);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  lcd.init();
  lcd.backlight();

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  analogWrite(BUZZER, 0);

  lcd.setCursor(0, 0);
  lcd.print("SMART SPEED");
  lcd.setCursor(0, 1);
  lcd.print("DETECTION SYSTEM");

  delay(2000);
  lcd.clear();

  lcd.print("System Ready");
  delay(1000);
  lcd.clear();

  Serial.begin(9600);
}

void loop() {

  int sensor1 = digitalRead(IR1);
  int sensor2 = digitalRead(IR2);

  // SENSOR 1: START TIMER
  if (sensor1 == LOW && previousIR1 == HIGH
      && !vehicleDetected) {

    startTime = millis();
    vehicleDetected = true;

    lcd.clear();
    lcd.print("Vehicle Detected");
    lcd.setCursor(0, 1);
    lcd.print("Timer Started");

    Serial.println("Timer Started");
  }

  // SENSOR 2: STOP TIMER
  if (sensor2 == LOW && previousIR2 == HIGH
      && vehicleDetected) {

    endTime = millis();

    unsigned long elapsedTime = endTime - startTime;

    if (elapsedTime > 0) {

      float timeSeconds = elapsedTime / 1000.0;

      // Speed = Distance / Time
      float speed = (distance / timeSeconds) * 3.6;

      Serial.print("Speed: ");
      Serial.print(speed);
      Serial.println(" km/h");

      displaySpeed(speed);
    }

    vehicleDetected = false;
  }

  previousIR1 = sensor1;
  previousIR2 = sensor2;

  delay(5);
}

// DISPLAY AND ALERT FUNCTION
void displaySpeed(float speed) {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Speed: ");
  lcd.print(speed, 1);
  lcd.print(" km/h");

  if (speed <= speedLimit) {

    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);

    analogWrite(BUZZER, 0);

    lcd.setCursor(0, 1);
    lcd.print("SAFE SPEED");

  }
  else {

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);

    lcd.setCursor(0, 1);
    lcd.print("OVERSPEED ALERT");

    // Adjustable buzzer PWM drive
    if (speed > speedLimit + 40) {
      analogWrite(BUZZER, highVolume);
    }
    else if (speed > speedLimit + 20) {
      analogWrite(BUZZER, mediumVolume);
    }
    else {
      analogWrite(BUZZER, lowVolume);
    }
  }

  delay(3000);

  analogWrite(BUZZER, 0);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  lcd.clear();
  lcd.print("System Ready");
}