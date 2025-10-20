#include <Arduino.h>

int port_Kelembaban_Tanah = 34;

void setup()
{
    Serial.begin(9600);
    pinMode(port_Kelembaban_Tanah, INPUT);
}
void loop()
{
    int value_Kelembaban_Tanah = analogRead(port_Kelembaban_Tanah);
    int Kelembaban_Tanah = map(value_Kelembaban_Tanah, 0, 1023, 0, 100);
    Serial.println("Kelembaban Tanah : " + (String)Kelembaban_Tanah);
}
