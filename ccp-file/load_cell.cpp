#include <Arduino.h>
#include "HX711.h"

const int pinDT_loadcell = 16;
const int pinSCK_loadcell = 4;
HX711 scale_loadcell;

float baca_loadcell()
{
    return scale_loadcell.get_units(1);
}

void setup()
{
    Serial.begin(115200);
    scale_loadcell.begin(pinDT_loadcell, pinSCK_loadcell);

    Serial.println("Tarakan kosong, sedang tare...");
    scale_loadcell.tare(); // nol-kan load cell

    Serial.println("Letakkan beban 125 g...");
    delay(5000); // kasih waktu 5 detik untuk taruh beban

    long reading = scale_loadcell.get_units(10);       // baca rata-rata
    float calibration_factor = (float)reading / 125.0; // bagi dengan berat asli

    scale_loadcell.set_scale(calibration_factor);

    Serial.print("Kalibrasi selesai. Faktor kalibrasi = ");
    Serial.println(calibration_factor, 4);
}

void loop()
{
    float loadcell = baca_loadcell();
    Serial.println("Berat: " + (String)loadcell + " gram");
}
