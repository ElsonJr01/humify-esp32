# Humify – Firmware ESP32 (Arduino IDE, placa ESP32 Dev Module)
Abra `humify/humify.ino`. Edite `Config.h` (Wi-Fi, API_URL, API_KEY, calibração).
Bibliotecas: DHT sensor library, Adafruit SSD1306, Adafruit GFX.
MVC: Model.h (dados, VetorCircular, MediaMovel) | View.h (OLED, LEDs, buzzer) | Controller.h (tarefas FreeRTOS, histerese) | Network.h (Wi-Fi + HTTP POST).
| Disciplina | Onde |
|---|---|
| Estrutura de Dados | VetorCircular, RegistroAmbiental |
| Teoria das Comunicações | analogRead 12 bits -> adcParaPercentual -> JSON |
| PDS | MediaMovel |
| Redes | Network.h -> /api/data |
| Sistemas Embarcados | 4 tarefas, filas e mutex |
| Controle I | ControladorHisterese, e(t)=r-y |
