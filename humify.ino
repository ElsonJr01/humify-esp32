// HUMIFY - Hackathon EC-2024
// Bibliotecas: DHT sensor library (Adafruit), Adafruit SSD1306, Adafruit GFX
#include "Controller.h"

void setup() { Serial.begin(115200); iniciarSistema(); }
void loop()  { vTaskDelay(portMAX_DELAY); }
