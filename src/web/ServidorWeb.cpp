#include <WiFi.h>
#include <WebServer.h>     // biblioteca do core ESP32
#include "ServidorWeb.h"
#include "PaginaHtml.h"
#include "../buttons/Buttons.h"
#include "../monitoring/Monitoring.h"
#include "../notifications/Notifications.h"

static WebServer server(80);

static void rotaBotao(BotaoId id) {
  botoesAcionar(id);
  monitoramentoRegistrarAcionamento(id);
  server.send(200, "text/plain", String("OK: ") + botaoNome(id));
}

static void rotaStatus() {
  String j = "{";
  j += "\"wifi\":" + String(WiFi.status() == WL_CONNECTED ? "true" : "false");
  j += ",\"rssi\":" + String(WiFi.RSSI());
  j += ",\"ip\":\"" + WiFi.localIP().toString() + "\"";
  j += ",\"ultima\":\"" + String(monitoramentoUltimaFuncao()) + "\"";
  j += ",\"ativo\":" + String(monitoramentoAtivo() ? "true" : "false");
  j += ",\"segundos\":" + String(monitoramentoSegundos());
  j += ",\"aviso\":\"" + String(notificacaoMensagem()) + "\"";
  j += "}";
  server.send(200, "application/json", j);
}

void servidorWebIniciar() {
  server.on("/", []() { server.send_P(200, "text/html", PAGINA_HTML); });
  server.on("/status", rotaStatus);
  server.on("/enxague-extra",    []() { rotaBotao(BTN_ENXAGUE_EXTRA); });
  server.on("/mais-secas",       []() { rotaBotao(BTN_MAIS_SECAS); });
  server.on("/reutilizar-agua",  []() { rotaBotao(BTN_REUTILIZAR_AGUA); });
  server.on("/iniciar-desligar", []() { rotaBotao(BTN_INICIAR_DESLIGAR); });
  server.on("/avancar-etapa",    []() { rotaBotao(BTN_AVANCAR_ETAPA); });
  server.begin();
  Serial.println("Servidor web iniciado na porta 80");
}

void servidorWebAtualizar() {
  server.handleClient();
}
