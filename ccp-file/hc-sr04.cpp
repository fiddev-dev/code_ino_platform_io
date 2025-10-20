#include <Arduino.h>

int trig_sensor_jarak = 2;
int echo_sensor_jarak = 3;

int baca_sensor_jarak()
{
    int pulse, inches, cm;
    digitalWrite(trig_sensor_jarak, LOW);
    delayMicroseconds(2);
    digitalWrite(trig_sensor_jarak, HIGH);
    delayMicroseconds(10);
    digitalWrite(trig_sensor_jarak, LOW);
    pulse = pulseIn(echo_sensor_jarak, HIGH);
    cm = pulse * 0.034 / 2;
    inches = cm * 2.54;
    return cm;
}

void setup()
{
    Serial.begin(9600);
    pinMode(trig_sensor_jarak, OUTPUT);
    pinMode(echo_sensor_jarak, INPUT);
}
void loop()
{
    int sensor_jarak = baca_sensor_jarak();
    Serial.println("Jarak : " + (String)sensor_jarak);
}
