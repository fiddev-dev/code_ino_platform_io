#include <Arduino.h>

const int port_gas_mq135 = 34;

float konversiKePPM_gas_mq135(int sensorValue)
{
    float RsRo = (1023.0 / sensorValue) - 1.0;
    float ppmNH3 = 1.0955 * pow(10, 1.3993 * RsRo);
    return ppmNH3;
}

void setup()
{
    Serial.begin(9600);
    pinMode(port_gas_mq135, INPUT);
}
void loop()
{
    float gas_mq135 = (analogRead(port_gas_mq135));
    Serial.println("GAS MQ135 : " + (String)gas_mq135);
}
