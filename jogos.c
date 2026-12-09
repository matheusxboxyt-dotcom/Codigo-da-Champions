#include <stdio.h>
#include <string.h>
#include "jogos.h"

static int encontrarTime(const Time times[], int quantidade, const char nome[]) {
    int i;
    for (i = 0; i < quantidade; i++)
        if (strcmp(times[i].nome, nome) == 0) return i;
    return -1;
}

void recalcularEstatisticas(Time times[], int quantidadeTimes,
                            const Jogo jogos[], int quantidadeJogos) {
    int i, casa, visitante;

    for (i = 0; i < quantidadeTimes; i++) {
        times[i].vitorias = 0;
        times[i].empates = 0;
        times[i].derrotas = 0;
        times[i].pontos = 0;
    }

    for (i = 0; i < quantidadeJogos; i++) {
        casa = encontrarTime(times, quantidadeTimes, jogos[i].timeCasa);
        visitante = encontrarTime(times, quantidadeTimes, jogos[i].timeVisitante);

        if (casa == -1 || visitante == -1) continue;

        if (jogos[i].golsCasa > jogos[i].golsVisitante) {
            times[casa].vitorias++;
            times[casa].pontos += 3;
            times[visitante].derrotas++;
        } else if (jogos[i].golsCasa < jogos[i].golsVisitante) {
            times[visitante].vitorias++;
            times[visitante].pontos += 3;
            times[casa].derrotas++;
        } else {
            times[casa].empates++;
            times[visitante].empates++;
            times[casa].pontos++;
            times[visitante].pontos++;
        }
    }
}

void cadastrarJogo(const Time times[], int quantidadeTimes,
                   Jogo jogos[], int *quantidadeJogos) {
    int casa, visitante;

    if (quantidadeTimes < 2) {
        printf("\nCadastre pelo menos dois times primeiro.\n");
        return;
    }
    if (*quantidadeJogos >= MAX_JOGOS) {
        printf("\nLimite de partidas atingido.\n");
        return;
    }

    printf("\n===== TIMES DISPONIVEIS =====\n");
    for (int i = 0; i < quantidadeTimes; i++)
        printf("%d - %s\n", i + 1, times[i].nome);

    printf("Numero do time da casa: ");
    scanf("%d", &casa);
    printf("Numero do time visitante: ");
    scanf("%d", &visitante);

    if (casa < 1 || casa > quantidadeTimes ||
        visitante < 1 || visitante > quantidadeTimes ||
        casa == visitante) {
        printf("Selecao invalida.\n");
        return;
    }

    strcpy(jogos[*quantidadeJogos].timeCasa, times[casa - 1].nome);
    strcpy(jogos[*quantidadeJogos].timeVisitante, times[visitante - 1].nome);

    printf("Gols de %s: ", times[casa - 1].nome);
    scanf("%d", &jogos[*quantidadeJogos].golsCasa);
    printf("Gols de %s: ", times[visitante - 1].nome);
    scanf("%d", &jogos[*quantidadeJogos].golsVisitante);

    if (jogos[*quantidadeJogos].golsCasa < 0 ||
        jogos[*quantidadeJogos].golsVisitante < 0) {
        printf("O numero de gols nao pode ser negativo. Partida cancelada.\n");
        return;
    }

    (*quantidadeJogos)++;
    printf("Partida cadastrada com sucesso!\n");
}

void listarJogos(const Jogo jogos[], int quantidadeJogos) {
    int i;

    if (quantidadeJogos == 0) {
        printf("\nNenhuma partida cadastrada.\n");
        return;
    }

    printf("\n========== PARTIDAS =========\n");
    for (i = 0; i < quantidadeJogos; i++) {
        printf("%d - %s %d x %d %s\n", i + 1,
               jogos[i].timeCasa, jogos[i].golsCasa,
               jogos[i].golsVisitante, jogos[i].timeVisitante);
    }
}

void buscarJogo(const Jogo jogos[], int quantidadeJogos) {
    char nome[50];
    int i, encontrou = 0;

    printf("\nDigite o nome de um dos times da partida: ");
    scanf(" %49[^\n]", nome);

    for (i = 0; i < quantidadeJogos; i++) {
        if (strcmp(jogos[i].timeCasa, nome) == 0 ||
            strcmp(jogos[i].timeVisitante, nome) == 0) {
            printf("%s %d x %d %s\n", jogos[i].timeCasa,
                   jogos[i].golsCasa, jogos[i].golsVisitante,
                   jogos[i].timeVisitante);
            encontrou = 1;
        }
    }

    if (!encontrou) printf("Nenhuma partida encontrada para esse time.\n");
}

void alterarJogo(Time times[], int quantidadeTimes,
                 Jogo jogos[], int quantidadeJogos) {
    int numero, casa, visitante, golsCasa, golsVisitante;

    listarJogos(jogos, quantidadeJogos);
    if (quantidadeJogos == 0) return;

    printf("Numero da partida que deseja alterar: ");
    scanf("%d", &numero);
    if (numero < 1 || numero > quantidadeJogos) {
        printf("Numero invalido.\n");
        return;
    }

    printf("\n===== TIMES DISPONIVEIS =====\n");
    for (int i = 0; i < quantidadeTimes; i++)
        printf("%d - %s\n", i + 1, times[i].nome);

    printf("Novo numero do time da casa: ");
    scanf("%d", &casa);
    printf("Novo numero do time visitante: ");
    scanf("%d", &visitante);

    if (casa < 1 || casa > quantidadeTimes ||
        visitante < 1 || visitante > quantidadeTimes || casa == visitante) {
        printf("Selecao invalida. Partida nao alterada.\n");
        return;
    }

    printf("Gols de %s: ", times[casa - 1].nome);
    scanf("%d", &golsCasa);
    printf("Gols de %s: ", times[visitante - 1].nome);
    scanf("%d", &golsVisitante);

    if (golsCasa < 0 || golsVisitante < 0) {
        printf("Gols nao podem ser negativos. Partida nao alterada.\n");
        return;
    }

    strcpy(jogos[numero - 1].timeCasa, times[casa - 1].nome);
    strcpy(jogos[numero - 1].timeVisitante, times[visitante - 1].nome);
    jogos[numero - 1].golsCasa = golsCasa;
    jogos[numero - 1].golsVisitante = golsVisitante;

    recalcularEstatisticas(times, quantidadeTimes, jogos, quantidadeJogos);
    printf("Partida alterada e classificacao atualizada!\n");
}

void excluirJogo(Time times[], int quantidadeTimes,
                 Jogo jogos[], int *quantidadeJogos) {
    int numero, i;

    listarJogos(jogos, *quantidadeJogos);
    if (*quantidadeJogos == 0) return;

    printf("Numero da partida que deseja excluir: ");
    scanf("%d", &numero);
    if (numero < 1 || numero > *quantidadeJogos) {
        printf("Numero invalido.\n");
        return;
    }

    for (i = numero - 1; i < *quantidadeJogos - 1; i++)
        jogos[i] = jogos[i + 1];

    (*quantidadeJogos)--;
    recalcularEstatisticas(times, quantidadeTimes, jogos, *quantidadeJogos);
    printf("Partida excluida e classificacao atualizada!\n");
}
