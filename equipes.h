#ifndef EQUIPES_H
#define EQUIPES_H

#define MAX_TIMES 50
#define MAX_JOGOS 200

typedef struct {
    char nome[50];
    int vitorias;
    int empates;
    int derrotas;
    int pontos;
} Time;

typedef struct Jogo {
    char timeCasa[50];
    char timeVisitante[50];
    int golsCasa;
    int golsVisitante;
} Jogo;

int buscarTime(Time times[], int quantidade, const char nome[]);
void cadastrarTime(Time times[], int *quantidade);
void listarTimes(const Time times[], int quantidade);
void mostrarTabela(Time times[], int quantidade);
void alterarTime(Time times[], int quantidade, Jogo jogos[], int quantidadeJogos);
void excluirTime(Time times[], int *quantidade, const Jogo jogos[], int quantidadeJogos);

#endif
