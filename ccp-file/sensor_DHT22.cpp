#include <Arduino.h>

#include "DHTesp.h"

const int dht22_esp_PIN = 13;
DHTesp dht22_esp;

float baca_suhu_dht22_esp()
{
    TempAndHumidity data = dht22_esp.getTempAndHumidity();
    return data.temperature;
}
float baca_kelembaban_dht22_esp()
{
    TempAndHumidity data = dht22_esp.getTempAndHumidity();
    return data.humidity;
}

void setup()
{
    Serial.begin(9600);
    dht22_esp.setup(dht22_esp_PIN, DHTesp::DHT22);
}
void loop()
{
    float suhu_dht22_esp = baca_suhu_dht22_esp();
    float kelembaban_dht22_esp = baca_kelembaban_dht22_esp();
    if (isnan(suhu_dht22_esp) || isnan(kelembaban_dht22_esp))
    {
        Serial.println("Gagal membaca sensor DHT22!");
    }
    else
    {
        // Menampilkan data kelembaban dan suhu
        Serial.print("Kelembaban dht22_esp : ");
        Serial.print(kelembaban_dht22_esp);
        Serial.print("% ");
        Serial.print("Suhu dht22_esp : ");
        Serial.print(suhu_dht22_esp);
        Serial.println("°C");
    }
}
