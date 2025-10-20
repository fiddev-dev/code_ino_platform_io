#include <Arduino.h>
int flamePin = 23; // digital pin ke D0 sensor

void setup()
{
    Serial.begin(115200);
    pinMode(flamePin, INPUT);
}

void loop()
{
    int flameState = digitalRead(flamePin);
    if (flameState == LOW)
    { // banyak modul D0 LOW saat api terdeteksi
        Serial.println("Api terdeteksi!");
    }
    else
    {
        Serial.println("Tidak ada api.");
    }
    delay(500);
}
