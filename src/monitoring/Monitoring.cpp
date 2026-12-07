#include <Arduino.h>
#include "Monitoring.h"
#include "../notifications/Notifications.h"

static bool processoAtivo = false;
static unsigned long inicioMs = 0;
static const char* ultimaFuncao = "Nenhuma";

void monitoramentoIniciar() {
  processoAtivo = false;
}

void monitoramentoRegistrarAcionamento(BotaoId id) {
  ultimaFuncao = botaoNome(id);

  if (id == BTN_INICIAR_DESLIGAR) {
    // Alterna: o botão físico também liga/desliga a máquina
    processoAtivo = !processoAtivo;
    if (processoAtivo) inicioMs = millis();
  }
}

// Detecção do fim da lavagem.
// PROTÓTIPO: sempre retorna false, pois ainda não há sensores nem
// integração com a máquina. O término real dependerá de uma futura
// integração (ex.: sensor de corrente, vibração, som ou LED de status).
bool verificarFimLavagem() {
  return false;
}

void monitoramentoAtualizar() {
  if (processoAtivo && verificarFimLavagem()) {
    processoAtivo = false;
    notificarFimLavagem();
  }
}

bool monitoramentoAtivo() { return processoAtivo; }

unsigned long monitoramentoSegundos() {
  return processoAtivo ? (millis() - inicioMs) / 1000UL : 0;
}

const char* monitoramentoUltimaFuncao() { return ultimaFuncao; }
