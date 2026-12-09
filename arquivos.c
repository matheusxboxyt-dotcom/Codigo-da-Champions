#include <stdio.h>
#include <string.h>
#include "arquivos.h"

void carregarDados(Time times[], int *quantidadeTimes,
                   Jogo jogos[], int *quantidadeJogos) {
    FILE *arquivo;
    char linha[200];

    *quantidadeTimes = 0;
    *quantidadeJogos = 0;

    arquivo = fopen("times.txt", "r");
    if (arquivo != NULL) {
        while (fgets(linha, sizeof(linha), arquivo) != NULL &&
               *quantidadeTimes < MAX_TIMES) {
            Time t;
            if (sscanf(linha, "%49[^|]|%d|%d|%d|%d",
                       t.nome, &t.vitorias, &t.empates,
                       &t.derrotas, &t.pontos) == 5) {
                times[*quantidadeTimes] = t;
                (*quantidadeTimes)++;
            }
        }
        fclose(arquivo);
    }

    arquivo = fopen("jogos.txt", "r");
    if (arquivo != NULL) {
        while (fgets(linha, sizeof(linha), arquivo) != NULL &&
               *quantidadeJogos < MAX_JOGOS) {
            Jogo j;
            if (sscanf(linha, "%49[^|]|%49[^|]|%d|%d",
                       j.timeCasa, j.timeVisitante,
                       &j.golsCasa, &j.golsVisitante) == 4) {
                jogos[*quantidadeJogos] = j;
                (*quantidadeJogos)++;
            }
        }
        fclose(arquivo);
    }
}

void salvarDados(const Time times[], int quantidadeTimes,
                 const Jogo jogos[], int quantidadeJogos) {
    FILE *arquivo;
    int i;

    arquivo = fopen("times.txt", "w");
    if (arquivo == NULL) {
        printf("Erro ao salvar times.txt!\n");
        return;
    }

    for (i = 0; i < quantidadeTimes; i++) {
        fprintf(arquivo, "%s|%d|%d|%d|%d\n",
                times[i].nome, times[i].vitorias, times[i].empates,
                times[i].derrotas, times[i].pontos);
    }
    fclose(arquivo);

    arquivo = fopen("jogos.txt", "w");
    if (arquivo == NULL) {
        printf("Erro ao salvar jogos.txt!\n");
        return;
    }

    for (i = 0; i < quantidadeJogos; i++) {
        fprintf(arquivo, "%s|%s|%d|%d\n",
                jogos[i].timeCasa, jogos[i].timeVisitante,
                jogos[i].golsCasa, jogos[i].golsVisitante);
    }
    fclose(arquivo);
}
