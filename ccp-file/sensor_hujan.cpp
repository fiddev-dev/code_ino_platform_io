#include <Arduino.h>

int port_sensor_hujan = 13;

void setup()
{
    Serial.begin(9600);
    pinMode(port_sensor_hujan, INPUT);
}

void loop()
{
    int sensor_hujan = digitalRead(port_sensor_hujan);

    if (sensor_hujan == LOW)
    {
        Serial.println("Hujan");
    }
    else
    {
        Serial.println("Tidak Hujan");
    }

    delay(1000); // Memberi jeda 1 detik agar data mudah dibaca
}
