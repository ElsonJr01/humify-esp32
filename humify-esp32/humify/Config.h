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

// Calibração de 2 pontos (MEDIR no substrato real, ver DOCUMENTACAO.md)
// Ponto 1: amostra com 50 % de água. Ponto 2: amostra com 85 % de água.
// Os valores de ADC abaixo são EXEMPLOS: troque pelos seus.
#define CAL_ADC_1   2600
#define CAL_UMID_1  50.0f
#define CAL_ADC_2   1900
#define CAL_UMID_2  85.0f

// Limites de umidade do substrato (%) - literatura: ideal 70 a 85 %
#define LIM_CRITICO   60.0f   // abaixo = crítico
#define LIM_ATENCAO   70.0f   // abaixo = atenção
#define BOMBA_LIGA    65.0f   // histerese: liga abaixo
#define BOMBA_DESLIGA 75.0f   // histerese: desliga acima
#define BOMBA_HABILITADA false // sem reservatório: mantenha false
#define BOMBA_MAX_MS  5000UL   // trava de segurança

#define JANELA_FILTRO 5
#define TAM_HISTORICO 60
#define PERIODO_LEITURA_MS 2000  // DHT22 precisa >= 2 s
#define PERIODO_ENVIO_MS   5000
