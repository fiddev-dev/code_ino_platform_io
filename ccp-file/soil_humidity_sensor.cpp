#include <Arduino.h>

const int soilPin = 34; // Pin ADC ESP32 untuk AO sensor tanah

void setup()
{
    Serial.begin(115200);
    delay(1000);
    Serial.println("Mulai monitoring kelembaban tanah...");
}

void loop()
{
    int adcValue = analogRead(soilPin); // baca nilai ADC (0 - 4095 di ESP32)

    // Konversi ke persentase (opsional, perlu kalibrasi)
    // Anggap: 0 = sangat basah, 4095 = sangat kering
    float kelembaban = 100 - ((adcValue / 4095.0) * 100.0);

    Serial.print("ADC: ");
    Serial.print(adcValue);
    Serial.print(" | Kelembaban tanah: ");
    Serial.print(kelembaban, 1);
    Serial.println(" %");

    delay(1000);
}
