#include <Arduino.h>
#include "Notifications.h"

static String mensagem = "";

void notificarFimLavagem() {
  mensagem = "Lavagem finalizada";
  Serial.println("[NOTIFICACAO] Lavagem finalizada");

  // FUTURO: enviar notificação ao celular aqui
  // (ex.: push, webhook ou Atalhos de Automação do iPhone).
}

const char* notificacaoMensagem() {
  return mensagem.length() ? mensagem.c_str() : "Nenhuma";
}
