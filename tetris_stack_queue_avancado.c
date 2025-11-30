#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> // Necessário para gerarPeca()

// --- Constantes ---
#define CAPACIDADE_FILA 5  // Limite fixo de peças futuras na fila
#define CAPACIDADE_PILHA 3 // Limite fixo de peças reservadas na pilha

// --- Estrutura de Dados da Peça ---
typedef struct {
    char tipo;
    int id;
} Peca;

// --- ESTRUTURAS GLOBAIS ---
Peca fila[CAPACIDADE_FILA];
int frente = -1;
int tras = -1;

Peca pilha[CAPACIDADE_PILHA];
int topo = -1;

int idContador = 0; // Contador global para IDs únicos

// --- PROTÓTIPOS DE FUNÇÕES ---
// Auxiliares
void limparBuffer();
Peca gerarPeca();
void exibirEstado();
void inicializarJogo();

// Gerenciamento da Fila (Circular)
int estaVaziaFila();
int estaCheiaFila();
void enqueue();
Peca dequeue();

// Gerenciamento da Pilha (LIFO)
int estaVaziaPilha();
int estaCheiaPilha();
void push(Peca novaPeca);
Peca pop();
int tamanhoPilha();

// Ações Estratégicas
void jogarPeca();
void reservarPeca();
void usarPecaReservada();
void trocarPecaAtual();
void trocaMultipla();

// --- FUNÇÃO PRINCIPAL ---
int main() {
    int opcao;
    srand(time(NULL));

    printf("🧱 Gerenciador Estrategico de Pecas - Tetris Stack AVANCADO 🧱\n");
    
    inicializarJogo();
    exibirEstado();

    do {
        printf("\n--- Opcoes Estrategicas ---\n");
        printf("Codigo | Acao\n");
        printf("-------------------------------------------------------------------\n");
        printf(" 1     | Jogar peca da frente da fila (DEQUEUE)\n");
        printf(" 2     | Enviar peca da fila para a pilha de reserva (RESERVAR)\n");
        printf(" 3     | Usar peca da pilha de reserva (POP)\n");
        printf(" 4     | Trocar peca da frente da fila com o topo da pilha (TROCA UNICA)\n");
        printf(" 5     | Trocar os %d primeiros da fila com as %d pecas da pilha (TROCA MULTIPLA)\n", CAPACIDADE_PILHA, CAPACIDADE_PILHA);
        printf(" 0     | Sair\n");
        printf("-------------------------------------------------------------------\n");
        printf("Escolha uma acao: ");
        
        if (scanf("%d", &opcao) != 1) {
            opcao = -1; 
            limparBuffer();
            printf("⚠️ Entrada invalida. Tente novamente.\n");
            continue;
        }
        limparBuffer();

        switch (opcao) {
            case 1: jogarPeca(); break;
            case 2: reservarPeca(); break;
            case 3: usarPecaReservada(); break;
            case 4: trocarPecaAtual(); break;
            case 5: trocaMultipla(); break;
            case 0: printf("\nEncerrando o Tetris Stack. Game Over!\n"); break;
            default: printf("Opcao nao reconhecida.\n");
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

Peca gerarPeca() {
    Peca nova;
    char tipos[] = {'I', 'O', 'T', 'L', 'J', 'S', 'Z'}; 
    int numTipos = sizeof(tipos) / sizeof(tipos[0]);
    
    nova.tipo = tipos[rand() % numTipos];
    nova.id = idContador++;
    
    return nova;
}

void inicializarJogo() {
    printf("\n--- Inicializando Jogo ---\n");
    // Preenche a fila completamente
    for (int i = 0; i < CAPACIDADE_FILA; i++) {
        Peca nova = gerarPeca();
        if (frente == -1) frente = 0;
        tras = (tras + 1) % CAPACIDADE_FILA; 
        fila[tras] = nova;
    }
    printf("Fila de pecas futuras inicializada com %d pecas. Pilha vazia.\n", CAPACIDADE_FILA);
}

// ====================================================================
// === FUNÇÕES DE FILA CIRCULAR (FIFO) ===
// ====================================================================

int estaVaziaFila() {
    return frente == -1;
}

int estaCheiaFila() {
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
    
    tras = (tras + 1) % CAPACIDADE_FILA; 
    fila[tras] = novaPeca;
    
    printf(" [ENQUEUE] ✅ Peça [%c %d] gerada e adicionada ao final da Fila.\n", novaPeca.tipo, novaPeca.id);
}

/**
 * @brief Remove a peça da frente da fila (dequeue).
 * @return A peça removida.
 */
Peca dequeue() {
    Peca pecaRemovida = {' ', -1}; 

    if (estaVaziaFila()) {
        printf(" [DEQUEUE] ⚠️ Fila Vazia! Nao ha pecas para remover. ⚠️\n");
        return pecaRemovida;
    }

    pecaRemovida = fila[frente];
    
    if (frente == tras) {
        frente = -1;
        tras = -1;
    } else {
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

int tamanhoPilha() {
    return topo + 1;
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
    Peca pecaRemovida = {' ', -1};

    if (estaVaziaPilha()) {
        printf(" [POP] ⚠️ Pilha Vazia! Nao ha pecas reservadas para usar. ⚠️\n");
        return pecaRemovida;
    }

    pecaRemovida = pilha[topo];
    topo--;
    
    return pecaRemovida;
}

// ====================================================================
// === AÇÕES ESTRATÉGICAS DO JOGO ===
// ====================================================================

/**
 * @brief 1. Remove peça da fila e insere uma nova para repor o slot.
 */
void jogarPeca() {
    Peca pecaJogada = dequeue();
    if (pecaJogada.id != -1) {
        printf("\n---> ACAO 1: JOGAR PECA\n");
        printf("🕹️ Peça [%c %d] da Fila foi JOGADA. Slot liberado.\n", pecaJogada.tipo, pecaJogada.id);
        enqueue(); // Repõe o slot na fila
    }
}

/**
 * @brief 2. Move peça da fila para a pilha (dequeue + push) e insere uma nova na fila.
 */
void reservarPeca() {
    printf("\n---> ACAO 2: RESERVAR PECA\n");
    
    if (estaCheiaPilha()) {
        printf("🚨 Pilha de Reserva Cheia! Nao e possivel reservar. 🚨\n");
        return;
    }

    Peca pecaReservada = dequeue();
    if (pecaReservada.id != -1) {
        push(pecaReservada);
        enqueue(); // Repõe o slot na fila
    }
}

/**
 * @brief 3. Remove peça do topo da pilha (pop) e tenta inserir uma nova na fila.
 */
void usarPecaReservada() {
    printf("\n---> ACAO 3: USAR PECA RESERVADA\n");
    
    Peca pecaUsada = pop();
    if (pecaUsada.id != -1) {
        printf("🕹️ Peça [%c %d] da Reserva foi USADA. Slot na Pilha liberado.\n", pecaUsada.tipo, pecaUsada.id);
        
        // Tentativa de repor a Fila: só terá sucesso se a fila não estiver cheia.
        enqueue();
    }
}

/**
 * @brief 4. Troca a peça da frente da fila com a peça do topo da pilha.
 */
void trocarPecaAtual() {
    printf("\n---> ACAO 4: TROCA DE PECA ATUAL\n");

    if (estaVaziaFila() || estaVaziaPilha()) {
        printf("⚠️ Impossível trocar! Fila e/ou Pilha estao vazias.\n");
        return;
    }

    // A peça na frente da fila (o item a ser jogado)
    Peca pecaFrente = fila[frente]; 
    // A peça no topo da pilha (a reserva atual)
    Peca pecaTopo = pilha[topo];    

    // Realiza a troca:
    fila[frente] = pecaTopo;
    pilha[topo] = pecaFrente;

    printf("✅ Troca realizada: Peça [%c %d] (Fila) trocou com Peça [%c %d] (Pilha).\n", 
           pecaFrente.tipo, pecaFrente.id, pecaTopo.tipo, pecaTopo.id);
}

/**
 * @brief 5. Alterna as três primeiras peças da fila com as três peças da pilha.
 */
void trocaMultipla() {
    printf("\n---> ACAO 5: TROCA MULTIPLA (3 PECAS)\n");

    if (tamanhoPilha() < CAPACIDADE_PILHA) {
        printf("⚠️ Falha na Troca Multipla: A Pilha precisa de %d pecas (tem %d).\n", CAPACIDADE_PILHA, tamanhoPilha());
        return;
    }
    
    // Calcula os índices na Fila Circular para as 3 primeiras peças
    int indicesFila[CAPACIDADE_PILHA]; 
    int current = frente;

    for (int i = 0; i < CAPACIDADE_PILHA; i++) {
        indicesFila[i] = current;
        current = (current + 1) % CAPACIDADE_FILA;
    }

    Peca temp;
    
    // Itera e troca os 3 itens: [i] da Pilha com [indice correspondente] da Fila
    for (int i = 0; i < CAPACIDADE_PILHA; i++) {
        int idxFila = indicesFila[i];
        
        // Pilha[i] <-> Fila[idxFila]
        temp = pilha[i];
        pilha[i] = fila[idxFila];
        fila[idxFila] = temp;
    }

    printf("✅ Troca multipla de %d pecas realizada com sucesso!\n", CAPACIDADE_PILHA);
}

// ====================================================================
// === FUNÇÕES DE EXIBIÇÃO ===
// ====================================================================

void exibirFila() {
    printf("Fila de Pecas (Frente -> Tras): ");
    
    if (estaVaziaFila()) {
        printf("[Vazia] (Capacidade: %d)\n", CAPACIDADE_FILA);
        return;
    }

    int i = frente;
    // Loop para percorrer a fila circular
    do {
        // 
        printf("[ %c %d ] ", fila[i].tipo, fila[i].id); 
        if (i == tras) break;
        
        i = (i + 1) % CAPACIDADE_FILA;
    } while (i != (tras + 1) % CAPACIDADE_FILA);

    printf("(Frente: %c %d)\n", fila[frente].tipo, fila[frente].id);
}

void exibirPilha() {
    printf("Pilha de Reserva (Topo -> Base): ");
    
    if (estaVaziaPilha()) {
        printf("[Vazia] (Capacidade: %d)\n", CAPACIDADE_PILHA);
        return;
    }

    // Percorre a pilha do topo para a base (LIFO)
    for (int i = topo; i >= 0; i--) {
        printf("[ %c %d ] ", pilha[i].tipo, pilha[i].id);
    }
    printf("(Topo: %c %d)\n", pilha[topo].tipo, pilha[topo].id);
}

void exibirEstado() {
    printf("\n=======================================================\n");
    printf("               ESTADO ATUAL DO TETRIS STACK\n");
    printf("=======================================================\n");
    exibirFila();
    exibirPilha();
    printf("=======================================================\n");
}