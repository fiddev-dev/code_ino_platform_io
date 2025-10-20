#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Alamat I2C LCD biasanya 0x27 atau 0x3F, coba sesuaikan dengan LCD kamu
LiquidCrystal_I2C lcd(0x27, 16, 2); // 16 kolom, 2 baris

void setup()
{
    lcd.init();                // Inisialisasi LCD
    lcd.backlight();           // Nyalakan lampu latar LCD
    lcd.setCursor(0, 0);       // Set posisi kursor kolom 0, baris 0
    lcd.print("Hello ESP32!"); // Tampilkan teks
}

void loop()
{
    // Bisa tambahkan update teks di sini jika perlu
}
