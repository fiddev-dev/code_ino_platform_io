#include <Arduino.h>

int port_infrared = 34; // bisa digital atau analoggs

void setup()
{
    Serial.begin(9600);
    pinMode(port_infrared, INPUT);
}
void loop()
{
    int infrared = analogRead(port_infrared);
    Serial.println("Infrared : " + (String)infrared);
}
