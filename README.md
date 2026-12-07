# Lavadora Acessível

Projeto para controlar uma lavadora por meio de um ESP32 e optoacopladores, com painel de controle acessível disponível pelo navegador.

## Funcionalidades

- Controle remoto dos principais comandos da lavadora.
- Pulsos elétricos de 500 ms em cada saída optoacoplada.
- Monitoramento lógico do estado iniciado/desligado e do tempo decorrido.
- Servidor web responsivo e acessível.
- Conexão Wi-Fi com portal de configuração.
- Endereço local `lavadora.local` por meio de mDNS.
- Atualização periódica de conexão, sinal Wi-Fi, última função e estado.

## Hardware

- ESP32.
- Cinco optoacopladores PC817 ou circuito equivalente.
- Lavadora compatível com acionamento por contatos isolados.

| Função | GPIO |
| --- | ---: |
| Enxágue extra | 13 |
| Mais secas | 14 |
| Reutilizar água | 27 |
| Iniciar/desligar | 26 |
| Avançar etapa | 25 |

## Bibliotecas

Instale uma placa ESP32 compatível no Arduino IDE e estas bibliotecas:

- `WiFiManager` de tzapu.
- `WiFi` e `WebServer`, fornecidas pelo núcleo ESP32.

## Como instalar

1. Abra `ProjetoLavadora.ino` no Arduino IDE.
2. Selecione uma placa ESP32 compatível.
3. Instale o núcleo ESP32 e a biblioteca `WiFiManager`.
4. Conecte o ESP32 ao computador.
5. Compile e envie o código para a placa.
6. Abra o Monitor Serial a 115200 baud para acompanhar a inicialização.

Na primeira execução, o ESP32 cria o ponto de acesso:

```text
ESP32-Configuracao
```

Conecte-se a essa rede e utilize o portal exibido pelo Wi-FiManager para informar o nome e a senha da rede Wi-Fi.

Depois de conectado, acesse:

```text
http://lavadora.local
```

Ou use o endereço IP exibido no Monitor Serial.

## Painel web

O painel permite acionar:

- Enxágue extra.
- Mais secas.
- Reutilizar água.
- Iniciar/desligar.
- Avançar etapa.

Também mostra o estado da conexão, o sinal Wi-Fi, o tempo de operação, a última função acionada e notificações disponíveis.

## Rotas HTTP

| Rota | Função |
| --- | --- |
| `/` | Página principal |
| `/status` | Estado atual em JSON |
| `/enxague-extra` | Aciona enxágue extra |
| `/mais-secas` | Aciona mais secas |
| `/reutilizar-agua` | Aciona reutilizar água |
| `/iniciar-desligar` | Aciona iniciar/desligar |
| `/avancar-etapa` | Aciona avançar etapa |

Exemplo de resposta de `/status`:

```json
{
  "wifi": true,
  "rssi": -45,
  "ip": "192.168.1.100",
  "ultima": "Iniciar/desligar",
  "ativo": true,
  "segundos": 120,
  "aviso": "Nenhuma"
}
```

## Limitações

Atualmente, o sistema não possui sensores da lavadora. Por isso:

- A detecção automática do fim da lavagem ainda não está implementada.
- As etapas reais não são lidas.
- O tempo ativo é um contador lógico iniciado ao receber o comando iniciar/desligar.
- O envio de notificações para celular está preparado apenas como notificação interna.

Para a monitoragem real, será necessário integrar um sensor de corrente, vibração, som ou LED de estado da máquina.

## Estrutura do projeto

```text
ProjetoLavadora/
├── ProjetoLavadora.ino
├── src/
│   ├── buttons/
│   ├── config/
│   ├── monitoring/
│   ├── notifications/
│   ├── web/
│   └── wifi/
└── README.md
```
