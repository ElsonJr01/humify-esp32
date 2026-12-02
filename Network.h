#pragma once
// Redes: Wi-Fi + HTTP POST (JSON) para o Vercel
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include "Model.h"

namespace Rede {
  inline void iniciar() { WiFi.mode(WIFI_STA); WiFi.begin(WIFI_SSID, WIFI_PASS); }
  inline bool conectado() { return WiFi.status() == WL_CONNECTED; }
  inline void enviar(const RegistroAmbiental& r) {
    if (!conectado()) { WiFi.reconnect(); return; }  // monitoramento local continua
    char body[200];
    snprintf(body, sizeof(body),
      "{\"adc\":%d,\"bruta\":%.1f,\"filtrada\":%.1f,\"temp\":%.1f,\"ar\":%.1f,\"estado\":%d,\"bomba\":%d}",
      r.adc_bruto, r.umidade_bruta, r.umidade_filtrada, r.temperatura, r.umidade_ar, r.nivel_alerta, r.bomba);
    WiFiClientSecure cli; cli.setInsecure();  // demo: sem validar certificado
    HTTPClient http; http.begin(cli, API_URL);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("x-api-key", API_KEY);
    int code = http.POST((uint8_t*)body, strlen(body));
    Serial.printf("POST -> %d\n", code);
    http.end();
  }
}
