#include <IRremote.hpp>
#include <LiquidCrystal_I2C.h>

#define IR_REMOTE_PIN 7
#define RED_LED_PIN 12
#define YELLOW_LED_PIN 11
#define GREEN_LED_PIN 10
#define CLEAR_PIN 13
#define BUTTON_PIN_1 69
#define BUTTON_PIN_2 70
#define BUTTON_PIN_3 71
#define LED_ARRAY_SIZE 3

LiquidCrystal_I2C lcd(0x27,16,2);
int LEDsArray[LED_ARRAY_SIZE] = {RED_LED_PIN, YELLOW_LED_PIN, GREEN_LED_PIN};
int LEDStatesArray[LED_ARRAY_SIZE] = {LOW, LOW, LOW};

void initLEDModes() {
  for(int i = 0; i < LED_ARRAY_SIZE; i++) {
    pinMode(LEDsArray[i], OUTPUT);
  }
}

void turnOffAllLEDs() {
  for(int i = 0; i < LED_ARRAY_SIZE; i++) {
    LEDStatesArray[i] = LOW;
    digitalWrite(LEDsArray[i], LEDStatesArray[i]);
  }
}

void toggleLEDFromIndex(int index) {
  if(index > LED_ARRAY_SIZE) {
    return;
  }
  LEDStatesArray[index] = !LEDStatesArray[index];
  digitalWrite(LEDsArray[index], LEDStatesArray[index]);
}

void setup() {
  Serial.begin(115200);
  IrReceiver.begin(IR_REMOTE_PIN, ENABLE_LED_FEEDBACK);
  lcd.begin();
  lcd.backlight();
  initLEDModes();
}

void loop() {
  if(IrReceiver.decode()) {
    int command = IrReceiver.decodedIRData.command;

    if(command == CLEAR_PIN) {
      turnOffAllLEDs();
    } else if(command == BUTTON_PIN_1) {
      toggleLEDFromIndex(0);
    } else if(command == BUTTON_PIN_2) {
      toggleLEDFromIndex(1);
    } else if(command == BUTTON_PIN_3) {
      toggleLEDFromIndex(2);
    } else {
      Serial.println("no LED for this buttonnx");
    }
    IrReceiver.resume();
  }
}

// --------------------------------------------------------------------------------------------------------
// MY VERSION - WITHOUT STATES ANND TOGGLING FROM INDEX

// LiquidCrystal_I2C lcd(0x27,16,2);
// int LEDsArray[LED_ARRAY_SIZE] = {RED_LED_PIN, YELLOW_LED_PIN, GREEN_LED_PIN};

// void turnOffAllLEDs() {
//   for(int i = 0; i < LED_ARRAY_SIZE; i++) {
//     digitalWrite(LEDsArray[i], LOW);
//   }
// }

// void setup() {
//   Serial.begin(115200);
//   IrReceiver.begin(IR_REMOTE_PIN, ENABLE_LED_FEEDBACK);

//   pinMode(RED_LED_PIN, OUTPUT);
//   pinMode(GREEN_LED_PIN, OUTPUT);
//   pinMode(YELLOW_LED_PIN, OUTPUT);
// }

// void loop() {
//   if(IrReceiver.decode()) {
//     int command = IrReceiver.decodedIRData.command;

//     if(command == CLEAR_PIN) {
//       turnOffAllLEDs();
//     } else if(command == BUTTON_PIN_1) {
//       turnOffAllLEDs();
//       digitalWrite(RED_LED_PIN, HIGH);
//     } else if(command == BUTTON_PIN_2) {
//       turnOffAllLEDs();
//       digitalWrite(YELLOW_LED_PIN, HIGH);
//     } else if(command == BUTTON_PIN_3) {
//       turnOffAllLEDs();
//       digitalWrite(GREEN_LED_PIN, HIGH);
//     } else {
//       Serial.println("no LED for this buttonnnn");
//     }
//     IrReceiver.resume();
//   }
// }
