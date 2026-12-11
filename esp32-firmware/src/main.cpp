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


void setup() {
  initPins();
  setupUART();
  //setupI2C();
  //setupBME();
  //setupLox();
  //ledTest(); 
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  sendInit();
  //ledOn(CSKULLLED);
  //Serial.println("Hello");

}

void loop() {
  delay(1000);
  handleCommands();
  sendInit();
  
  

}
