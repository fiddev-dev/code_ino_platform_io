#include <Wire.h>
#include <MPU6050.h>
#include <math.h>

// Buat objek MPU6050 dengan alamat I2C 0x68 (AD0 → GND)
MPU6050 mpu(0x68);

void setup()
{
    Serial.begin(115200);
    delay(1000);
    Serial.println("Mulai Setup...");

    // Inisialisasi I2C di pin D2 (SDA), D1 (SCL)
    Wire.begin(D2, D1);

    // Inisialisasi sensor
    mpu.initialize();
    if (mpu.testConnection()) {
        Serial.println("MPU6050 terdeteksi dan siap digunakan!");
    } else {
        Serial.println("MPU6050 tidak terdeteksi, cek wiring!");
        while (1) delay(100);
    }
}

void loop()
{
    int16_t ax_raw, ay_raw, az_raw;
    int16_t gx_raw, gy_raw, gz_raw;

    // Ambil data accelerometer & gyroscope (raw)
    mpu.getAcceleration(&ax_raw, &ay_raw, &az_raw);
    mpu.getRotation(&gx_raw, &gy_raw, &gz_raw);

    // Konversi accelerometer ke m/s^2
    float ax = ax_raw / 16384.0 * 9.81;
    float ay = ay_raw / 16384.0 * 9.81;
    float az = az_raw / 16384.0 * 9.81;

    // Konversi gyroscope ke deg/s
    float gx = gx_raw / 131.0;
    float gy = gy_raw / 131.0;
    float gz = gz_raw / 131.0;

    // Hitung pitch & roll dari accelerometer
    float pitch = atan2(ax, sqrt(ay * ay + az * az)) * 180 / PI;
    float roll  = atan2(ay, sqrt(ax * ax + az * az)) * 180 / PI;

    // Tampilkan data di Serial Monitor
    Serial.print("Accel X: "); Serial.print(ax, 2);
    Serial.print(" Y: "); Serial.print(ay, 2);
    Serial.print(" Z: "); Serial.println(az, 2);

    Serial.print("Gyro X: "); Serial.print(gx, 2);
    Serial.print(" Y: "); Serial.print(gy, 2);
    Serial.print(" Z: "); Serial.println(gz, 2);

    Serial.print("Pitch: "); Serial.print(pitch, 2);
    Serial.print("° Roll: "); Serial.println(roll, 2);

    Serial.println("---------------------------");
    delay(500);
}
