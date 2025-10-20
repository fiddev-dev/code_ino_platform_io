#include <Arduino.h>

const int lineSensorPin = 34; // pin analog TCRT5000

void setup()
{
    Serial.begin(115200);
    pinMode(lineSensorPin, INPUT);
}

void loop()
{
    int sensorValue = analogRead(lineSensorPin); // 0 - 4095
    Serial.println(sensorValue);
    delay(100);
}
