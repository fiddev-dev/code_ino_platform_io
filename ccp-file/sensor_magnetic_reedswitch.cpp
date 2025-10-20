#include <Arduino.h>

// Pin digital ESP32 yang terhubung ke KY-025
const int reedPin = 23; // ganti sesuai pin ESP32

void setup()
{
    Serial.begin(115200);
    pinMode(reedPin, INPUT_PULLUP); // menggunakan internal pull-up
}

void loop()
{
    int state = digitalRead(reedPin);

    if (state == HIGH)
    {
        Serial.println("Magnet terdeteksi! (Switch tertutup)");
    }
    else
    {
        Serial.println("Tidak ada magnet. (Switch terbuka)");
    }

    delay(200); // delay 200ms agar serial monitor stabil
}
