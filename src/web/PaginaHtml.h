#pragma once

#ifndef __has_include
#define __has_include(x) 0
#endif

#ifndef PROGMEM
#define PROGMEM
#endif

const char PAGINA_HTML[] PROGMEM = R"rawliteral(
<!doctype html>
<html lang="pt-BR">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <meta name="color-scheme" content="light dark">
  <title>Lavadora Acessível</title>
  <style>
    :root {
      color-scheme: light dark;
      --fundo: #f3f6fa;
      --superficie: #fff;
      --texto: #172033;
      --secundario: #46536a;
      --borda: #c5ceda;
      --destaque: #0759b5;
      --destaque-texto: #fff;
      --sucesso: #146c3a;
      --erro: #a32121;
      --sombra: 0 8px 24px rgb(23 32 51 / 8%);
    }

    @media (prefers-color-scheme: dark) {
      :root {
        --fundo: #101722;
        --superficie: #192332;
        --texto: #f1f5fb;
        --secundario: #c1ccdc;
        --borda: #46546a;
        --destaque: #8fc5ff;
        --destaque-texto: #10233a;
        --sucesso: #8ee0ad;
        --erro: #ffaaaa;
        --sombra: 0 8px 24px rgb(0 0 0 / 20%);
      }
    }

    * { box-sizing: border-box; }

    body {
      min-width: 280px;
      margin: 0;
      background: var(--fundo);
      color: var(--texto);
      font: 1rem/1.5 system-ui, -apple-system, "Segoe UI", sans-serif;
    }

    a { color: var(--destaque); }

    .pular {
      position: absolute;
      top: 0.5rem;
      left: 0.5rem;
      z-index: 1;
      padding: 0.75rem;
      transform: translateY(-160%);
      background: var(--superficie);
      border: 2px solid var(--destaque);
      border-radius: 0.5rem;
    }

    .pular:focus { transform: translateY(0); }

    .cabecalho, main, footer {
      width: min(100% - 2rem, 72rem);
      margin-inline: auto;
    }

    .cabecalho {
      display: flex;
      align-items: center;
      justify-content: space-between;
      gap: 1rem;
      padding-block: 1.5rem;
      border-bottom: 1px solid var(--borda);
    }

    h1, h2, p { margin-top: 0; }
    h1 { margin-bottom: 0.2rem; font-size: clamp(1.6rem, 4vw, 2rem); }
    h2 { margin-bottom: 1rem; font-size: 1.25rem; }
    .identificacao, .secundario { color: var(--secundario); }
    .identificacao { margin-bottom: 0; }

    .conexao {
      flex: 0 0 auto;
      max-width: 19rem;
      padding: 0.65rem 0.9rem;
      border: 1px solid var(--borda);
      border-radius: 999px;
      font-weight: 650;
      text-align: center;
    }

    main { padding-block: 1.5rem 2rem; }
    section {
      margin-bottom: 1.25rem;
      padding: clamp(1rem, 3vw, 1.5rem);
      background: var(--superficie);
      border: 1px solid var(--borda);
      border-radius: 1rem;
      box-shadow: var(--sombra);
    }

    .estado {
      display: inline-flex;
      align-items: center;
      min-height: 2.5rem;
      padding: 0.35rem 0.8rem;
      border: 1px solid var(--borda);
      border-radius: 999px;
      font-weight: 700;
    }

    .destaque-estado { font-size: clamp(1.3rem, 4vw, 1.8rem); }
    .dados {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(min(100%, 14rem), 1fr));
      gap: 0.75rem 1.5rem;
      margin: 1rem 0 0;
    }

    .dados div { min-width: 0; }
    dt { color: var(--secundario); font-size: 0.9rem; }
    dd { margin: 0.15rem 0 0; font-weight: 650; overflow-wrap: anywhere; }
    #tempo { font-variant-numeric: tabular-nums; }

    .grade-comandos {
      display: flex;
      justify-content: center;
    }

    .painel-maquina {
      width: min(100%, 32rem);
      margin: 0 auto;
      padding: clamp(0.8rem, 2vw, 1rem) clamp(0.7rem, 2vw, 0.9rem) 0.6rem;
      border: 1px solid #c9d2df;
      border-radius: 1.2rem;
      background: #f2f4f7;
      box-shadow: inset 0 1px 0 rgba(255, 255, 255, 0.7);
    }

    .linha-botoes {
      display: grid;
      grid-template-columns: minmax(0, 2.1fr) minmax(0, 1.2fr) minmax(0, 1.5fr) minmax(0, 1.2fr);
      gap: clamp(0.45rem, 1.5vw, 0.8rem);
      align-items: end;
    }

    .grupo-duplo {
      display: grid;
      grid-template-columns: repeat(2, minmax(0, 1fr));
      gap: clamp(0.35rem, 1vw, 0.55rem);
    }

    .bloco-funcao {
      display: flex;
      flex-direction: column;
      align-items: center;
      justify-content: flex-end;
      min-width: 0;
    }

    .rotulo {
      display: block;
      min-height: 1.2rem;
      margin-bottom: 0.3rem;
      font-size: clamp(0.52rem, 1.5vw, 0.72rem);
      font-weight: 700;
      letter-spacing: 0.01em;
      text-align: center;
      text-transform: lowercase;
      color: #434d5d;
    }

    .rotulo-verde { color: #2e7d4a; }

    .comando {
      display: inline-flex;
      align-items: center;
      justify-content: center;
      width: clamp(3rem, 9vw, 4.2rem);
      height: clamp(3rem, 9vw, 4.2rem);
      padding: 0;
      border: 2px solid transparent;
      border-radius: 50%;
      background: #dfe6f1;
      color: #202a3a;
      font: inherit;
      font-weight: 700;
      text-align: center;
      cursor: pointer;
      box-shadow: inset 0 2px 4px rgba(255, 255, 255, 0.9), 0 2px 8px rgba(25, 34, 51, 0.08);
      transition: transform 0.15s ease, filter 0.15s ease, box-shadow 0.15s ease;
    }

    .comando--verde {
      background: #ffffff;
      border-color: #7fbf8d;
      box-shadow: inset 0 0 0 2px rgba(95, 150, 106, 0.6), 0 2px 8px rgba(25, 34, 51, 0.06);
    }

    .comando--iniciar {
      background: #f29939;
      border-color: #e8a256;
      box-shadow: inset 0 2px 6px rgba(255, 255, 255, 0.45), 0 2px 8px rgba(25, 34, 51, 0.12);
    }

    .comando--avancar {
      background: #4a4f5c;
      border-color: #3a3f4a;
      color: #fff;
      box-shadow: inset 0 2px 5px rgba(255, 255, 255, 0.12), 0 2px 8px rgba(25, 34, 51, 0.14);
    }

    .comando:hover:not(:disabled) { filter: brightness(0.96); }
    .comando:active:not(:disabled) { transform: translateY(1px); }
    .comando:focus-visible, a:focus-visible {
      outline: 3px solid #d27b00;
      outline-offset: 3px;
    }

    .comando:disabled { cursor: wait; opacity: 0.72; }
    .comando svg {
      width: clamp(1.2rem, 3.5vw, 1.7rem);
      height: clamp(1.2rem, 3.5vw, 1.7rem);
      stroke-width: 2.2;
      flex: 0 0 auto;
    }

    .comando--iniciar svg,
    .comando--avancar svg,
    .comando--verde svg,
    .comando:not(.comando--avancar) svg { color: currentColor; }

    .indicador {
      display: flex;
      flex-direction: column;
      align-items: center;
      gap: 0.15rem;
      min-height: 2.2rem;
      margin-top: 0.35rem;
      color: #4d586a;
      font-size: 0.58rem;
      font-weight: 700;
      text-transform: lowercase;
    }

    .led {
      width: 0.72rem;
      height: 0.72rem;
      border: 2px solid #9ca7b4;
      border-radius: 50%;
      background: #edf1f5;
      box-shadow: inset 0 0 0 1px rgba(0, 0, 0, 0.05);
    }

    .led.ativo {
      background: #5bb77d;
      border-color: transparent;
      box-shadow: 0 0 0 2px rgba(91, 183, 125, 0.18), 0 0 10px rgba(91, 183, 125, 0.52);
    }

    .led--laranja.ativo {
      background: #ee9d3d;
      box-shadow: 0 0 0 2px rgba(238, 157, 61, 0.18), 0 0 10px rgba(238, 157, 61, 0.48);
    }

    .led--cinza.ativo {
      background: #4e5768;
      box-shadow: 0 0 0 2px rgba(78, 87, 104, 0.18), 0 0 10px rgba(78, 87, 104, 0.38);
    }

    .led-texto {
      min-height: 0.9rem;
      color: #536079;
    }

    .linha-etapas {
      display: grid;
      grid-template-columns: repeat(5, minmax(0, 1fr));
      gap: 0.3rem;
      padding: clamp(0.5rem, 1.7vw, 0.75rem) clamp(0.45rem, 1.5vw, 0.7rem);
      margin-top: 0.8rem;
      background: #4d5059;
      border-radius: 999px;
      opacity: 0.96;
    }

    .etapa {
      display: flex;
      flex-direction: column;
      align-items: center;
      gap: 0.2rem;
      color: rgba(255, 255, 255, 0.7);
      text-align: center;
      font-size: 0.54rem;
      line-height: 1.1;
      opacity: 0.35;
      transition: opacity 0.2s ease, transform 0.2s ease, filter 0.2s ease, color 0.2s ease;
    }

    .etapa.ativa {
      opacity: 0.9;
      color: #d9f6df;
      filter: brightness(1.08);
    }

    .etapa.piscando {
      opacity: 1;
      color: #aaf9bf;
      transform: scale(1.06);
      filter: brightness(1.6) drop-shadow(0 0 6px rgba(124, 255, 164, 0.9));
      animation: etapa-pisca 0.05s steps(2, end) infinite;
    }

    @keyframes etapa-pisca {
      0%, 45% { opacity: 1; }
      50%, 100% { opacity: 0.15; }
    }

    .etapa svg {
      width: 1.15rem;
      height: 1.15rem;
      opacity: 0.95;
    }

    .nota-etapas {
      margin: 0.45rem 0 0;
      color: #586779;
      font-size: 0.68rem;
      text-align: center;
      line-height: 1.3;
    }

    .sr-only {
      position: absolute;
      width: 1px;
      height: 1px;
      padding: 0;
      margin: -1px;
      overflow: hidden;
      clip: rect(0, 0, 0, 0);
      white-space: nowrap;
      border: 0;
    }

    #feedback, #comunicacao, #aviso { overflow-wrap: anywhere; }
    #feedback { min-height: 1.5rem; margin: 1rem 0 0; font-weight: 650; }
    #comunicacao, #aviso { margin-bottom: 0; }
    .mensagem-erro { color: var(--erro); }
    footer { padding-block: 0 1.5rem; color: var(--secundario); }
    footer p { margin-bottom: 0; }

    @media (max-width: 38rem) {
      .cabecalho { align-items: flex-start; flex-direction: column; }
      .conexao { max-width: 100%; }
    }

    @media (prefers-reduced-motion: reduce) {
      *, *::before, *::after {
        scroll-behavior: auto !important;
        animation-duration: 0.01ms !important;
        animation-iteration-count: 1 !important;
        transition-duration: 0.01ms !important;
      }
    }
  </style>
</head>
<body>
  <a class="pular" href="#comandos">Pular para comandos</a>
  <header class="cabecalho">
    <div>
      <h1>Lavadora Acessível</h1>
      <p class="identificacao">Dispositivo: <span>lavadora.local</span></p>
    </div>
    <p class="conexao">
      <span id="wifi" aria-live="polite">Conexão aguardando...</span><span id="sinal-wifi"></span>
    </p>
  </header>

  <main id="principal">
    <section aria-labelledby="titulo-estado">
      <h2 id="titulo-estado">Estado da lavagem</h2>
      <p class="estado destaque-estado" id="estado" aria-live="polite">Aguardando estado...</p>
      <dl class="dados">
        <div>
          <dt>Tempo decorrido</dt>
          <dd id="tempo" role="timer" aria-live="off">00:00:00</dd>
        </div>
        <div>
          <dt>Última função acionada</dt>
          <dd id="ultima">-</dd>
        </div>
      </dl>
      <p class="secundario" style="margin: 1rem 0 0">
        Este estado é lógico, baseado nos comandos enviados, e não é confirmado por um sensor.
      </p>
    </section>

    <section id="comandos" aria-labelledby="titulo-comandos">
      <h2 id="titulo-comandos">Comandos</h2>
      <div class="grade-comandos">
        <div class="painel-maquina" aria-label="Painel de controle da máquina de lavar">
          <div class="linha-botoes">
            <div class="grupo-duplo">
              <div class="bloco-funcao">
                <span class="rotulo">enxágue duplo</span>
                <button class="comando" type="button" data-rota="/enxague-extra" data-nome="Enxágue Extra" aria-label="Enxágue duplo (enxágue extra)" aria-pressed="false">
                  <svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M12 4.5c0 4.2-6 7.8-6 12.2A6 6 0 0 0 18 16.7C18 12.3 12 8.7 12 4.5Z"/><path d="M9.5 15.3c1.3.7 2.6 1 3.5 1"/><path d="M7.5 10.8c1.8-1.2 3.9-1.8 6.5-1.7"/></svg>
                </button>
                <span class="indicador" aria-live="polite">
                  <span class="led" aria-hidden="true"></span>
                  <span class="led-texto">Desligado</span>
                </span>
              </div>

              <div class="bloco-funcao">
                <span class="rotulo">mais secas</span>
                <button class="comando" type="button" data-rota="/mais-secas" data-nome="Mais Secas" aria-label="Mais secas" aria-pressed="false">
                  <svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M5 17c1.7-4.3 4.7-6.8 9-7.5"/><path d="M7 14c1.4-3.2 3.9-5 7.5-5.5"/><path d="M9 11c.9-2.1 2.8-3.5 5.7-4"/><path d="M4 20h16"/></svg>
                </button>
                <span class="indicador" aria-live="polite">
                  <span class="led" aria-hidden="true"></span>
                  <span class="led-texto">Desligado</span>
                </span>
              </div>
            </div>

            <div class="bloco-funcao">
              <span class="rotulo rotulo-verde">reutilizar água</span>
              <button class="comando comando--verde" type="button" data-rota="/reutilizar-agua" data-nome="Reutilizar Água" aria-label="Reutilizar água" aria-pressed="false">
                <svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M12 3.5c3.6 4.3 5.8 7.4 5.8 10.5A5.7 5.7 0 0 1 12 19c-3.2 0-5.8-2.5-5.8-5C6.2 11 8.4 7.8 12 3.5Z"/><path d="M9.2 13.8c.8 1 1.9 1.4 2.8 1.4"/></svg>
              </button>
              <span class="indicador" aria-live="polite">
                <span class="led" aria-hidden="true"></span>
                <span class="led-texto">Desligado</span>
              </span>
            </div>

            <div class="bloco-funcao">
              <span class="rotulo"><span style="color:#1d8e4a">iniciar</span> / <span style="color:#d4802b">desligar</span></span>
              <button class="comando comando--iniciar" type="button" data-rota="/iniciar-desligar" data-nome="Iniciar/Desligar" aria-label="Iniciar ou desligar" aria-pressed="false">
                <svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M8 6.5A7.5 7.5 0 1 0 16 17.5"/><path d="M12 3v9"/></svg>
              </button>
              <span class="indicador" aria-live="polite">
                <span class="led led--laranja" aria-hidden="true"></span>
                <span class="led-texto">Desligado</span>
              </span>
            </div>

            <div class="bloco-funcao">
              <button class="comando comando--avancar" type="button" data-rota="/avancar-etapa" data-nome="Avançar Etapa" aria-label="Avançar etapa">
                <svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M4 12h10"/><path d="m10 6 6 6-6 6"/><path d="M12 12h8"/></svg>
              </button>
              <span class="rotulo" style="margin-top:0.35rem; color:#4d586a;">avançar etapa</span>
              <span class="indicador" aria-live="polite">
                <span class="led led--cinza" aria-hidden="true"></span>
                <span class="led-texto">Desligado</span>
              </span>
            </div>
          </div>

          <div class="linha-etapas" aria-hidden="true">
            <div class="etapa" data-etapa="molho-longo">
              <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M3 15.5c2.7-5.4 5.4-7.4 9.3-7.2"/><path d="M8 15.5c1.2-1.9 2.7-3.1 5-3.7"/><path d="M11 20.2c1.1-2.1 2.9-3.8 5.2-4.6"/></svg>
              <span>molho<br>longo</span>
            </div>
            <div class="etapa" data-etapa="molho-curto">
              <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M3 15.2c2.7-4.3 5.4-6.2 9.4-6.1"/><path d="M9 18.4c1.4-1.6 2.5-2.6 4.7-3.2"/></svg>
              <span>molho<br>curto</span>
            </div>
            <div class="etapa" data-etapa="lavagem">
              <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M4 16.5c1.6-3.3 4.1-5.3 7.6-5.7"/><path d="M9 9.8c3.2-.7 5.8 1 7.5 4.6"/><path d="M4 20h16"/></svg>
              <span>lavagem</span>
            </div>
            <div class="etapa" data-etapa="enxague">
              <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M12 4.5c0 4.2-6 7.8-6 12.2A6 6 0 0 0 18 16.7C18 12.3 12 8.7 12 4.5Z"/><path d="M9.5 15.3c1.3.7 2.6 1 3.5 1"/></svg>
              <span>enxágue</span>
            </div>
            <div class="etapa" data-etapa="centrifugacao">
              <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M4 9.4c2 2.8 4.3 4.6 7.8 5.4"/><path d="M8.5 5.5c2.1 1.9 3.5 3.8 4.1 6.5"/><path d="M15.8 5.8c1.3 1.2 2.3 2.8 2.9 4.8"/><path d="M17 20.5a4 4 0 0 1-4-4 4 4 0 0 1 8 0 4 4 0 0 1-4 4Z"/></svg>
              <span>centrifugação</span>
            </div>
          </div>

          <p class="nota-etapas">Etapas: sem leitura (sensor não instalado)</p>
        </div>
      </div>
      <div id="estado-aria" class="sr-only" aria-live="polite" aria-atomic="true"></div>
      <p id="feedback" aria-live="polite"></p>
    </section>

    <section aria-labelledby="titulo-monitoramento">
      <h2 id="titulo-monitoramento">Monitoramento</h2>
      <dl class="dados">
        <div>
          <dt>Conexão com o dispositivo</dt>
          <dd id="comunicacao">Aguardando comunicação...</dd>
        </div>
      </dl>
    </section>

    <section aria-labelledby="titulo-notificacoes">
      <h2 id="titulo-notificacoes">Notificações</h2>
      <p id="aviso" aria-live="polite">Nenhum aviso.</p>
    </section>
  </main>

  <footer>
    <p>Lavadora Acessível · Monitoramento lógico do dispositivo</p>
  </footer>

  <script>
    const wifi = document.getElementById('wifi');
    const sinalWifi = document.getElementById('sinal-wifi');
    const estado = document.getElementById('estado');
    const tempo = document.getElementById('tempo');
    const ultima = document.getElementById('ultima');
    const comunicacao = document.getElementById('comunicacao');
    const aviso = document.getElementById('aviso');
    const feedback = document.getElementById('feedback');
    let segundosBase = 0;
    let instanteBase = Date.now();
    let lavagemAtiva = false;
    let ultimoAviso = null;
    let estadoAnterior = null;
    let wifiAnterior = null;

    function atualizarConexao(conectado, sinal) {
      if (conectado !== wifiAnterior) {
        wifi.textContent = conectado ? 'Conectado' : 'Desconectado';
        wifiAnterior = conectado;
      }
      sinalWifi.textContent = conectado ? ', sinal ' + sinal + ' dBm' : '';
    }

    function formatarTempo(valor) {
      const total = Math.max(0, Math.floor(valor));
      const horas = Math.floor(total / 3600);
      const minutos = Math.floor((total % 3600) / 60);
      const segundos = total % 60;
      return [horas, minutos, segundos].map(n => String(n).padStart(2, '0')).join(':');
    }

    function atualizarCronometro() {
      const decorrido = lavagemAtiva ? Math.floor((Date.now() - instanteBase) / 1000) : 0;
      tempo.textContent = formatarTempo(segundosBase + decorrido);
    }

    async function atualizarStatus() {
      try {
        const resposta = await fetch('/status', { cache: 'no-store' });
        if (!resposta.ok) throw new Error('Falha ao consultar o dispositivo');
        const status = await resposta.json();
        const ativo = Boolean(status.ativo);
        const conectado = Boolean(status.wifi);

        if (ativo !== estadoAnterior) {
          estado.textContent = ativo ? 'Lavagem ativa' : 'Lavagem inativa';
          estadoAnterior = ativo;
        }

        atualizarConexao(conectado, status.rssi);
        comunicacao.textContent = 'Comunicando com o dispositivo';
        comunicacao.classList.remove('mensagem-erro');
        ultima.textContent = status.ultima || '-';
        segundosBase = Number(status.segundos) || 0;
        instanteBase = Date.now();
        lavagemAtiva = ativo;
        sincronizarIndicadores(status);
        atualizarCronometro();

        const novoAviso = status.aviso || '';
        if (novoAviso !== ultimoAviso) {
          aviso.textContent = novoAviso || 'Nenhum aviso.';
          ultimoAviso = novoAviso;
        }
      } catch (erro) {
        atualizarConexao(false, 0);
        comunicacao.textContent = 'Sem comunicação com o dispositivo';
        comunicacao.classList.add('mensagem-erro');
      }
    }

    async function acionar(botao) {
      const rota = botao.dataset.rota;
      const nome = botao.dataset.nome;
      botao.disabled = true;
      feedback.classList.remove('mensagem-erro');
      feedback.textContent = 'Enviando comando: ' + nome + '...';

      try {
        const resposta = await fetch(rota, { method: 'GET' });
        if (!resposta.ok) throw new Error('Falha ao enviar o comando');
        feedback.textContent = 'Comando enviado: ' + nome;
        await atualizarStatus();
      } catch (erro) {
        feedback.textContent = 'Erro ao enviar o comando: ' + nome + '. Verifique a conexão.';
        feedback.classList.add('mensagem-erro');
      } finally {
        window.setTimeout(() => { botao.disabled = false; }, 1000);
      }
    }

    const estadoAria = document.getElementById('estado-aria');
    const estadosIndicadores = new Map();
    const avancarPulse = { ativo: false, ate: 0 };
    const opcoesAtivas = new Set();
    const etapas = ['molho-longo', 'molho-curto', 'lavagem', 'enxague', 'centrifugacao'];
    let etapaAtual = -1;
    let maquinaLigada = false; // ciclo só começa após iniciar a lavagem
    let configuracaoAtiva = true; // configuração visível antes do início do processo
    let cicloTimer = null;

    function normalizarTexto(texto) {
      return String(texto || '').trim().toLowerCase().normalize('NFD').replace(/[\u0300-\u036f]/g, '').replace(/\s+/g, ' ');
    }

    function atualizarIndicador(botao, ativo) {
      const bloco = botao.closest('.bloco-funcao');
      const led = bloco && bloco.querySelector('.led');
      const legenda = bloco && bloco.querySelector('.led-texto');
      const estado = Boolean(ativo);
      const nome = botao.dataset.nome || botao.getAttribute('aria-label') || 'Botão';

      if (led) led.classList.toggle('ativo', estado);
      if (legenda) legenda.textContent = estado ? 'Ligado' : 'Desligado';
      if (botao.hasAttribute('aria-pressed')) botao.setAttribute('aria-pressed', String(estado));

      const chave = botao.dataset.rota || nome;
      const anterior = estadosIndicadores.get(chave);
      if (anterior !== undefined && anterior !== estado) {
        estadoAria.textContent = nome + (estado ? ' ligado' : ' desligado');
      }
      estadosIndicadores.set(chave, estado);
    }

    function atualizarEtapas() {
      const lista = document.querySelectorAll('.etapa');
      lista.forEach((item, indice) => {
        const etapaAtualIndex = maquinaLigada ? etapaAtual : -1;
        const jaPassou = etapaAtualIndex >= 0 && indice < etapaAtualIndex;
        const ativa = etapaAtualIndex >= 0 && indice === etapaAtualIndex;
        const futura = etapaAtualIndex >= 0 && indice > etapaAtualIndex;

        item.classList.toggle('ativa', futura && maquinaLigada);
        item.classList.toggle('piscando', ativa && maquinaLigada);
        item.style.opacity = !maquinaLigada ? '0.2' : jaPassou ? '0.2' : futura ? '0.9' : ativa ? '1' : '0.35';
      });
    }

    function avancarEtapa() {
      if (!maquinaLigada) return;
      etapaAtual = (etapaAtual + 1) % etapas.length;
      atualizarEtapas();
    }

    function iniciarCiclo() {
      if (!maquinaLigada) return;
      if (cicloTimer) clearInterval(cicloTimer);
      etapaAtual = 0;
      atualizarEtapas();
      cicloTimer = window.setInterval(() => {
        if (!maquinaLigada) {
          clearInterval(cicloTimer);
          cicloTimer = null;
          return;
        }
        avancarEtapa();
      }, 2000);
    }

    function pararCiclo() {
      if (cicloTimer) clearInterval(cicloTimer);
      cicloTimer = null;
      etapaAtual = -1;
      atualizarEtapas();
    }

    function sincronizarIndicadores(status) {
      configuracaoAtiva = false;
      maquinaLigada = Boolean(status.ativo);
      const ativarOpcao = (rota) => Boolean(opcoesAtivas.has(rota));

      document.querySelectorAll('.comando').forEach(botao => {
        const rota = botao.dataset.rota;
        if (rota === '/avancar-etapa') {
          const bloco = botao.closest('.bloco-funcao');
          const led = bloco && bloco.querySelector('.led');
          const legenda = bloco && bloco.querySelector('.led-texto');
          if (led) led.classList.remove('ativo');
          if (legenda) legenda.textContent = 'Desligado';
          return;
        }

        if (rota === '/iniciar-desligar') {
          atualizarIndicador(botao, maquinaLigada);
          return;
        }

        atualizarIndicador(botao, ativarOpcao(rota));
      });

      if (maquinaLigada) {
        configuracaoAtiva = false;
        iniciarCiclo();
      } else {
        configuracaoAtiva = true;
        pararCiclo();
      }

      atualizarEtapas();
    }

    document.querySelectorAll('.comando').forEach(botao => {
      botao.addEventListener('click', () => {
        const rota = botao.dataset.rota;

        if (rota === '/avancar-etapa') {
          avancarPulse.ate = Date.now() + 1500;
          avancarEtapa();
          if (cicloTimer) {
            clearInterval(cicloTimer);
            cicloTimer = null;
          }
          if (maquinaLigada) {
            cicloTimer = window.setInterval(() => {
              if (!maquinaLigada) {
                clearInterval(cicloTimer);
                cicloTimer = null;
                return;
              }
              avancarEtapa();
            }, 2000);
          }
          acionar(botao);
          return;
        }

        if (['/enxague-extra', '/mais-secas', '/reutilizar-agua'].includes(rota)) {
          const estavaAtiva = opcoesAtivas.has(rota);
          if (estavaAtiva) {
            opcoesAtivas.delete(rota);
            atualizarIndicador(botao, false);
            return;
          }

          opcoesAtivas.add(rota);
          atualizarIndicador(botao, true);
          acionar(botao);
          return;
        }

        acionar(botao);
      });
    });

    atualizarStatus();
    window.setInterval(() => {
      atualizarStatus();
    }, 2000);
    window.setInterval(atualizarCronometro, 1000);
  </script>
</body>
</html>
)rawliteral";
