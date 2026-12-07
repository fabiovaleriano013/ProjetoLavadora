#include <WiFi.h>
#include <WiFiManager.h>   // biblioteca tzapu/WiFiManager
#include <ESPmDNS.h>
#include "WifiConexao.h"
#include "../config/Config.h"

void wifiIniciar() {
  WiFi.mode(WIFI_STA);
  WiFi.setHostname(WIFI_HOSTNAME);
  WiFi.setAutoReconnect(true);

  WiFiManager wm;
  wm.setConfigPortalTimeout(WIFI_PORTAL_TIMEOUT_S);

  // Tenta a última rede salva; se falhar, abre o AP de configuração
  if (!wm.autoConnect(WIFI_AP_NOME)) {
    Serial.println("Falha ao conectar. Reiniciando...");
    delay(1000);
    ESP.restart();
  }

  Serial.print("Wi-Fi conectado. IP: ");
  Serial.println(WiFi.localIP());

  if (MDNS.begin(WIFI_HOSTNAME)) {
    MDNS.addService("http", "tcp", 80);
    Serial.print("Acesse: http://");
    Serial.print(WIFI_HOSTNAME);
    Serial.println(".local");
  } else {
    Serial.println("Falha ao iniciar mDNS");
  }
}
