#pragma once
// MODEL: dados, vetor circular (Estrutura de Dados) e filtro (PDS)
#include <Arduino.h>
#include "Config.h"

enum Nivel { NORMAL = 0, ATENCAO = 1, CRITICO = 2 };

struct RegistroAmbiental {
  int   adc_bruto;          // valor do ADC (12 bits) - Teoria das Comunicações
  float umidade_bruta;      // % sem filtro
  float umidade_filtrada;   // % após média móvel
  float temperatura;
  float umidade_ar;
  unsigned long tempo;
  int   nivel_alerta;
  bool  bomba;
};

// Vetor circular: guarda as últimas N medições
template <typename T, size_t N>
class VetorCircular {
  T buf[N]; size_t head = 0, count = 0;
 public:
  void push(const T& v) { buf[head] = v; head = (head + 1) % N; if (count < N) count++; }
  size_t size() const { return count; }
  // i = 0 é o mais antigo
  const T& at(size_t i) const { return buf[(head + N - count + i) % N]; }
};

// Filtro de média móvel (PDS)
template <size_t N>
class MediaMovel {
  float w[N] = {0}; size_t i = 0, n = 0; float soma = 0;
 public:
  float add(float x) {
    soma -= w[i]; w[i] = x; soma += x;
    i = (i + 1) % N; if (n < N) n++;
    return soma / n;
  }
};

// Conversão ADC -> % de umidade (quantização -> grandeza física)
inline float adcParaPercentual(int adc) {
  float p = 100.0f * (ADC_SECO - adc) / (float)(ADC_SECO - ADC_MOLHADO);
  return constrain(p, 0.0f, 100.0f);
}
