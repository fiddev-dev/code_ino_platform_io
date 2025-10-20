#include <Arduino.h>

int port_buzzer = 1;

void buzzer_on()
{
    digitalWrite(port_buzzer, HIGH);
}
void buzzer_off()
{
    digitalWrite(port_buzzer, LOW);
}
void buzzer_bip()
{
    digitalWrite(port_buzzer, HIGH);
    delay(500);
    digitalWrite(port_buzzer, LOW);
}
void buzzer_bipbip()
{
    digitalWrite(port_buzzer, HIGH);
    delay(500);
    digitalWrite(port_buzzer, LOW);
    delay(500);
    digitalWrite(port_buzzer, HIGH);
    delay(500);
    digitalWrite(port_buzzer, LOW);
    delay(500);
}

void setup()
{
    Serial.begin(9600);
    pinMode(port_buzzer, OUTPUT);
    buzzer_bipbip();
}
void loop()
{
    // buzzer_on();
    // Serial.println("buzzer_on");
    // delay(1000);
    // buzzer_off();
    // Serial.println("buzzer_off");
    // delay(1000);
}
