#include <Arduino.h>

// Pin analog sensor suara KY-037
const int soundSensorPin = 34; // Ganti sesuai pin ESP32 yang mendukung ADC

void setup()
{
    Serial.begin(115200);
    pinMode(soundSensorPin, INPUT);
}

void loop()
{
    int soundValue = analogRead(soundSensorPin); // Membaca nilai analog (0-4095 di ESP32)

    Serial.println(soundValue); // Tampilkan nilai suara
    delay(100);                 // delay 100ms agar lebih stabil
}
