#include <Arduino.h>

const int vibrationPin = 23; // pin digital SW-420

void setup()
{
    Serial.begin(115200);
    pinMode(vibrationPin, INPUT);
}

void loop()
{
    int state = digitalRead(vibrationPin);

    if (state == HIGH)
    {
        Serial.println("Getaran terdeteksi!");
    }
    else
    {
        Serial.println("Tenang...");
    }

    delay(100); // delay agar serial monitor stabil
}
