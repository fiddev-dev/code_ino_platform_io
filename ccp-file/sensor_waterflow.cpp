#include <Arduino.h>

const int port_waterflow_ = 13;
volatile int pulse_waterflow_ = 0;
unsigned long oldTime_waterflow_ = 0;
float totalVolume_ = 0.0;

// YF-S401 memiliki sekitar 420 pulse per liter.

/*
cara kalibrasi (HANYA JIKA PEMBACAAN SENSOR JAUH BERBEDA DENNGAN ASLI (perbedaan lebih dari 20ml))
(TIDAK BOLEH ADA GELEMBUNG UDARA DIDALAM SENSOR)
1. siapkan gelas takar (ada ukuran mililiter)
2. siapkan gelas biasa
3. sambungkan sensor waterflow dengan esp32
4. siapkan selang dan sambungkan waterflow ke pompa DC. satu ujung selang ke gelas biasa yang lain ke gelas takar,
air mengalir dari gelas biasa ke kelas takar.
5. nilai kalibrasi ada di pulse per liter, nilai tinggal ditambah atau dikurangi tergantung perbedaan antara volume air yang sudah mengalir ke
gelas takar dengan yang terbaca di sensor waterflow.
6. snesor waterflow bisa bekerja pada 5v dan 3.3v

*/
const float PULSES_PER_LITER_ = 420.0;

void pulse_waterflow_ISR_()
{
    pulse_waterflow_++;
}

float konversi_(float volume)
{
    return volume * 100;
}

float baca_waterflow_()
{
    unsigned long currentTime_ = millis();
    static float flowRate_ = 0.0;

    if (currentTime_ - oldTime_waterflow_ > 1000)
    {
        // Konversi pulse menjadi liter per menit
        flowRate_ = (pulse_waterflow_ / PULSES_PER_LITER_) * 60.0; // LPM
        totalVolume_ += (pulse_waterflow_ / PULSES_PER_LITER_);    // Tambah volume dalam liter

        // Tampilkan data
        Serial.print("Pulse: ");
        Serial.println(pulse_waterflow_);
        Serial.print("Flow rate: ");
        Serial.print(flowRate_);
        Serial.println(" L/min");
        Serial.print("Total Volume: ");
        Serial.print(konversi_(totalVolume_));
        Serial.println(" ml");

        // Reset nilai
        oldTime_waterflow_ = currentTime_;
        pulse_waterflow_ = 0;
    }

    return flowRate_;
}

void setup()
{
    Serial.begin(9600);

    pinMode(port_waterflow_, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(port_waterflow_), pulse_waterflow_ISR_, FALLING);
}
void loop()
{
    baca_waterflow_();
}
