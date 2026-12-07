#include "Buttons.h"
#include "../config/Config.h"

static const uint8_t PINOS[BTN_TOTAL] = {
  PIN_ENXAGUE_EXTRA, PIN_MAIS_SECAS, PIN_REUTILIZAR_AGUA,
  PIN_INICIAR_DESLIGAR, PIN_AVANCAR_ETAPA
};

static const char* NOMES[BTN_TOTAL] = {
  "Enxague extra", "Mais secas", "Reutilizar agua",
  "Iniciar/desligar", "Avancar etapa"
};

static bool pulsoAtivo[BTN_TOTAL];
static unsigned long pulsoInicio[BTN_TOTAL];

void botoesIniciar() {
  for (int i = 0; i < BTN_TOTAL; i++) {
    pinMode(PINOS[i], OUTPUT);
    digitalWrite(PINOS[i], NIVEL_REPOUSO);  // começa desligado
    pulsoAtivo[i] = false;
  }
}

void botoesAcionar(BotaoId id) {
  digitalWrite(PINOS[id], NIVEL_ATIVO);
  pulsoAtivo[id] = true;
  pulsoInicio[id] = millis();
}

void botoesAtualizar() {
  for (int i = 0; i < BTN_TOTAL; i++) {
    if (pulsoAtivo[i] && millis() - pulsoInicio[i] >= TEMPO_PULSO_MS) {
      digitalWrite(PINOS[i], NIVEL_REPOUSO);
      pulsoAtivo[i] = false;
    }
  }
}

const char* botaoNome(BotaoId id) { return NOMES[id]; }
