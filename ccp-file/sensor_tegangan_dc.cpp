#include <Arduino.h>

int port_sensor_tegangan = 34;

float baca_sensor_tegangan()
{
    float R1 = 30000.0; // nilai resistor dari module tegangan. jgn diubah
    float R2 = 7500.0;
    int sensorValue = analogRead(port_sensor_tegangan);
    float tegangan = (sensorValue * 3.3) / 4096.0; // sesuaikan tegangan sesuai board
    tegangan = tegangan / (R2 / (R1 + R2));        // rumus wajib
    // dibawah ini adalah skala nilai, untuk mengatasi masalah perbedaan hasil pengukuran sensor dengan volt sebenarnya, jika tidak ada masalah maka tidak perlu dipakai.
    //   tegangan = tegangan * (10.0 / 15.88); // faktor koreksi // Koreksi faktor penskalaan berdasarkan data percobaan volt sebenarnya 10 tapi terbaca 15.88
    return tegangan;
}

void setup()
{
    Serial.begin(9600);
    pinMode(port_sensor_tegangan, INPUT);
}
void loop()
{
    float sensor_tegangan = baca_sensor_tegangan();
    Serial.println("Tegangan : " + (String)sensor_tegangan);
}
