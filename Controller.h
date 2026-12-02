#pragma once
// CONTROLLER: classificação, histerese (Controle I) e tarefas FreeRTOS
#include <DHT.h>
#include "Model.h"
#include "View.h"
#include "Network.h"

static DHT dht(PIN_DHT, DHT22);
static VetorCircular<RegistroAmbiental, TAM_HISTORICO> historico;
static SemaphoreHandle_t mtx;
static QueueHandle_t qSensor, qView, qNet;

struct Leitura { int adc; float temp, ar; };

// Realimentação: erro e(t) = r - y ; histerese evita liga/desliga repetido
class ControladorHisterese {
  bool ligada = false; unsigned long t0 = 0;
 public:
  bool atualiza(float y) {
    float erro = BOMBA_DESLIGA - y;           // r(t) - y(t)
    if (!BOMBA_HABILITADA) return false;
    if (!ligada && y < BOMBA_LIGA) { ligada = true; t0 = millis(); }
    else if (ligada && (erro <= 0 || millis() - t0 > BOMBA_MAX_MS)) ligada = false;
    return ligada;
  }
};

static int classifica(float u) {
  if (u < LIM_CRITICO) return CRITICO;
  if (u < LIM_ATENCAO) return ATENCAO;
  return NORMAL;
}

// Tarefa 1: coleta dos sensores
static void taskSensor(void*) {
  for (;;) {
    Leitura l{analogRead(PIN_SOLO), dht.readTemperature(), dht.readHumidity()};
    if (isnan(l.temp)) l.temp = -1;   // falha do DHT
    if (isnan(l.ar))   l.ar = -1;
    xQueueSend(qSensor, &l, 0);
    vTaskDelay(pdMS_TO_TICKS(PERIODO_LEITURA_MS));
  }
}

// Tarefa 2: filtragem, classificação, controle e histórico
static void taskProcess(void*) {
  MediaMovel<JANELA_FILTRO> filtro; ControladorHisterese ctrl; Leitura l;
  for (;;) {
    if (xQueueReceive(qSensor, &l, portMAX_DELAY)) {
      RegistroAmbiental r;
      r.adc_bruto = l.adc;
      r.umidade_bruta = adcParaPercentual(l.adc);
      r.umidade_filtrada = filtro.add(r.umidade_bruta);
      r.temperatura = l.temp; r.umidade_ar = l.ar; r.tempo = millis();
      r.nivel_alerta = classifica(r.umidade_filtrada);
      r.bomba = ctrl.atualiza(r.umidade_filtrada);
      digitalWrite(PIN_BOMBA, r.bomba);
      xSemaphoreTake(mtx, portMAX_DELAY); historico.push(r); xSemaphoreGive(mtx);
      xQueueOverwrite(qView, &r);
      xQueueOverwrite(qNet, &r);
      Serial.printf("adc=%d bruta=%.1f filtrada=%.1f T=%.1f nivel=%d bomba=%d\n",
        r.adc_bruto, r.umidade_bruta, r.umidade_filtrada, r.temperatura, r.nivel_alerta, r.bomba);
    }
  }
}

// Tarefa 3: Wi-Fi + HTTP POST
static void taskNet(void*) {
  RegistroAmbiental r;
  for (;;) {
    if (xQueuePeek(qNet, &r, 0)) Rede::enviar(r);
    vTaskDelay(pdMS_TO_TICKS(PERIODO_ENVIO_MS));
  }
}

// Tarefa 4: LEDs, buzzer e display
static void taskView(void*) {
  RegistroAmbiental r;
  for (;;) {
    if (xQueueReceive(qView, &r, pdMS_TO_TICKS(500))) View::mostrar(r, Rede::conectado());
    View::buzzerTick();
  }
}

static void iniciarSistema() {
  pinMode(PIN_BOMBA, OUTPUT); digitalWrite(PIN_BOMBA, LOW);
  analogReadResolution(12);
  dht.begin(); View::iniciar(); Rede::iniciar();
  mtx = xSemaphoreCreateMutex();
  qSensor = xQueueCreate(5, sizeof(Leitura));
  qView = xQueueCreate(1, sizeof(RegistroAmbiental));
  qNet  = xQueueCreate(1, sizeof(RegistroAmbiental));
  xTaskCreatePinnedToCore(taskSensor,  "sensor",  3072, NULL, 3, NULL, 1);
  xTaskCreatePinnedToCore(taskProcess, "process", 4096, NULL, 2, NULL, 1);
  xTaskCreatePinnedToCore(taskNet,     "net",     8192, NULL, 1, NULL, 0);
  xTaskCreatePinnedToCore(taskView,    "view",    4096, NULL, 1, NULL, 1);
}
