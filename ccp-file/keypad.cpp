#include <Arduino.h>
#include <Keypad.h>

const byte rows_keypad = 4;
const byte cols_keypad = 4;

char keyMap_keypad[rows_keypad][cols_keypad] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}};

byte rowPins_keypad[rows_keypad] = {19, 18, 5, 17}; // ganti sesuai ESP32
byte colPins_keypad[cols_keypad] = {16, 4, 0, 2};   // ganti sesuai ESP32

Keypad keypad = Keypad(makeKeymap(keyMap_keypad), rowPins_keypad, colPins_keypad, rows_keypad, cols_keypad);

void setup()
{
    Serial.begin(115200);
}

void loop()
{
    char key_keypad = keypad.getKey();
    if (key_keypad != NO_KEY)
    {
        Serial.print("Tombol: ");
        Serial.println(key_keypad);
    }
}
