#include <Chrono.h>
#include <Streaming.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "HX711.h"
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

#define STEP_PIN_1 35
#define DIR_PIN_1 36
#define ENABLE_PIN_1 34
#define STEP_PIN_2 2
#define DIR_PIN_2 3
#define ENABLE_PIN_2 4
#define DT_PIN_1 6
#define SCK_PIN_1 7
#define START_PIN 8
#define RESET_PIN 9

#define BUZZER_PIN 40
#define LED_PIN 41

#define STEPPER_SPEED 50

LiquidCrystal_I2C lcd(0x27, 20, 4);
Adafruit_MPU6050 mpu;
Chrono myChrono;
HX711 scale1;

int testMode;
int mode;

int angleX;
float w;
void setup() {

  lcd.begin();
  lcd.backlight();
  lcd.setCursor(0, 0), lcd << F("====================");
  lcd.setCursor(0, 1), lcd << F("      AUTOMATED     ");
  lcd.setCursor(0, 2), lcd << F("     WHEELCHAIR     ");
  lcd.setCursor(0, 3), lcd << F("======MEXE-044======");


  Serial.begin(9600);
  Serial.setTimeout(100);

  Serial << "BEGIN!" << endl;

  scale1.begin(DT_PIN_1, SCK_PIN_1);
  scale1.set_scale(-18598);

  if (!mpu.begin()) {
    Serial << F("Failed to find MPU6050 chip") << endl;

    while (1) {
      delay(10);
    }
  }
  mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(STEP_PIN_1, OUTPUT);
  pinMode(DIR_PIN_1, OUTPUT);
  pinMode(ENABLE_PIN_1, OUTPUT);
  pinMode(STEP_PIN_2, OUTPUT);
  pinMode(DIR_PIN_2, OUTPUT);
  pinMode(ENABLE_PIN_2, OUTPUT);
  pinMode(START_PIN, INPUT_PULLUP);
  pinMode(RESET_PIN, INPUT_PULLUP);
  delay(2000);
}

void loop() {
  // Serial << "Final Weight :: " << getWeight() << endl;
  // testing();
  //  moveStepperForward();
  // testMPU();

  // Serial << "Start :: " << isStartPressed() << "\t\tReset :: " << isResetPressed() << endl;
  // Serial << isTitled() << endl;
  // isTitled();
  normalProcess();
}

bool isStartPressed() {
  return !digitalRead(START_PIN);
}

bool isResetPressed() {
  return !digitalRead(RESET_PIN);
}

void normalProcess() {

  switch (mode) {

    case -2:
      lcd.setCursor(0, 0), lcd << F("====================");
      lcd.setCursor(0, 1), lcd << F("      INVALID       ");
      lcd.setCursor(0, 2), lcd << F("       WEIGHT       ");
      lcd.setCursor(0, 3), lcd << F("====================");
      delay(5000);
      mode = 4;

      break;

    case -1:
      lcd.setCursor(0, 0), lcd << F("====================");
      lcd.setCursor(0, 1), lcd << F("      INVALID       ");
      lcd.setCursor(0, 2), lcd << F("       WEIGHT       ");
      lcd.setCursor(0, 3), lcd << F("====================");
      delay(5000);
      mode = 0;

      break;
    
    
    case 0:
      w = getWeight();
      lcd.setCursor(0, 0), lcd << F("       PRESS        ");
      lcd.setCursor(0, 1), lcd << F("    START BUTTON    ");
      lcd.setCursor(0, 2), lcd << F("====================");
      lcd.setCursor(0, 3), lcd << F("Weight: ") << w << F("KG      ");
      if (isStartPressed()) {
        if (w > 70) {
          mode = -1;
        } else {
          mode = 1;
        }
      }
      break;

    case 1:
      lcd.setCursor(0, 0), lcd << F("======BACKWARD======");
      lcd.setCursor(0, 1), lcd << F("Angle: ") << angleX << F("degrees    ");
      lcd.setCursor(0, 2), lcd << F("                    ");
      lcd.setCursor(0, 3), lcd << F("====================");
      continueBackward();
      if (isTitled()) {
        mode = 2;
      }
      break;

    case 2:
      lcd.setCursor(0, 0), lcd << F("======ASCENDING=====");
      lcd.setCursor(0, 1), lcd << F("Angle: ") << angleX << F("degrees    ");
      lcd.setCursor(0, 2), lcd << F("                    ");
      lcd.setCursor(0, 3), lcd << F("====================");
      continueBackward();
      if (!isTitled()) {
        mode = 3;
        myChrono.restart();
      }
      break;

    case 3:
      lcd.setCursor(0, 0), lcd << F("======BACKWARD======");
      lcd.setCursor(0, 1), lcd << F("Angle: ") << angleX << F("degrees    ");
      lcd.setCursor(0, 2), lcd << F("                    ");
      lcd.setCursor(0, 3), lcd << F("====================");
      continueBackward();
      if (myChrono.hasPassed(5000)) {
        mode = 4;
      }
      break;

    case 4:
      w = getWeight();
      lcd.setCursor(0, 0), lcd << F("       PRESS        ");
      lcd.setCursor(0, 1), lcd << F("    START BUTTON    ");
      lcd.setCursor(0, 2), lcd << F("====================");
      lcd.setCursor(0, 3), lcd << F("Weight: ") << w << F("KG      ");
      if (isStartPressed()) {
        if (w > 70) {
          mode = -2;
        } else {
          mode = 5;
        }
      }
      break;

    case 5:
      lcd.setCursor(0, 0), lcd << F("======FORWARD=======");
      lcd.setCursor(0, 1), lcd << F("Angle: ") << angleX << F("degrees    ");
      lcd.setCursor(0, 2), lcd << F("                    ");
      lcd.setCursor(0, 3), lcd << F("====================");
      continueForward();
      if (isTitled()) {
        mode = 6;
      }
      break;

    case 6:
      lcd.setCursor(0, 0), lcd << F("=====DESCENDING=====");
      lcd.setCursor(0, 1), lcd << F("Angle: ") << angleX << F("degrees    ");
      lcd.setCursor(0, 2), lcd << F("                    ");
      lcd.setCursor(0, 3), lcd << F("====================");
      continueForward();
      if (!isTitled()) {
        mode = 7;
        myChrono.restart();
      }
      break;

    case 7:
      lcd.setCursor(0, 0), lcd << F("======FORWARD=======");
      lcd.setCursor(0, 1), lcd << F("Angle: ") << angleX << F("degrees    ");
      lcd.setCursor(0, 2), lcd << F("                    ");
      lcd.setCursor(0, 3), lcd << F("====================");
      continueForward();
      if (myChrono.hasPassed(5000)) {
        mode = 0;
      }
      break;
  }
}


void continueForward() {
  for (int i = 0; i < 10000; i++) {
    moveStepperForward();
  }
}

void continueBackward() {
  for (int i = 0; i < 10000; i++) {
    moveStepperBackward();
  }
}
bool isTitled() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  angleX = constrain(map(a.acceleration.x, 0, 10, 90, 0), 0, 360);
  // Serial << "angleX :: " << angleX << endl;

  return a.acceleration.x > 7;
}


void testMPU() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  /* Print out the values */
  Serial.print("Acceleration X: ");
  Serial.print(a.acceleration.x);
  Serial.print(", Y: ");
  Serial.print(a.acceleration.y);
  Serial.print(", Z: ");
  Serial.print(a.acceleration.z);
  Serial.println(" m/s^2");
  //x 0, y 0, z 0
  //7

  // Serial.print("Rotation X: ");
  // Serial.print(g.gyro.x);
  // Serial.print(", Y: ");
  // Serial.print(g.gyro.y);
  // Serial.print(", Z: ");
  // Serial.print(g.gyro.z);
  // Serial.println(" rad/s");

  // Serial.print("Temperature: ");
  // Serial.print(temp.temperature);
  // Serial.println(" degC");

  Serial.println("");
  delay(2000);
}

void resetScale() {
  scale1.tare();
}

float getWeight() {
  return constrain(scale1.get_units(1), 0, 9999999999);
}

float mapFloat(float x, float in_min, float in_max, float out_min, float out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

void testing() {
  if (Serial.available()) {
    String reading = Serial.readString();
    Serial << reading << endl;
    reading.trim();
    if (reading == "0") {
      Serial << "STOP ALL" << endl;
      testMode = 0;
    } else if (reading == "w") {
      Serial << "STEPPER FORWARD" << endl;
      testMode = 1;
    } else if (reading == "s") {
      Serial << "STEPPER BACKWARD" << endl;
      testMode = 2;
    } else if (reading == "r") {
      Serial << "Reset Load Cell" << endl;
      resetScale();
    } else if (reading == 't') {
      Serial << "Buzzer On" << endl;
      buzzerOn();
    } else if (reading == 'y') {
      Serial << "Led On" << endl;
      ledOn();
    } else if (reading == "e") {
      Serial << "Continue Forward" << endl;
      continueForward();
    } else if (reading == "d") {
      Serial << "Continue Backward" << endl;
      continueBackward();
    }
  }
  switch (testMode) {
    case 0:
      allOff();
      break;

    case 1:
      moveStepperForward();
      break;

    case 2:
      moveStepperBackward();
      break;
  }
}


void allOff() {
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(STEP_PIN_1, LOW);
  digitalWrite(STEP_PIN_2, LOW);
}
void buzzerOn() {
  digitalWrite(BUZZER_PIN, HIGH);
}

void buzzerOff() {
  digitalWrite(BUZZER_PIN, LOW);
}

void ledOn() {
  digitalWrite(LED_PIN, HIGH);
}

void ledOff() {
  digitalWrite(LED_PIN, LOW);
}



void moveStepperForward() {
  wakeStepper();
  stepperCCW();
  digitalWrite(STEP_PIN_1, HIGH);
  digitalWrite(STEP_PIN_2, HIGH);
  delayMicroseconds(STEPPER_SPEED);
  digitalWrite(STEP_PIN_1, LOW);
  digitalWrite(STEP_PIN_2, LOW);

  delayMicroseconds(STEPPER_SPEED);
}

void moveStepperBackward() {
  wakeStepper();
  stepperCW();
  digitalWrite(STEP_PIN_1, HIGH);
  digitalWrite(STEP_PIN_2, HIGH);
  delayMicroseconds(STEPPER_SPEED);
  digitalWrite(STEP_PIN_1, LOW);
  digitalWrite(STEP_PIN_2, LOW);
  delayMicroseconds(STEPPER_SPEED);
}

void wakeStepper() {
  digitalWrite(ENABLE_PIN_1, LOW);
  digitalWrite(ENABLE_PIN_2, LOW);
}

void stepperCW() {
  digitalWrite(DIR_PIN_1, HIGH);
  digitalWrite(DIR_PIN_2, LOW);
}

void stepperCCW() {
  digitalWrite(DIR_PIN_1, LOW);
  digitalWrite(DIR_PIN_2, HIGH);
}
