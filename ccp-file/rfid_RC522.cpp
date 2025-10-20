#include <SPI.h>
#include <MFRC522.h>

// Pin ESP32 yang terhubung ke RC522
#define SS_PIN 5   // SDA
#define RST_PIN 22 // RST

MFRC522 rfid(SS_PIN, RST_PIN);

void setup()
{
    Serial.begin(115200);
    SPI.begin();     // Inisialisasi SPI bus
    rfid.PCD_Init(); // Inisialisasi MFRC522
    Serial.println("Scan kartu RFID...");
}

void loop()
{
    // Periksa apakah ada kartu baru
    if (!rfid.PICC_IsNewCardPresent())
    {
        return;
    }

    // Pilih kartu
    if (!rfid.PICC_ReadCardSerial())
    {
        return;
    }

    Serial.print("UID Kartu: ");
    for (byte i = 0; i < rfid.uid.size; i++)
    {
        Serial.print(rfid.uid.uidByte[i] < 0x10 ? " 0" : " ");
        Serial.print(rfid.uid.uidByte[i], HEX);
    }
    Serial.println();

    rfid.PICC_HaltA(); // Hentikan kartu
}
