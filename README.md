# TP02 — Trajetória de um Robô

Disciplina de Estrutura de Dados — UCB, 3º Semestre
Marcos Aurélio Moreira Costa Rabêlo | Registro acadêmico: UC25104233

---

## O que é isso?

Um simulador de trajetória de robô em plano cartesiano, feito em C puro. O robô recebe uma sequência de comandos (`N`, `S`, `L`, `O`) e o programa calcula tudo: onde ele termina, por onde passou, qual a distância percorrida e qual teria sido o caminho mais curto.

Toda a lógica usa **listas encadeadas** com alocação dinâmica — sem arrays, sem atalhos.

---

## Arquivos

```
.
├── caminho.h     # Interface (structs + protótipos)
├── caminho.c     # Implementação das funções
├── 25104233.c    # Programa principal (main)
└── README.md
```

---

## Como compilar

```bash
gcc caminho.c 25104233.c -o robo.exe
```

---

## Comandos do robô

| Comando | Efeito |
|---------|--------|
| `N` | sobe um passo (`y + 1`) |
| `S` | desce um passo (`y - 1`) |
| `L` | vai pra direita (`x + 1`) |
| `O` | vai pra esquerda (`x - 1`) |

Qualquer outro caractere na sequência faz o programa abortar e retornar `NULL`.

---

## Funções

**`InicializarCaminho(sequencia, x, y)`**  
Ponto de entrada do sistema. Lê a string de comandos, constrói as duas listas encadeadas (posições e instruções) e preenche todos os campos do `Caminho`. Se encontrar um comando inválido, libera tudo e retorna `NULL`.

**`DestruirCaminho(C)`**  
Libera toda a memória: lista de comandos, lista de posições e o próprio `Caminho`. Não sobra nada.

**`DeterminarFim(C)`**  
Retorna um ponteiro para a última posição visitada.

**`HistoricoPosicoes(C)`**  
Retorna o início da lista de posições, na ordem em que foram visitadas.

**`CalcularDistanciaTotal(C)`**  
Total de passos dados. Cada comando = 1 unidade.

**`CalcularDistanciaGeometrica(C)`**  
Distância em linha reta entre início e fim: $d = \sqrt{(\Delta x)^2 + (\Delta y)^2}$

**`CalcularDistanciaManhattan(C)`**  
Menor número de passos possível para ir do início ao fim: $d = |\Delta x| + |\Delta y|$

**`ContarInstrucoes(C)`**  
Percorre a lista de comandos e conta os nós.

---

## Saída esperada

Com a sequência `"LLLLLLLNNNNN"` partindo de `(2, 2)`:

```
Posicao final: (9, 7)
Historico de posicoes:
(2, 2) -> (3, 2) -> (4, 2) -> (5, 2) -> (6, 2) -> (7, 2) -> (8, 2) -> (9, 2) -> (9, 3) -> (9, 4) -> (9, 5) -> (9, 6) -> (9, 7)
Distancia total percorrida: 12
Distancia geometrica: 8.60
Distancia de Manhattan: 12
Quantidade de instrucoes: 12
```

---

## Tratamento de erros

Qualquer função que receba um ponteiro inválido ou encontre inconsistência retorna:
- `NULL` para funções que retornam ponteiro
- `-1` para `int`
- `-1.0` para `double`
