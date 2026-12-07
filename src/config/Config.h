#pragma once
#include <Arduino.h>

// GPIOs dos optoacopladores
#define PIN_ENXAGUE_EXTRA    13
#define PIN_MAIS_SECAS       14
#define PIN_REUTILIZAR_AGUA  27
#define PIN_INICIAR_DESLIGAR 26
#define PIN_AVANCAR_ETAPA    25

const uint16_t TEMPO_PULSO_MS = 500;   // duração do "toque" no botão
const uint8_t  NIVEL_ATIVO    = HIGH;  // HIGH acende o LED do PC817
const uint8_t  NIVEL_REPOUSO  = LOW;

const char* const WIFI_HOSTNAME = "lavadora";
const char* const WIFI_AP_NOME = "ESP32-Configuracao";
const uint16_t WIFI_PORTAL_TIMEOUT_S = 180;
