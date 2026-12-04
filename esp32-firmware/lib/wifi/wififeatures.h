#include <Arduino.h>

using namespace std;

int countAPs();

array<String,10> wifinames();

struct WifiAP {
    char ssid[33];
    int channel;
    int RSSI;
    String encryption;
};


