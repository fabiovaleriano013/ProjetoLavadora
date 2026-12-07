#pragma once
#include <Arduino.h>

enum BotaoId {
  BTN_ENXAGUE_EXTRA,
  BTN_MAIS_SECAS,
  BTN_REUTILIZAR_AGUA,
  BTN_INICIAR_DESLIGAR,
  BTN_AVANCAR_ETAPA,
  BTN_TOTAL
};

void botoesIniciar();
void botoesAcionar(BotaoId id);   // inicia pulso de 500 ms
void botoesAtualizar();           // encerra pulsos vencidos
const char* botaoNome(BotaoId id);
