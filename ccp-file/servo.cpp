
#include <ESP32Servo.h>

Servo servo;
int port_servo = 9;

void posisi_servo(int posisi)
{
    servo.write(posisi);
}

void setup()
{
    Serial.begin(9600);
    servo.attach(port_servo);
    posisi_servo(0);
}
void loop()
{
    posisi_servo(0);
    Serial.println("servo 0 derajat");
    delay(1000);
    posisi_servo(90);
    Serial.println("servo 90 derajat");
    delay(1000);
}
