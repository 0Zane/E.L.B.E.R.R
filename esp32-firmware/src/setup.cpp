//Include system libraries
#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
//Include custom header files
#include "pins.h"
#include "body.h"
#include "temperature.h"
#include "nrf24.h"
#include "wififeatures.h"
#include "led.h"
#include "uart.h"
#include "config.h"
#include "setup.h"

static bool temperatureReady = false;
static bool skullReady = false;

void setupUART(){
    Serial.begin(UART_BAUDRATE);
    uartBegin();
    }

void setupI2C(){
  Wire.begin(I2C_SDA, I2C_SCL);
  Wire.setClock(I2C_CLOCK_RATE);
}

void setupBME(){
  temperatureReady = initBME280();
  if (!temperatureReady) {
    Serial.println("BME280 did not start.");
  }
}

void setupLox(){
  Serial.println("Starting VL53L0X...");
  skullReady = lox.begin();
  if (!skullReady) {
    Serial.println("VL53L0X did not respond.");
  } else {
    lox.startRangeContinuous();
    delay(100);
    Serial.println("VL53L0X started.");
  }
}

  

void ledTest(){
  ledOn(NRFLED);
  ledOn(OSKULLLED);
  ledOn(CSKULLLED);
  ledOn(NFSKULLLED);
  ledOn(TEMPLED);
}



