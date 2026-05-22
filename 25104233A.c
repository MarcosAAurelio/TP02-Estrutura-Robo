#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "caminhoA.h"

/**
 * Exibe o histórico de posições no formato: (x1, y1) -> (x2, y2) -> ...
 */
void ExibirHistorico(Posicao *P) {
    while (P != NULL) {
        printf("(%d, %d)", P->X, P->Y);
        if (P->Proximo != NULL) printf(" -> ");
        P = P->Proximo;
    }
    printf("\n");
}

int main() {
    printf("=== TESTE COM SEQUÊNCIA MAIÚSCULA (LLLLLLLNNNNN) ===\n\n");
    
    Caminho *C = InicializarCaminho("LLLLLLLNNNNN", 2, 2);
    if (C == NULL) {
        printf("Erro ao inicializar o caminho.\n");
        return 1;
    }

    // Teste 1: Posição Final
    printf("1. Posicao final esperada: (9, 7)\n");
    Posicao *Fim = DeterminarFim(C);
    if (Fim != NULL) {
        printf("   Posicao final obtida: (%d, %d)\n", Fim->X, Fim->Y);
    }
    printf("\n");

    // Teste 2: Histórico de Posições
    printf("2. Historico de posicoes esperado:\n");
    printf("   (2,2)->(3,2)->(4,2)->(5,2)->(6,2)->(7,2)->(8,2)->(9,2)->(9,3)->(9,4)->(9,5)->(9,6)->(9,7)\n");
    printf("   Historico obtido:\n   ");
    Posicao *Historico = HistoricoPosicoes(C);
    ExibirHistorico(Historico);
    printf("\n");

    // Teste 3: Distância Total
    printf("3. Distancia total esperada: 12\n");
    printf("   Distancia total obtida: %d\n\n", CalcularDistanciaTotal(C));

    // Teste 4: Distância Geométrica
    printf("4. Distancia geometrica esperada: ~8.60\n");
    double distGeom = CalcularDistanciaGeometrica(C);
    printf("   Distancia geometrica obtida: %.2f\n\n", distGeom);

    // Teste 5: Distância de Manhattan
    printf("5. Distancia de Manhattan esperada: 12\n");
    printf("   Distancia de Manhattan obtida: %d\n\n", CalcularDistanciaManhattan(C));

    // Teste 6: Contagem de Instruções (OTIMIZADO)
    printf("6. Quantidade de instrucoes esperada: 12\n");
    printf("   Quantidade de instrucoes obtida: %d\n\n", ContarInstrucoes(C));

    DestruirCaminho(C);

    printf("=== TESTE COM SEQUÊNCIA MINÚSCULA (lllnnnnnnssssss) ===\n");
    printf("(Validando normalização para maiúscula)\n\n");
    
    C = InicializarCaminho("lllnnnnnnssssss", 0, 0);
    if (C == NULL) {
        printf("Erro ao inicializar o caminho.\n");
        return 1;
    }

    printf("Sequencia: lllnnnnnnssssss (3 Oeste, 7 Norte, 6 Sul)\n");
    printf("Posicao inicial: (0, 0)\n");
    printf("Posicao final esperada: (-3, 1) [x: 0-3=-3, y: 0+7-6=1]\n");
    
    Fim = DeterminarFim(C);
    if (Fim != NULL) {
        printf("Posicao final obtida: (%d, %d)\n", Fim->X, Fim->Y);
    }
    
    printf("Historico: ");
    Historico = HistoricoPosicoes(C);
    ExibirHistorico(Historico);
    
    printf("Distancia total: %d\n", CalcularDistanciaTotal(C));
    printf("Distancia geometrica: %.2f\n", CalcularDistanciaGeometrica(C));
    printf("Distancia Manhattan: %d\n", CalcularDistanciaManhattan(C));
    printf("Total de instrucoes: %d\n\n", ContarInstrucoes(C));

    DestruirCaminho(C);

    printf("=== TESTE COM SEQUÊNCIA INVÁLIDA ===\n");
    Caminho *C_invalido = InicializarCaminho("LLLXNNN", 0, 0);
    if (C_invalido == NULL) {
        printf("Corretamente rejeitada sequencia com caractere invalido 'X'\n\n");
    }

    printf("=== TESTE COM NULL ===\n");
    printf("CalcularDistanciaGeometrica(NULL) retorna: %.2f (esperado: nan)\n", 
           CalcularDistanciaGeometrica(NULL));
    printf("CalcularDistanciaTotal(NULL) retorna: %d (esperado: -1)\n", 
           CalcularDistanciaTotal(NULL));

    printf("\n=== TODOS OS TESTES COMPLETADOS ===\n");
    return 0;
}
