#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> // Para srand() e geracao de pecas

// --- Constantes ---
#define CAPACIDADE_FILA 5  // Limite fixo de peças futuras na fila
#define CAPACIDADE_PILHA 3 // Limite fixo de peças reservadas na pilha

// --- Estrutura de Dados da Peça ---
typedef struct {
    char tipo;      // Tipo da peça ('I', 'O', 'T', 'L', etc.)
    int id;         // Identificador único da peça
} Peca;

// --- ESTRUTURA GLOBAL DA FILA (Circular) ---
Peca fila[CAPACIDADE_FILA];
int frente = -1;       // Índice do elemento da frente (dequeue)
int tras = -1;         // Índice do elemento de trás (enqueue)

// --- ESTRUTURA GLOBAL DA PILHA (Linear) ---
Peca pilha[CAPACIDADE_PILHA];
int topo = -1; // Índice do topo da pilha

// --- Contador Global de IDs ---
int idContador = 0; // Garante que cada peça tenha um ID único

// --- PROTÓTIPOS DE FUNÇÕES ---
void limparBuffer();
Peca gerarPeca();
void exibirFila();
void exibirPilha();
void exibirEstado();

// Funções de Gerenciamento da Fila
int estaVaziaFila();
int estaCheiaFila();
void enqueue();
Peca dequeue();

// Funções de Gerenciamento da Pilha
int estaVaziaPilha();
int estaCheiaPilha();
void push(Peca novaPeca);
Peca pop();

// Funções de Ação do Jogo
void inicializarJogo();
void jogarPeca();
void reservarPeca();
void usarPecaReservada();

// --- FUNÇÃO PRINCIPAL ---
int main() {
    int opcao;
    srand(time(NULL)); // Inicializa o gerador de números aleatórios

    printf("🧱 Simulador de Gerenciamento de Pecas - Tetris Stack 🧱\n");
    
    // Inicializa ambas as estruturas com seu estado base
    inicializarJogo();
    exibirEstado();

    do {
        printf("\n--- Opcoes de Acao ---\n");
        printf("Codigo | Acao\n");
        printf("---------------------------\n");
        printf(" 1     | Jogar peca (Remove da Fila)\n");
        printf(" 2     | Reservar peca (Fila para Pilha)\n");
        printf(" 3     | Usar peca reservada (Remove da Pilha)\n");
        printf(" 0     | Sair\n");
        printf("---------------------------\n");
        printf("Escolha uma acao: ");
        
        if (scanf("%d", &opcao) != 1) {
            opcao = -1; 
            limparBuffer();
            printf("⚠️ Entrada invalida. Tente novamente.\n");
            continue;
        }
        limparBuffer();

        switch (opcao) {
            case 1:
                jogarPeca();
                break;
            case 2:
                reservarPeca();
                break;
            case 3:
                usarPecaReservada();
                break;
            case 0:
                printf("\nEncerrando o Tetris Stack. Game Over!\n");
                break;
            default:
                printf("Opcao nao reconhecida.\n");
        }
        
        if (opcao != 0) {
            exibirEstado();
        }

    } while (opcao != 0);

    return 0;
}

// ====================================================================
// === FUNÇÕES DE INFRAESTRUTURA E AUXILIARES ===
// ====================================================================

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/**
 * @brief Gera uma nova peça com um tipo aleatório e um ID único.
 * @return A nova struct Peca gerada.
 */
Peca gerarPeca() {
    Peca nova;
    // Tipos clássicos de Tetris: I, O, T, L, J, S, Z
    char tipos[] = {'I', 'O', 'T', 'L', 'J', 'S', 'Z'}; 
    int numTipos = sizeof(tipos) / sizeof(tipos[0]);
    
    // Atribui um tipo aleatório
    nova.tipo = tipos[rand() % numTipos];
    
    // Atribui um ID único e incrementa o contador global
    nova.id = idContador++;
    
    return nova;
}

/**
 * @brief Inicializa a Fila com CAPACIDADE_FILA peças.
 */
void inicializarJogo() {
    printf("\n--- Inicializando Jogo ---\n");
    // Preenche a fila completamente
    for (int i = 0; i < CAPACIDADE_FILA; i++) {
        Peca nova = gerarPeca();
        if (frente == -1) frente = 0;
        tras = (tras + 1) % CAPACIDADE_FILA; 
        fila[tras] = nova;
    }
    printf("Fila de pecas futuras inicializada com %d pecas.\n", CAPACIDADE_FILA);
    printf("Pilha de reserva inicializada vazia (capacidade: %d).\n", CAPACIDADE_PILHA);
}

// ====================================================================
// === FUNÇÕES DE FILA CIRCULAR (FIFO) ===
// ====================================================================

int estaVaziaFila() {
    return frente == -1;
}

int estaCheiaFila() {
    // Fila cheia quando o próximo índice de 'tras' é igual a 'frente'
    return (tras + 1) % CAPACIDADE_FILA == frente;
}

/**
 * @brief Insere uma nova peça no final da fila (enqueue).
 */
void enqueue() {
    if (estaCheiaFila()) {
        printf(" [ENQUEUE] 🚨 Fila Cheia! Nova peca descartada. 🚨\n");
        return;
    }

    Peca novaPeca = gerarPeca();

    if (estaVaziaFila()) {
        frente = 0;
    }
    
    // Lógica Circular: avança 'tras'
    tras = (tras + 1) % CAPACIDADE_FILA; 
    fila[tras] = novaPeca;
    
    printf(" [ENQUEUE] ✅ Peça [%c %d] gerada e adicionada ao final da Fila.\n", novaPeca.tipo, novaPeca.id);
}

/**
 * @brief Remove a peça da frente da fila (dequeue).
 * @return A peça removida.
 */
Peca dequeue() {
    Peca pecaRemovida = {' ', -1}; // Peça default para erro

    if (estaVaziaFila()) {
        printf(" [DEQUEUE] ⚠️ Fila Vazia! Nao ha pecas para remover. ⚠️\n");
        return pecaRemovida;
    }

    pecaRemovida = fila[frente];
    
    if (frente == tras) {
        // A fila fica vazia
        frente = -1;
        tras = -1;
    } else {
        // Lógica Circular: avança 'frente'
        frente = (frente + 1) % CAPACIDADE_FILA; 
    }

    return pecaRemovida;
}

// ====================================================================
// === FUNÇÕES DE PILHA LINEAR (LIFO) ===
// ====================================================================

int estaVaziaPilha() {
    return topo == -1;
}

int estaCheiaPilha() {
    return topo == CAPACIDADE_PILHA - 1;
}

/**
 * @brief Adiciona uma peça no topo da pilha (push).
 * @param novaPeca A peça a ser adicionada.
 */
void push(Peca novaPeca) {
    if (estaCheiaPilha()) {
        printf(" [PUSH] 🚨 Pilha Cheia! Impossivel reservar mais pecas. 🚨\n");
        return;
    }

    topo++;
    pilha[topo] = novaPeca;
    printf(" [PUSH] ✅ Peça [%c %d] adicionada ao topo da Pilha de Reserva.\n", novaPeca.tipo, novaPeca.id);
}

/**
 * @brief Remove e retorna a peça do topo da pilha (pop).
 * @return A peça removida.
 */
Peca pop() {
    Peca pecaRemovida = {' ', -1}; // Peça default para erro

    if (estaVaziaPilha()) {
        printf(" [POP] ⚠️ Pilha Vazia! Nao ha pecas reservadas para usar. ⚠️\n");
        return pecaRemovida;
    }

    pecaRemovida = pilha[topo];
    topo--;
    
    return pecaRemovida;
}

// ====================================================================
// === FUNÇÕES DE AÇÃO DO JOGO ===
// ====================================================================

/**
 * @brief Remove a peça da frente da fila (dequeue) e insere uma nova (enqueue).
 */
void jogarPeca() {
    Peca pecaJogada = dequeue();
    if (pecaJogada.id != -1) {
        printf("\n---> ACAO 1: JOGAR PECA\n");
        printf("🕹️ Peça [%c %d] da Fila foi JOGADA. Slot liberado.\n", pecaJogada.tipo, pecaJogada.id);
        
        // Regra do jogo: A cada ação, uma nova peça é gerada para manter a fila cheia.
        enqueue(); 
    }
}

/**
 * @brief Move a peça da frente da fila para a pilha (dequeue + push) e insere uma nova na fila.
 */
void reservarPeca() {
    printf("\n---> ACAO 2: RESERVAR PECA\n");
    
    if (estaCheiaPilha()) {
        printf("🚨 Pilha de Reserva Cheia! Nao e possivel reservar. 🚨\n");
        return;
    }

    // 1. Remove da Fila
    Peca pecaReservada = dequeue();
    if (pecaReservada.id != -1) {
        // 2. Adiciona à Pilha (PUSH)
        push(pecaReservada);
        
        // 3. Regra do jogo: A cada ação, uma nova peça é gerada para manter a fila cheia.
        enqueue();
    }
}

/**
 * @brief Remove a peça do topo da pilha (pop) e insere uma nova na fila.
 */
void usarPecaReservada() {
    printf("\n---> ACAO 3: USAR PECA RESERVADA\n");
    
    // 1. Remove da Pilha (POP)
    Peca pecaUsada = pop();
    if (pecaUsada.id != -1) {
        printf("🕹️ Peça [%c %d] da Reserva foi USADA. Slot na Pilha liberado.\n", pecaUsada.tipo, pecaUsada.id);
        
        // 2. Regra do jogo: A cada ação, uma nova peça é gerada e tenta entrar na fila.
        // Como a fila não perdeu um elemento, esta chamada deve resultar em "Fila Cheia" se a fila estiver realmente cheia.
        enqueue();
    }
}

// ====================================================================
// === FUNÇÕES DE EXIBIÇÃO ===
// ====================================================================

/**
 * @brief Exibe as peças na fila.
 */
void exibirFila() {
    printf("Fila de Pecas (Frente -> Tras): ");
    
    if (estaVaziaFila()) {
        printf("[Vazia] (Capacidade: %d)\n", CAPACIDADE_FILA);
        return;
    }

    int i = frente;
    // Percorre a fila circular do 'frente' até o 'tras'
    do {
        printf("[ %c %d ] ", fila[i].tipo, fila[i].id);
        if (i == tras) break;
        
        i = (i + 1) % CAPACIDADE_FILA;
    } while (i != (tras + 1) % CAPACIDADE_FILA);

    printf("(Frente: %c %d)\n", fila[frente].tipo, fila[frente].id);
}

/**
 * @brief Exibe as peças na pilha.
 */
void exibirPilha() {
    printf("Pilha de Reserva (Topo -> Base): ");
    
    if (estaVaziaPilha()) {
        printf("[Vazia] (Capacidade: %d)\n", CAPACIDADE_PILHA);
        return;
    }

    // Percorre a pilha do topo para a base
    for (int i = topo; i >= 0; i--) {
        printf("[ %c %d ] ", pilha[i].tipo, pilha[i].id);
    }
    printf("(Topo: %c %d)\n", pilha[topo].tipo, pilha[topo].id);
}

/**
 * @brief Exibe o estado completo (Fila e Pilha).
 */
void exibirEstado() {
    printf("\n=======================================================\n");
    printf("               ESTADO ATUAL DO TETRIS STACK\n");
    printf("=======================================================\n");
    exibirFila();
    exibirPilha();
    printf("=======================================================\n");
}