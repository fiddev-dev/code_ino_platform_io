#include <Arduino.h>

const int pirPin = 23; // pin digital PIR sensor

void setup()
{
    Serial.begin(115200);
    pinMode(pirPin, INPUT);
}

void loop()
{
    int state = digitalRead(pirPin);

    if (state == LOW)
    {
        Serial.println("Gerakan terdeteksi!");
    }
    else
    {
        Serial.println("Tidak ada gerakan");
    }

    delay(200); // delay untuk stabilitas
}
