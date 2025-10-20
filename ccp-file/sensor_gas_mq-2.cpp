#include <Arduino.h>

const int gasPin = 34; // ADC MQ-2

// Moving average filter
const int filterWindow = 10;
int filterValues[filterWindow];
int filterIndex = 0;

// Fungsi konversi sensorValue ke PPM aman
float konversiKePPM_gas_mq2(int sensorValue)
{
    if (sensorValue <= 1)
        sensorValue = 1; // cegah div/0

    // invert jika modul MQ-2 output terbalik
    int invValue = 4095 - sensorValue;

    float RsRo = (4095.0 / invValue) - 1.0;

    // batasi nilai RsRo agar tidak overflow
    if (RsRo > 8)
        RsRo = 8;

    float ppm = 1.0955 * pow(10, 1.3993 * RsRo);
    return ppm;
}

void setup()
{
    Serial.begin(115200);
    pinMode(gasPin, INPUT);

    // inisialisasi filter
    for (int i = 0; i < filterWindow; i++)
        filterValues[i] = analogRead(gasPin);

    Serial.println("Sensor MQ-2 siap, tunggu pemanasan 30 detik...");
    delay(30000); // tunggu sensor stabil
}

void loop()
{
    int raw = analogRead(gasPin);

    // moving average filter
    filterValues[filterIndex] = raw;
    filterIndex = (filterIndex + 1) % filterWindow;

    int sum = 0;
    for (int i = 0; i < filterWindow; i++)
        sum += filterValues[i];
    int avgRaw = sum / filterWindow;

    float gasPPM = konversiKePPM_gas_mq2(avgRaw);

    Serial.print("ADC (filtered): ");
    Serial.print(avgRaw);
    Serial.print(" -> Gas MQ-2 (ppm): ");
    Serial.println(gasPPM, 2);

    delay(500);
}
