#include <Arduino.h>

const int waterPin = 34; // Pin ADC ESP32

void setup()
{
    Serial.begin(115200);
    delay(1000);
    Serial.println("Mulai monitoring sensor air...");
}

void loop()
{
    int nilaiADC = analogRead(waterPin); // Baca nilai analog (0 - 4095 di ESP32)

    // Konversi ke persen (opsional)
    float persen = (nilaiADC / 4095.0) * 100.0;

    Serial.print("ADC: ");
    Serial.print(nilaiADC);
    Serial.print(" | Persen: ");
    Serial.print(persen, 1);
    Serial.println(" %");

    delay(1000);
}
