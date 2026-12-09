#include <stdio.h>
#include <string.h>
#include "equipes.h"
#include "jogos.h"

int buscarTime(Time times[], int quantidade, const char nome[]) {
    int i;
    for (i = 0; i < quantidade; i++) {
        if (strcmp(times[i].nome, nome) == 0) return i;
    }
    return -1;
}

void cadastrarTime(Time times[], int *quantidade) {
    Time novo;

    if (*quantidade >= MAX_TIMES) {
        printf("\nLimite de times atingido!\n");
        return;
    }

    printf("\nNome do time: ");
    scanf(" %49[^\n]", novo.nome);

    if (buscarTime(times, *quantidade, novo.nome) != -1) {
        printf("Ja existe um time com esse nome.\n");
        return;
    }

    novo.vitorias = 0;
    novo.empates = 0;
    novo.derrotas = 0;
    novo.pontos = 0;

    times[*quantidade] = novo;
    (*quantidade)++;
    printf("Time cadastrado com sucesso!\n");
}

void listarTimes(const Time times[], int quantidade) {
    int i;

    if (quantidade == 0) {
        printf("\nNenhum time cadastrado.\n");
        return;
    }

    printf("\n===== TIMES CADASTRADOS =====\n");
    for (i = 0; i < quantidade; i++) {
        printf("%d - %s\n", i + 1, times[i].nome);
    }
}

void mostrarTabela(Time times[], int quantidade) {
    int i, j;
    Time auxiliar;

    if (quantidade == 0) {
        printf("\nNao existem times para exibir.\n");
        return;
    }

    /* Ordena por pontos, vitorias e saldo de resultados (vitorias). */
    for (i = 0; i < quantidade - 1; i++) {
        for (j = i + 1; j < quantidade; j++) {
            if (times[j].pontos > times[i].pontos ||
                (times[j].pontos == times[i].pontos &&
                 times[j].vitorias > times[i].vitorias)) {
                auxiliar = times[i];
                times[i] = times[j];
                times[j] = auxiliar;
            }
        }
    }

    printf("\n========== CLASSIFICACAO =========\n");
    printf("%-4s %-25s %4s %4s %4s %5s\n",
           "Pos.", "Time", "V", "E", "D", "Pts");
    for (i = 0; i < quantidade; i++) {
        printf("%-4d %-25s %4d %4d %4d %5d\n",
               i + 1, times[i].nome, times[i].vitorias,
               times[i].empates, times[i].derrotas, times[i].pontos);
    }
}

void alterarTime(Time times[], int quantidade, Jogo jogos[], int quantidadeJogos) {
    char nome[50], novoNome[50];
    int pos, i;

    printf("\nNome do time que deseja alterar: ");
    scanf(" %49[^\n]", nome);

    pos = buscarTime(times, quantidade, nome);
    if (pos == -1) {
        printf("Time nao encontrado.\n");
        return;
    }

    printf("Novo nome do time: ");
    scanf(" %49[^\n]", novoNome);

    if (buscarTime(times, quantidade, novoNome) != -1) {
        printf("Ja existe outro time com esse nome.\n");
        return;
    }

    /* Atualiza tambem o nome nas partidas ja registradas. */
    for (i = 0; i < quantidadeJogos; i++) {
        if (strcmp(jogos[i].timeCasa, times[pos].nome) == 0)
            strcpy(jogos[i].timeCasa, novoNome);
        if (strcmp(jogos[i].timeVisitante, times[pos].nome) == 0)
            strcpy(jogos[i].timeVisitante, novoNome);
    }

    strcpy(times[pos].nome, novoNome);
    printf("Time alterado com sucesso!\n");
}

void excluirTime(Time times[], int *quantidade,
                 const Jogo jogos[], int quantidadeJogos) {
    char nome[50];
    int pos, i, j;

    printf("\nNome do time que deseja excluir: ");
    scanf(" %49[^\n]", nome);

    pos = buscarTime(times, *quantidade, nome);
    if (pos == -1) {
        printf("Time nao encontrado.\n");
        return;
    }

    for (i = 0; i < quantidadeJogos; i++) {
        if (strcmp(jogos[i].timeCasa, nome) == 0 ||
            strcmp(jogos[i].timeVisitante, nome) == 0) {
            printf("Nao e possivel excluir: o time possui partidas cadastradas.\n");
            printf("Exclua primeiro as partidas relacionadas a ele.\n");
            return;
        }
    }

    for (j = pos; j < *quantidade - 1; j++)
        times[j] = times[j + 1];

    (*quantidade)--;
    printf("Time excluido com sucesso!\n");
}
