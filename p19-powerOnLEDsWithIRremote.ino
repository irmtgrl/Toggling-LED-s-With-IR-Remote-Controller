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

unsigned long lastTimeButtonWasPressed;
int buttonPressDelay = 100;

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

void setLCDMessage(int command) {
  lcd.clear();
  lcd.setCursor(0,0);
  switch (command) {
    case BUTTON_PIN_1: {
      lcd.print("Toggle LED nr1");
      break;
    } case BUTTON_PIN_2: {
      lcd.print("Toggle LED nr2");
      break;
    } case BUTTON_PIN_3: {
      lcd.print("Toggle LED nr3");
      break;
    } case CLEAR_PIN: {
      lcd.print("Turning off all!");
    } default: {
      lcd.print("No LED for BTN");
    }
  }
}

void setup() {
  Serial.begin(115200);
  IrReceiver.begin(IR_REMOTE_PIN, ENABLE_LED_FEEDBACK);
  lcd.init();
  lcd.backlight();
  initLEDModes();
}

void loop() {
  unsigned long timeNow = millis();
  if(timeNow - lastTimeButtonWasPressed > buttonPressDelay) {
    lastTimeButtonWasPressed = timeNow;
    if(IrReceiver.decode()) {
      int command = IrReceiver.decodedIRData.command;

      if(command == CLEAR_PIN) {
        turnOffAllLEDs();
        setLCDMessage(command);
      } else if(command == BUTTON_PIN_1) {
        toggleLEDFromIndex(0);
        setLCDMessage(command);
      } else if(command == BUTTON_PIN_2) {
        toggleLEDFromIndex(1);
        setLCDMessage(command);
      } else if(command == BUTTON_PIN_3) {
        toggleLEDFromIndex(2);
        setLCDMessage(command);
      } else {
        setLCDMessage(command);
      }
      IrReceiver.resume();
    }
  }
}
