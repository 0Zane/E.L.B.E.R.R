#include "led.h"
#include "pins.h"
#include "Arduino.h"

void initPins(){
    pinMode(OSKULLLED, OUTPUT);
    pinMode(CSKULLLED, OUTPUT);
    pinMode(NFSKULLLED, OUTPUT);
    pinMode(NRFLED, OUTPUT);
    pinMode(TEMPLED, OUTPUT);
}

void ledOn(int PIN){
    digitalWrite(PIN, 1);
}
void ledOff(int PIN){
    digitalWrite(PIN, 0);
}
