#include <Arduino.h>

const int ldrPin = 34; // pin analog ESP32

void setup()
{
    Serial.begin(115200);
    pinMode(ldrPin, INPUT);
}

void loop()
{
    int ldrValue = analogRead(ldrPin); // 0 - 4095 (ESP32)
    Serial.println(ldrValue);          // tampilkan nilai LDR
    delay(200);
}
