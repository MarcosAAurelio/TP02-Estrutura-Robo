#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "caminho.h"

static Posicao *criar_posicao(int x, int y) {
    Posicao *p = malloc(sizeof(Posicao));
    if (p == NULL) return NULL;
    p->X = x;
    p->Y = y;
    p->Proximo = NULL;
    return p;
}

static Comando *criar_comando(char direcao) {
    Comando *cmd = malloc(sizeof(Comando));
    if (cmd == NULL) return NULL;
    cmd->Direcao = direcao;
    cmd->Proximo = NULL;
    return cmd;
}

Caminho *InicializarCaminho(const char *Sequencia, int xInicial, int yInicial) {
    if (Sequencia == NULL) return NULL;

    Caminho *C = malloc(sizeof(Caminho));
    if (C == NULL) return NULL;

    Posicao *inicio = criar_posicao(xInicial, yInicial);
    if (inicio == NULL) {
        free(C);
        return NULL;
    }

    C->Inicio = inicio;
    C->Fim = inicio;
    C->Historico = inicio;
    C->Instrucoes = NULL;
    C->N = 0;

    Comando *ultimo_comando = NULL;
    int x = xInicial;
    int y = yInicial;

    for (size_t i = 0; Sequencia[i] != '\0'; ++i) {
        char direcao = Sequencia[i];

        if (direcao != 'N' && direcao != 'S' && direcao != 'L' && direcao != 'O') {
            DestruirCaminho(C);
            return NULL;
        }

        if (direcao == 'N') {
            y += 1;
        } else if (direcao == 'S') {
            y -= 1;
        } else if (direcao == 'L') {
            x += 1;
        } else if (direcao == 'O') {
            x -= 1;
        }

        Comando *cmd = criar_comando(direcao);
        if (cmd == NULL) {
            DestruirCaminho(C);
            return NULL;
        }

        if (ultimo_comando == NULL) {
            C->Instrucoes = cmd;
        } else {
            ultimo_comando->Proximo = cmd;
        }
        ultimo_comando = cmd;

        Posicao *nova_pos = criar_posicao(x, y);
        if (nova_pos == NULL) {
            DestruirCaminho(C);
            return NULL;
        }

        C->Fim->Proximo = nova_pos;
        C->Fim = nova_pos;
        C->N += 1;
    }

    return C;
}

void DestruirCaminho(Caminho *C) {
    if (C == NULL) return;

    Comando *cmd = C->Instrucoes;
    while (cmd != NULL) {
        Comando *prox = cmd->Proximo;
        free(cmd);
        cmd = prox;
    }

    Posicao *pos = C->Historico;
    while (pos != NULL) {
        Posicao *prox = pos->Proximo;
        free(pos);
        pos = prox;
    }

    free(C);
}

Posicao *DeterminarFim(Caminho *C) {
    if (C == NULL) return NULL;
    return C->Fim;
}

Posicao *HistoricoPosicoes(Caminho *C) {
    if (C == NULL) return NULL;
    return C->Historico;
}

int CalcularDistanciaTotal(Caminho *C) {
    if (C == NULL) return -1;
    return C->N;
}

double CalcularDistanciaGeometrica(Caminho *C) {
    if (C == NULL || C->Inicio == NULL || C->Fim == NULL) return -1.0;
    double dx = (double)(C->Fim->X - C->Inicio->X);
    double dy = (double)(C->Fim->Y - C->Inicio->Y);
    return sqrt(dx * dx + dy * dy);
}

int CalcularDistanciaManhattan(Caminho *C) {
    if (C == NULL || C->Inicio == NULL || C->Fim == NULL) return -1;
    int dx = C->Fim->X - C->Inicio->X;
    if (dx < 0) dx = -dx;
    int dy = C->Fim->Y - C->Inicio->Y;
    if (dy < 0) dy = -dy;
    return dx + dy;
}

int ContarInstrucoes(Caminho *C) {
    if (C == NULL) return -1;
    int count = 0;
    Comando *atual = C->Instrucoes;
    while (atual != NULL) {
        count++;
        atual = atual->Proximo;
    }
    return count;
}
