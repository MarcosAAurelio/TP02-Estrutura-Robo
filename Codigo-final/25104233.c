#include "caminho.h"
#include <stdlib.h>
#include <math.h>

static Comando *CriarComando(char direcao) {
    Comando *cmd = (Comando *)malloc(sizeof(Comando));
    if (cmd == NULL) return NULL;
    cmd->Direcao = direcao;
    cmd->Proximo = NULL;
    return cmd;
}

static Posicao *CriarPosicao(int x, int y) {
    Posicao *p = (Posicao *)malloc(sizeof(Posicao));
    if (p == NULL) return NULL;
    p->X = x;
    p->Y = y;
    p->Proximo = NULL;
    return p;
}

static void LiberarComandos(Comando *cmd) {
    while (cmd != NULL) {
        Comando *temp = cmd;
        cmd = cmd->Proximo;
        free(temp);
    }
}

static void LiberarPosicoes(Posicao *p) {
    while (p != NULL) {
        Posicao *temp = p;
        p = p->Proximo;
        free(temp);
    }
}

Caminho *InicializarCaminho(const char *Sequencia, int xInicial, int yInicial) {
    if (Sequencia == NULL) return NULL;
    
    Caminho *C = (Caminho *)malloc(sizeof(Caminho));
    if (C == NULL) return NULL;
    
    C->Inicio = NULL;
    C->Fim = NULL;
    C->Historico = NULL;
    C->Instrucoes = NULL;
    C->N = 0;
    
    Comando *ultimoCmd = NULL;
    for (int i = 0; Sequencia[i] != '\0'; i++) {
        char d = Sequencia[i];
        if (d != 'N' && d != 'S' && d != 'L' && d != 'O') {
            LiberarComandos(C->Instrucoes);
            free(C);
            return NULL;
        }
        
        Comando *cmd = CriarComando(d);
        if (cmd == NULL) {
            LiberarComandos(C->Instrucoes);
            free(C);
            return NULL;
        }
        
        if (C->Instrucoes == NULL) {
            C->Instrucoes = cmd;
        } else {
            ultimoCmd->Proximo = cmd;
        }
        ultimoCmd = cmd;
        C->N++;
    }
    
    int x = xInicial, y = yInicial;
    Posicao *posInicial = CriarPosicao(x, y);
    if (posInicial == NULL) {
        LiberarComandos(C->Instrucoes);
        free(C);
        return NULL;
    }
    
    C->Historico = posInicial;
    C->Inicio = posInicial;
    Posicao *ultimaPos = posInicial;
    
    Comando *cmdAtual = C->Instrucoes;
    while (cmdAtual != NULL) {
        switch (cmdAtual->Direcao) {
            case 'N': y++; break;
            case 'S': y--; break;
            case 'L': x++; break;
            case 'O': x--; break;
        }
        
        Posicao *novaPos = CriarPosicao(x, y);
        if (novaPos == NULL) {
            LiberarPosicoes(C->Historico);
            LiberarComandos(C->Instrucoes);
            free(C);
            return NULL;
        }
        
        ultimaPos->Proximo = novaPos;
        ultimaPos = novaPos;
        cmdAtual = cmdAtual->Proximo;
    }
    
    C->Fim = ultimaPos;
    return C;
}

void DestruirCaminho(Caminho *C) {
    if (C == NULL) return;
    LiberarPosicoes(C->Historico);
    LiberarComandos(C->Instrucoes);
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
    int dx = C->Inicio->X - C->Fim->X;
    int dy = C->Inicio->Y - C->Fim->Y;
    return sqrt((double)(dx * dx + dy * dy));
}

int CalcularDistanciaManhattan(Caminho *C) {
    if (C == NULL || C->Inicio == NULL || C->Fim == NULL) return -1;
    int dx = C->Inicio->X - C->Fim->X;
    int dy = C->Inicio->Y - C->Fim->Y;
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    return dx + dy;
}

int ContarInstrucoes(Caminho *C) {
    if (C == NULL) return -1;
    return C->N;
}
