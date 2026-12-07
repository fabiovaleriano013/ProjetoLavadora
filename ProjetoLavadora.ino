#include "src/config/Config.h"
#include "src/wifi/WifiConexao.h"
#include "src/buttons/Buttons.h"
#include "src/monitoring/Monitoring.h"
#include "src/web/ServidorWeb.h"

void setup() {
  Serial.begin(115200);
  delay(200);
  botoesIniciar();
  monitoramentoIniciar();
  wifiIniciar();
  servidorWebIniciar();
}

void loop() {
  servidorWebAtualizar();
  botoesAtualizar();        // desliga os pulsos de 500 ms sem bloquear
  monitoramentoAtualizar(); // verifica fim da lavagem
}
