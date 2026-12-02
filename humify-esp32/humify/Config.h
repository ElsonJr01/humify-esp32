#pragma once
// ===== CONFIG (edite aqui) =====
#define WIFI_SSID   "SUA_REDE"
#define WIFI_PASS   "SUA_SENHA"
#define API_URL     "https://SEU-PROJETO.vercel.app/api/data"
#define API_KEY     "troque-esta-chave"

// Pinos
#define PIN_SOLO   34   // ADC1 (entrada analógica)
#define PIN_DHT     4
#define PIN_LED_G  25
#define PIN_LED_Y  26
#define PIN_LED_R  27
#define PIN_BUZZER 14
#define PIN_BOMBA  32   // gate do MOSFET / módulo relé

// Calibração do sensor capacitivo (MEDIR no substrato real!)
// Sensor capacitivo: ADC alto = seco, ADC baixo = molhado
#define ADC_SECO    3200
#define ADC_MOLHADO 1400

// Limites (DEFINIR com referência técnica de Eisenia fetida)
#define LIM_CRITICO   30.0f   // % abaixo = crítico
#define LIM_ATENCAO   45.0f   // % abaixo = atenção
#define BOMBA_LIGA    35.0f   // histerese: liga abaixo
#define BOMBA_DESLIGA 50.0f   // histerese: desliga acima
#define BOMBA_HABILITADA false // sem reservatório: mantenha false
#define BOMBA_MAX_MS  5000UL   // trava de segurança

#define JANELA_FILTRO 5
#define TAM_HISTORICO 60
#define PERIODO_LEITURA_MS 2000  // DHT22 precisa >= 2 s
#define PERIODO_ENVIO_MS   5000
