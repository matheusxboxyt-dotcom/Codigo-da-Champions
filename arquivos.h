#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#include "equipes.h"
#include "jogos.h"

void carregarDados(Time times[], int *quantidadeTimes,
                   Jogo jogos[], int *quantidadeJogos);
void salvarDados(const Time times[], int quantidadeTimes,
                 const Jogo jogos[], int quantidadeJogos);

#endif
