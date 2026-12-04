#pragma once 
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



void setupUART();

void setupI2C();

void setupBME();

void setupLox();

void ledTest();



