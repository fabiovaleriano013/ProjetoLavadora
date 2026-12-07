# Lavadora Acessível

![ESP32](https://img.shields.io/badge/ESP32-E7352C?style=flat-square&logo=espressif&logoColor=white)
![Arduino](https://img.shields.io/badge/Arduino_IDE-00878F?style=flat-square&logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Siri](https://img.shields.io/badge/Siri_%2F_Atalhos-000000?style=flat-square&logo=apple&logoColor=white)
![Status](https://img.shields.io/badge/status-prot%C3%B3tipo_funcional-14532d?style=flat-square)

Sistema IoT que permite a pessoas com deficiência visual controlar uma máquina de lavar roupa convencional **por comandos de voz (Siri)** e por um **painel web acessível**, sem modificar a lógica original do equipamento.

Um ESP32 aciona eletronicamente os botões do painel da lavadora por meio de optoacopladores, reproduzindo o toque do usuário. O protótipo foi aplicado a uma lavadora **Consul Facilite 11 kg** e avaliado com **23 participantes**.

> Projeto desenvolvido como Trabalho de Conclusão de Curso em Ciência da Computação no IFSULDEMINAS — Câmpus Muzambinho (2026): *Desenvolvimento de um Sistema IoT para Promoção da Acessibilidade de Pessoas com Deficiência Visual no Uso de Máquinas de Lavar Roupa*. Orientador: Prof. Dr. Heber Rocha Moreira.

<p align="center">
  <img src="docs/painel.png" alt="Painel web da Lavadora Acessível no celular, nos temas claro e escuro" width="620">
  <br><sub>Painel web servido pelo próprio ESP32, nos temas claro e escuro</sub>
</p>

---

## Sumário

- [Como funciona](#como-funciona)
- [O que está implementado](#o-que-está-implementado)
- [Hardware](#hardware)
- [Firmware](#firmware)
- [Instalação](#instalação)
- [Comandos de voz com a Siri](#comandos-de-voz-com-a-siri)
- [API HTTP](#api-http)
- [Avaliação com participantes](#avaliação-com-participantes)
- [Limitações e trabalhos futuros](#limitações-e-trabalhos-futuros)
- [Autor](#autor)

---

## Como funciona

```mermaid
flowchart LR
    U["Usuário"] -- "voz" --> S["Siri + app Atalhos<br/>(iPhone)"]
    U -- "toque / leitor de tela" --> P["Painel web<br/>lavadora.local"]
    S -- "HTTP GET" --> E["ESP32<br/>servidor web + firmware"]
    P -- "HTTP GET" --> E
    E -- "pulso de 500 ms" --> O["5 optoacopladores<br/>PC817"]
    O -- "fecha o contato<br/>do botão" --> L["Painel da lavadora<br/>(lógica original intacta)"]
    E -. "resposta / status" .-> S
    E -. "/status a cada 2 s" .-> P
```

1. O usuário fala um comando para a Siri (ex.: *"Iniciar lavadora"*) ou toca um botão no painel web.
2. O atalho ou o painel envia uma requisição HTTP para o ESP32 na rede local.
3. O ESP32 gera um pulso de 500 ms no GPIO correspondente, e o optoacoplador fecha o contato daquele botão da lavadora, como se o usuário o tivesse pressionado.
4. A Siri confirma a ação por voz, e o painel atualiza o estado consultando `/status`.

A abordagem é **não invasiva**: o sistema atua apenas nos contatos dos botões, com isolamento elétrico entre o ESP32 e o circuito da máquina, e a lógica de controle original da lavadora permanece inalterada.

---

## O que está implementado

| Funcionalidade | Situação |
| --- | --- |
| Acionamento de 5 botões (enxágue duplo, mais secas, reutilizar água, iniciar/desligar, avançar etapa) | Implementado e testado |
| Comandos de voz pela Siri (5 atalhos com resposta falada) | Implementado e testado |
| Painel web responsivo, com tema claro/escuro, pensado para acessibilidade | Implementado e testado |
| Wi-Fi com portal de configuração (sem senha no código) e endereço `lavadora.local` | Implementado e testado |
| Monitoramento lógico do estado e do tempo decorrido | Implementado |
| Aviso de fim de lavagem (Serial e painel) | Estrutura pronta, sem sensor |
| Gabinete do protótipo para impressão 3D (Autodesk Fusion) | Modelado |
| Seleção automática de programas pelo seletor rotativo | Pesquisa exploratória |
| Sensor de fim de ciclo, notificação push no iPhone, estimativa de duração validada | Trabalhos futuros |

---

## Hardware

| Componente | Quantidade |
| --- | ---: |
| ESP32 DevKit | 1 |
| Optoacoplador PC817 | 5 |
| Resistor em série com o LED de cada PC817 | 5 |
| Gabinete impresso em 3D (base + tampa) | 1 |

O PC817 foi escolhido pelo isolamento de 5 kV entre entrada e saída e por funcionar como chave com a corrente baixa que os GPIOs de 3,3 V do ESP32 fornecem. A saída de cada fototransistor é ligada aos contatos do botão correspondente na placa do painel.

### Mapeamento de GPIOs

| Comando da lavadora | GPIO |
| --- | ---: |
| Enxágue extra/duplo | 13 |
| Mais secas | 14 |
| Reutilizar água | 27 |
| Iniciar/desligar | 26 |
| Avançar etapa | 25 |

Os pinos e a duração do pulso podem ser alterados em [`src/config/Config.h`](src/config/Config.h).

> **Atenção:** a lavadora trabalha ligada à rede elétrica. Desligue-a da tomada antes de abrir o painel ou fazer qualquer ligação, e só faça a instalação se tiver experiência com eletrônica. O projeto foi testado apenas no modelo Consul Facilite 11 kg.

---

## Firmware

O firmware é modular, com responsabilidades separadas em módulos (inspirado no padrão MVC). Os pulsos são temporizados com `millis()`, sem `delay()`, para o servidor continuar respondendo enquanto um botão é acionado.

```text
ProjetoLavadora/
├── ProjetoLavadora.ino        # setup() e loop()
└── src/
    ├── config/Config.h        # GPIOs, duração do pulso, nomes de rede
    ├── wifi/                  # WiFiManager (portal "ESP32-Configuracao") e mDNS (lavadora.local)
    ├── buttons/               # pulsos de 500 ms não bloqueantes nos 5 canais
    ├── web/                   # servidor HTTP, rotas e página do painel
    ├── monitoring/            # estado lógico e tempo decorrido
    └── notifications/         # aviso de fim de lavagem (Serial e painel)
```

---

## Instalação

**Requisitos:** Arduino IDE com o núcleo **ESP32** (Espressif) instalado e a biblioteca **WiFiManager** (tzapu). As bibliotecas `WiFi`, `WebServer` e `ESPmDNS` já vêm com o núcleo ESP32.

1. Clone o repositório e abra `ProjetoLavadora.ino` no Arduino IDE.
2. Selecione a placa ESP32 e a porta correta.
3. Compile e envie para a placa.
4. Abra o Monitor Serial em **115200 baud**.
5. Na primeira execução, o ESP32 cria a rede **`ESP32-Configuracao`**. Conecte-se a ela pelo celular e informe o nome e a senha do seu Wi-Fi no portal que abrir.
6. Depois de conectado, acesse **http://lavadora.local** (ou o IP mostrado no Monitor Serial).

O nome e a senha da rede ficam salvos apenas no ESP32. Nenhuma credencial é gravada no código-fonte.

---

## Comandos de voz com a Siri

Cada comando é um atalho no app **Atalhos** do iPhone. Para criar um:

1. Abra o app **Atalhos** e toque em **+**.
2. Adicione a ação **Obter Conteúdo do URL**, com o endereço `http://lavadora.local/iniciar-desligar` e o método **GET**.
3. Adicione a ação **Falar Texto** com uma confirmação, por exemplo *"Comando enviado para a lavadora"*.
4. Dê ao atalho o nome que você vai falar para a Siri, por exemplo **"Ligar lavadora"**.

Repita trocando a rota para os outros comandos (`/enxague-extra`, `/mais-secas`, `/reutilizar-agua`, `/avancar-etapa`). Depois basta dizer *"E aí, Siri, ligar lavadora"*. O iPhone precisa estar na mesma rede Wi-Fi que o ESP32.

---

## API HTTP

| Rota | Método | Ação |
| --- | --- | --- |
| `/` | GET | Painel web |
| `/enxague-extra` | GET | Pulso no GPIO 13 |
| `/mais-secas` | GET | Pulso no GPIO 14 |
| `/reutilizar-agua` | GET | Pulso no GPIO 27 |
| `/iniciar-desligar` | GET | Pulso no GPIO 26 |
| `/avancar-etapa` | GET | Pulso no GPIO 25 |
| `/status` | GET | Estado atual em JSON |

As rotas de comando respondem `OK: <função>`. Exemplo de resposta de `/status`:

```json
{
  "wifi": true,
  "rssi": -52,
  "ip": "192.168.0.42",
  "ultima": "Iniciar/desligar",
  "ativo": true,
  "segundos": 1325,
  "aviso": "Nenhuma"
}
```

> As rotas de comando usam GET para simplificar os Atalhos e os testes pelo navegador. Como elas alteram o estado da lavadora, migrar para POST é uma melhoria prevista.

---

## Avaliação com participantes

O protótipo foi avaliado com **23 participantes** em duas sessões (28/11 e 01/12/2026): 2 pessoas cegas e 21 pessoas sem deficiência visual que fizeram o teste vendadas.

| Indicador | Resultado |
| --- | ---: |
| Conseguiram usar os comandos de voz | 23 de 23 (100%) |
| Acharam a ativação pela Siri "muito fácil" | 60,9% (o restante, "fácil") |
| Usaram o sistema sem ajuda durante todo o teste | 69,6% |
| Acharam "muito mais fácil" que o painel convencional | 65,2% (o restante, "um pouco mais fácil") |
| Avaliaram a experiência geral como "muito boa" | 65,2% (o restante, "boa") |

Não houve respostas negativas nas perguntas fechadas. A principal sugestão foi ter **mais retorno falado sobre o estado da lavagem**. Como a amostra teve apenas 2 pessoas cegas e nenhuma com baixa visão, os resultados são uma validação inicial e não podem ser generalizados para o público-alvo.

---

## Limitações e trabalhos futuros

O protótipo **não tem sensores na lavadora**. Por isso, o estado e o tempo exibidos são lógicos, baseados nos comandos enviados, e o fim do ciclo não é confirmado fisicamente.

Próximos passos:

- [ ] Sensor de fim de ciclo (corrente, vibração ou LED de estado)
- [ ] Notificação push no iPhone ao terminar a lavagem
- [ ] Estimativa de duração com os tempos do manual ou medições próprias
- [ ] Consulta por voz do tempo restante
- [ ] Seleção automática de programas pelo seletor rotativo
- [ ] Rotas de comando com método POST
- [ ] Testes em outros modelos de lavadora
- [ ] Avaliação com mais pessoas cegas e com baixa visão

---

## Autor

**Fábio Carlos Henrique Valeriano** — Ciência da Computação, IFSULDEMINAS — Câmpus Muzambinho

[![LinkedIn](https://img.shields.io/badge/LinkedIn-0A66C2?style=flat-square&logo=linkedin&logoColor=white)](https://www.linkedin.com/in/f%C3%A1bio-valeriano-1a348b39b/)
[![GitHub](https://img.shields.io/badge/GitHub-fabiovaleriano013-181717?style=flat-square&logo=github&logoColor=white)](https://github.com/fabiovaleriano013)
[![E-mail](https://img.shields.io/badge/E--mail-fabiovaleriano9%40gmail.com-D14836?style=flat-square&logo=gmail&logoColor=white)](mailto:fabiovaleriano9@gmail.com)

Orientador: Prof. Dr. Heber Rocha Moreira
