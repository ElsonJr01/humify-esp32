#pragma once
// VIEW: saídas físicas (OLED, LEDs, buzzer)
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "Model.h"

namespace View {
  static Adafruit_SSD1306 oled(128, 64, &Wire, -1);
  static volatile int nivelAtual = NORMAL;

  inline void iniciar() {
    pinMode(PIN_LED_G, OUTPUT); pinMode(PIN_LED_Y, OUTPUT);
    pinMode(PIN_LED_R, OUTPUT); pinMode(PIN_BUZZER, OUTPUT);
    oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
    oled.clearDisplay(); oled.setTextColor(WHITE); oled.display();
  }
  inline void mostrar(const RegistroAmbiental& r, bool wifi) {
    nivelAtual = r.nivel_alerta;
    digitalWrite(PIN_LED_G, r.nivel_alerta == NORMAL);
    digitalWrite(PIN_LED_Y, r.nivel_alerta == ATENCAO);
    digitalWrite(PIN_LED_R, r.nivel_alerta == CRITICO);
    const char* nomes[] = {"NORMAL", "ATENCAO", "CRITICO"};
    oled.clearDisplay(); oled.setTextSize(1); oled.setCursor(0, 0);
    oled.printf("HUMIFY  WiFi:%s\n", wifi ? "ok" : "--");
    oled.printf("Solo bruta: %.0f%%\nSolo filtr: %.0f%%\n", r.umidade_bruta, r.umidade_filtrada);
    oled.printf("Temp: %.1fC Ar:%.0f%%\n", r.temperatura, r.umidade_ar);
    oled.printf("%s Bomba:%s", nomes[r.nivel_alerta], r.bomba ? "ON" : "off");
    oled.display();
  }
  // Atenção: bipe curto; Crítico: bipe longo
  inline void buzzerTick() {
    if (nivelAtual == NORMAL) { digitalWrite(PIN_BUZZER, LOW); return; }
    digitalWrite(PIN_BUZZER, HIGH); vTaskDelay(pdMS_TO_TICKS(nivelAtual == CRITICO ? 300 : 80));
    digitalWrite(PIN_BUZZER, LOW);
  }
}
