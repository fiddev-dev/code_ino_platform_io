#include <Arduino.h>

int port_proximity_E18D80 = 15;

void setup()
{
    Serial.begin(9600);
    pinMode(port_proximity_E18D80, INPUT);
}
void loop()
{
    int proximity_E18D80 = digitalRead(port_proximity_E18D80);
    Serial.println("proximity_E18D80 : " + (String)proximity_E18D80);
}
