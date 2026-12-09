#ifndef JOGOS_H
#define JOGOS_H

#include "equipes.h"

void cadastrarJogo(const Time times[], int quantidadeTimes,
                   Jogo jogos[], int *quantidadeJogos);
void listarJogos(const Jogo jogos[], int quantidadeJogos);
void buscarJogo(const Jogo jogos[], int quantidadeJogos);
void alterarJogo(Time times[], int quantidadeTimes,
                 Jogo jogos[], int quantidadeJogos);
void excluirJogo(Time times[], int quantidadeTimes,
                 Jogo jogos[], int *quantidadeJogos);
void recalcularEstatisticas(Time times[], int quantidadeTimes,
                            const Jogo jogos[], int quantidadeJogos);

#endif
