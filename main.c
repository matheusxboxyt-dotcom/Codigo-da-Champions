#include <stdio.h>
#include "equipes.h"
#include "jogos.h"
#include "arquivos.h"

int main(void) {
    Time times[MAX_TIMES];
    Jogo jogos[MAX_JOGOS];
    int quantidadeTimes = 0;
    int quantidadeJogos = 0;
    int opcao;

    carregarDados(times, &quantidadeTimes, jogos, &quantidadeJogos);
    recalcularEstatisticas(times, quantidadeTimes, jogos, quantidadeJogos);

    printf("===== CHAMPIONS LEAGUE =====\n");
    printf("%d time(s) e %d partida(s) carregados.\n",
           quantidadeTimes, quantidadeJogos);

    do {
        printf("\n========== MENU PRINCIPAL ==========\n");
        printf("1 - Cadastrar time\n");
        printf("2 - Listar times\n");
        printf("3 - Consultar time\n");
        printf("4 - Mostrar classificacao\n");
        printf("5 - Alterar time\n");
        printf("6 - Excluir time\n");
        printf("7 - Cadastrar partida\n");
        printf("8 - Listar partidas\n");
        printf("9 - Buscar partidas por time\n");
        printf("10 - Alterar partida\n");
        printf("11 - Excluir partida\n");
        printf("0 - Salvar e sair\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            int caractere;
            while ((caractere = getchar()) != '\n' && caractere != EOF) {}
            opcao = -1;
        }

        switch (opcao) {
            case 1:
                cadastrarTime(times, &quantidadeTimes);
                break;
            case 2:
                listarTimes(times, quantidadeTimes);
                break;
            case 3: {
                char nome[50];
                int pos;
                printf("Nome do time: ");
                scanf(" %49[^\n]", nome);
                pos = buscarTime(times, quantidadeTimes, nome);
                if (pos == -1) {
                    printf("Time nao encontrado.\n");
                } else {
                    printf("\nTime: %s\nVitorias: %d\nEmpates: %d\nDerrotas: %d\nPontos: %d\n",
                           times[pos].nome, times[pos].vitorias,
                           times[pos].empates, times[pos].derrotas,
                           times[pos].pontos);
                }
                break;
            }
            case 4:
                mostrarTabela(times, quantidadeTimes);
                break;
            case 5:
                alterarTime(times, quantidadeTimes, jogos, quantidadeJogos);
                break;
            case 6:
                excluirTime(times, &quantidadeTimes, jogos, quantidadeJogos);
                break;
            case 7:
                cadastrarJogo(times, quantidadeTimes, jogos, &quantidadeJogos);
                recalcularEstatisticas(times, quantidadeTimes, jogos, quantidadeJogos);
                break;
            case 8:
                listarJogos(jogos, quantidadeJogos);
                break;
            case 9:
                buscarJogo(jogos, quantidadeJogos);
                break;
            case 10:
                alterarJogo(times, quantidadeTimes, jogos, quantidadeJogos);
                break;
            case 11:
                excluirJogo(times, quantidadeTimes, jogos, &quantidadeJogos);
                break;
            case 0:
                salvarDados(times, quantidadeTimes, jogos, quantidadeJogos);
                printf("Dados salvos. Encerrando o sistema...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }

        /* Mantem os arquivos atualizados apos cada operacao. */
        if (opcao >= 1 && opcao <= 11)
            salvarDados(times, quantidadeTimes, jogos, quantidadeJogos);

    } while (opcao != 0);

    return 0;
}
