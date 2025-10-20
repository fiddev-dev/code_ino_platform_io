#include <Arduino.h>

// sensor pulse tanpa library

// pada esp32 wajib pakai 3.3v

int batas_atas = 2000;        // nlai max sensor pulse dilihat dari serial monitor atau serial plotter
int batas_bawah = 1800;       // nilai min sensor pulse  dilihat dari serial monitor atau serial plotter
int batas_deteksi = 2500;     // nilai batas terbaca 1 gelombang/beat
int pin_Sensor_pulse = 34;    // pin data
int pin_led_Sensor_pulse = 0; // pin led

int jumlah_beat = 0;    // menyimpan jumlah beat
bool terhitung = false; // untuk memastikan beat + 1 hanya 1 kali setelah lewat batas_deteksi
int timer_pulse1 = 0;   // untuk menampilkan hasil setiap 60 detik
int timer_pulse2 = 0;

int data = 0;
int data_konversi = 0;
const int jumlah_sampel = 10; // Jumlah sampel untuk perhitungan rata-rata untuk mengurangi noise sinyal yang telah diperkuat
int sampel[jumlah_sampel];    // Array penyimpan sampel
int indeks = 0;

void proses_pulse()
{
    // Ambil nilai analog dari pin sinyal
    int pembacaan = analogRead(pin_Sensor_pulse);

    // Tambahkan nilai ke array sampel, dan pindahkan indeks
    sampel[indeks] = pembacaan;
    indeks = (indeks + 1) % jumlah_sampel;

    // Hitung rata-rata dari nilai sampel
    long total = 0;
    for (int i = 0; i < jumlah_sampel; i++)
    {
        total += sampel[i];
    }
    data = total / jumlah_sampel;

    // Konversi data dengan mempertimbangkan batas atas dan bawah untuk memperkuat sinyal
    // diperlukan karena sinyal asli sensor sangat lemah, sulit dibedakan
    data_konversi = map(data - batas_bawah, 0, batas_atas - batas_bawah, 0, 4096);

    // Tampilkan data ke Serial Monitor
    // Serial.println(String(data) + "," + String(data_konversi) + ",0");
}

void pulse()
{
    while (1)
    {
        timer_pulse1 = millis() - timer_pulse2;

        proses_pulse();

        if (data_konversi >= batas_deteksi)
        {
            if (!terhitung)
            {
                terhitung = true;
                digitalWrite(pin_led_Sensor_pulse, HIGH);
                jumlah_beat += 1;
            }
        }
        else
        {
            terhitung = false;
        }

        if (timer_pulse1 >= 60000)
        {
            Serial.println("BPM : " + String(jumlah_beat));
            delay(5000);
            timer_pulse2 = millis();
            jumlah_beat = 0;
            break;
        }
        else
        {
            Serial.println("waktu : " + String(timer_pulse1 / 1000));
        }

        delay(10);
        digitalWrite(pin_led_Sensor_pulse, LOW);
    }
}

void setup()
{
    Serial.begin(9600);
    pinMode(pin_Sensor_pulse, INPUT);
    pinMode(pin_led_Sensor_pulse, OUTPUT);
    Serial.begin(115200);
    // Inisialisasi sampel awal menjadi 0
    for (int i = 0; i < jumlah_sampel; i++)
    {
        sampel[i] = 0;
    }
}
void loop()
{
    // put your main code here, to run repeatedly:
    pulse();
}
