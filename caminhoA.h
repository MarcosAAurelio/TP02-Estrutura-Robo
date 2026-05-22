#ifndef CAMINHO_A_H
#define CAMINHO_A_H

/**
 * Comando: representa uma instrução de movimento
 * - Direcao: 'N' (Norte), 'S' (Sul), 'L' (Leste), 'O' (Oeste)
 * - Proximo: ponteiro para o próximo comando na sequência
 */
typedef struct Comando {
    char Direcao;
    struct Comando *Proximo;
} Comando;

/**
 * Posicao: representa uma coordenada (X, Y) ocupada pelo robô
 * - X: abscissa (coordenada horizontal)
 * - Y: ordenada (coordenada vertical)
 * - Proximo: ponteiro para a próxima posição no histórico
 */
typedef struct Posicao {
    int X;
    int Y;
    struct Posicao *Proximo;
} Posicao;

/**
 * Caminho: representa o percurso completo do robô
 * - Inicio: primeira posição (ponto de partida)
 * - Fim: última posição alcançada
 * - Historico: lista encadeada de todas as posições visitadas
 * - Instrucoes: lista encadeada de todos os comandos executados
 * - N: quantidade total de movimentos/passos executados
 */
typedef struct Caminho {
    Posicao *Inicio;
    Posicao *Fim;
    Posicao *Historico;
    Comando *Instrucoes;
    int N;
} Caminho;

/**
 * Inicializa um caminho a partir de uma sequência de comandos
 * Parâmetros:
 *   - Sequencia: string contendo 'N', 'S', 'L', 'O' (maiúsculas ou minúsculas)
 *   - xInicial, yInicial: coordenadas de partida
 * Retorna: ponteiro para o Caminho criado, ou NULL em caso de erro
 */
Caminho *InicializarCaminho(const char *Sequencia, int xInicial, int yInicial);

/**
 * Libera toda a memória alocada para o caminho
 */
void DestruirCaminho(Caminho *C);

/**
 * Retorna um ponteiro para a última posição do caminho (INTERNO - invalida após DestruirCaminho)
 */
Posicao *DeterminarFim(Caminho *C);

/**
 * Retorna um ponteiro para o histórico de posições (INTERNO - invalida após DestruirCaminho)
 */
Posicao *HistoricoPosicoes(Caminho *C);

/**
 * Calcula a distância total (número de passos/movimentos)
 * Retorna: número de movimentos, ou -1 em caso de erro
 */
int CalcularDistanciaTotal(Caminho *C);

/**
 * Calcula a distância euclidiana (em linha reta) entre início e fim
 * Retorna: distância geométrica, ou NaN em caso de erro
 */
double CalcularDistanciaGeometrica(Caminho *C);

/**
 * Calcula a distância de Manhattan entre início e fim
 * Retorna: distância de Manhattan, ou -1 em caso de erro
 */
int CalcularDistanciaManhattan(Caminho *C);

/**
 * Conta o número total de instruções/comandos
 * Retorna: quantidade de instruções, ou -1 em caso de erro
 */
int ContarInstrucoes(Caminho *C);

#endif
