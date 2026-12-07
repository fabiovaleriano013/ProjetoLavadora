#pragma once
#include "../buttons/Buttons.h"

void monitoramentoIniciar();
void monitoramentoRegistrarAcionamento(BotaoId id);
void monitoramentoAtualizar();
bool monitoramentoAtivo();
unsigned long monitoramentoSegundos();
const char* monitoramentoUltimaFuncao();
bool verificarFimLavagem();
