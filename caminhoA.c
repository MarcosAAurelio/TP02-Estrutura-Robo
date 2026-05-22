#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "caminhoA.h"

/**
 * Cria um nó de Posição
 * Retorna: ponteiro para a nova posição, ou NULL se falhar
 */
static Posicao *criar_posicao(int x, int y) {
    Posicao *p = malloc(sizeof(Posicao));
    if (p == NULL) return NULL;
    p->X = x;
    p->Y = y;
    p->Proximo = NULL;
    return p;
}

/**
 * Cria um nó de Comando
 * Retorna: ponteiro para o novo comando, ou NULL se falhar
 */
static Comando *criar_comando(char direcao) {
    Comando *cmd = malloc(sizeof(Comando));
    if (cmd == NULL) return NULL;
    cmd->Direcao = direcao;
    cmd->Proximo = NULL;
    return cmd;
}

/**
 * Aplica o movimento e retorna as novas coordenadas
 * Parâmetro direcao já deve estar validada (N, S, L, O)
 */
static void aplicar_movimento(char direcao, int *x, int *y) {
    switch (direcao) {
        case 'N': (*y)++; break;  // Norte: y aumenta
        case 'S': (*y)--; break;  // Sul: y diminui
        case 'L': (*x)++; break;  // Leste: x aumenta
        case 'O': (*x)--; break;  // Oeste: x diminui
    }
}

/**
 * Verifica se a direção é válida
 */
static int eh_direcao_valida(char direcao) {
    return direcao == 'N' || direcao == 'S' || direcao == 'L' || direcao == 'O';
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

    // Processa cada caractere da sequência
    for (size_t i = 0; Sequencia[i] != '\0'; ++i) {
        // Normaliza para maiúscula (aceita tanto maiúscula quanto minúscula)
        char direcao = toupper((unsigned char)Sequencia[i]);

        // Valida se é uma direção válida
        if (!eh_direcao_valida(direcao)) {
            DestruirCaminho(C);
            return NULL;
        }

        // Aplica o movimento de forma mais limpa
        aplicar_movimento(direcao, &x, &y);

        // Cria o comando
        Comando *cmd = criar_comando(direcao);
        if (cmd == NULL) {
            DestruirCaminho(C);
            return NULL;
        }

        // Encadeia o comando na lista de instruções
        if (ultimo_comando == NULL) {
            C->Instrucoes = cmd;
        } else {
            ultimo_comando->Proximo = cmd;
        }
        ultimo_comando = cmd;

        // Cria a nova posição
        Posicao *nova_pos = criar_posicao(x, y);
        if (nova_pos == NULL) {
            DestruirCaminho(C);
            return NULL;
        }

        // Encadeia na lista de histórico
        C->Fim->Proximo = nova_pos;
        C->Fim = nova_pos;
        C->N++;
    }

    return C;
}

void DestruirCaminho(Caminho *C) {
    if (C == NULL) return;

    // Libera lista de comandos
    Comando *cmd = C->Instrucoes;
    while (cmd != NULL) {
        Comando *prox = cmd->Proximo;
        free(cmd);
        cmd = prox;
    }

    // Libera lista de posições
    Posicao *pos = C->Historico;
    while (pos != NULL) {
        Posicao *prox = pos->Proximo;
        free(pos);
        pos = prox;
    }

    // Libera a estrutura principal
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
    if (C == NULL || C->Inicio == NULL || C->Fim == NULL) {
        return NAN;  // Retorna Not-a-Number em caso de erro
    }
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
    // OTIMIZAÇÃO: retorna diretamente C->N em vez de iterar
    // O valor N já é mantido durante a construção do caminho
    return C->N;
}
