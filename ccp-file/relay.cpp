#include <Arduino.h>

int relay = 13;

void relay_on()
{
    // Aktif low, dibalik jadi High jika terbalik
    digitalWrite(relay, LOW);
}
void relay_off()
{
    digitalWrite(relay, HIGH);
}

void setup()
{
    Serial.begin(9600);
    pinMode(relay, OUTPUT);
    relay_off();
}
void loop()
{
    relay_on();
    Serial.println("relay ON");
    delay(1000);
    relay_off();
    Serial.println("relay OFF");
    delay(1000);
}
