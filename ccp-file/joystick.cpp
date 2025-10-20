#include <Arduino.h>

// Pin joystick
#define VRX_PIN 34 // X-axis (ADC)
#define VRY_PIN 35 // Y-axis (ADC)
#define SW_PIN 32  // Tombol (digital)

// Variabel untuk menyimpan nilai
int xValue = 0;
int yValue = 0;
int swState = 0;

void setup()
{
    Serial.begin(115200);

    pinMode(SW_PIN, INPUT_PULLUP); // tombol menggunakan internal pull-up
}

void loop()
{
    // Baca nilai analog joystick
    xValue = analogRead(VRX_PIN); // range 0 - 4095
    yValue = analogRead(VRY_PIN);

    // Baca tombol (LOW = ditekan)
    swState = digitalRead(SW_PIN);

    // Tampilkan ke serial monitor
    Serial.print("X: ");
    Serial.print(xValue);
    Serial.print(" | Y: ");
    Serial.print(yValue);
    Serial.print(" | Tombol: ");
    if (swState == LOW)
    {
        Serial.println("DITEKAN");
    }
    else
    {
        Serial.println("LEPAS");
    }

    delay(200); // jeda biar lebih mudah dibaca
}
