#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> // Necessário para srand() e geracao de pecas

// --- Constantes ---
#define CAPACIDADE 5 // Limite fixo de peças futuras na fila

// --- Estrutura de Dados ---

// Struct para representar cada peça do Tetris
typedef struct {
    char tipo;      // Caractere que representa o tipo ('I', 'O', 'T', 'L', etc.)
    int id;         // Identificador único da peça (ordem de criação)
} Peca;

// --- Estrutura da Fila Circular ---
Peca fila[CAPACIDADE]; // Array de structs para armazenar as peças
int frente = -1;       // Índice do elemento da frente (dequeue)
int tras = -1;         // Índice do elemento de trás (enqueue)
int idContador = 0;    // Contador global para garantir IDs únicos para novas peças

// --- Prototipos de Funcoes ---
void inicializarFila();
int estaCheia();
int estaVazia();
Peca gerarPeca();
void enqueue();
void dequeue();
void exibirFila();
void limparBuffer();

// --- FUNCAO PRINCIPAL ---
int main() {
    int opcao;
    srand(time(NULL)); // Inicializa o gerador de números aleatórios para gerarPeca()

    printf("🧱 Simulador de Fila Circular - Tetris Stack 🧱\n");
    
    // 1. Inicializar a fila de peças com elementos fixos (5)
    inicializarFila();
    exibirFila();

    do {
        printf("\n--- Opcoes de Acao ---\n");
        printf("Codigo | Acao\n");
        printf("---------------------------\n");
        printf(" 1     | Jogar peca (Dequeue)\n");
        printf(" 2     | Inserir nova peca (Enqueue)\n");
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
                dequeue();
                break;
            case 2:
                enqueue();
                break;
            case 0:
                printf("\nEncerrando o Tetris Stack. Ate a proxima rodada!\n");
                break;
            default:
                printf("Opcao nao reconhecida.\n");
        }
        
        // Exibe o estado após cada ação
        if (opcao != 0) {
            exibirFila();
        }

    } while (opcao != 0);

    return 0;
}

// --- IMPLEMENTACAO DE FUNCOES AUXILIARES ---

/**
 * @brief Limpa o buffer de entrada do teclado.
 */
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/**
 * @brief Inicializa a fila preenchendo-a com CAPACIDADE elementos iniciais.
 */
void inicializarFila() {
    printf("Configurando a Fila Inicial de Pecas...\n");
    for (int i = 0; i < CAPACIDADE; i++) {
        // Usa a funcao enqueue para preencher corretamente a fila circular
        Peca nova = gerarPeca();
        if (frente == -1) {
            frente = 0;
        }
        // Calculo do novo 'tras' usando módulo (logica circular)
        tras = (tras + 1) % CAPACIDADE; 
        fila[tras] = nova;
    }
    printf("Fila inicializada com %d pecas.\n", CAPACIDADE);
}

/**
 * @brief Verifica se a fila está cheia.
 * @return 1 se cheia, 0 caso contrário.
 */
int estaCheia() {
    // A fila está cheia quando o próximo índice de 'tras' é igual a 'frente'
    return (tras + 1) % CAPACIDADE == frente;
}

/**
 * @brief Verifica se a fila está vazia.
 * @return 1 se vazia, 0 caso contrário.
 */
int estaVazia() {
    // A fila está vazia se frente e tras são -1
    return frente == -1;
}

/**
 * @brief Gera uma nova peça com um tipo aleatório e um ID único.
 * @return A nova struct Peca gerada.
 */
Peca gerarPeca() {
    Peca nova;
    char tipos[] = {'I', 'O', 'T', 'L', 'J', 'S', 'Z'}; // Tipos clássicos de Tetris
    int numTipos = sizeof(tipos) / sizeof(tipos[0]);
    
    // Atribui um tipo aleatório
    nova.tipo = tipos[rand() % numTipos];
    
    // Atribui um ID único e incrementa o contador global
    nova.id = idContador++;
    
    return nova;
}

// --- 2. Inserir nova peça (enqueue) ---
/**
 * @brief Insere uma nova peça no final da fila (enqueue).
 */
void enqueue() {
    if (estaCheia()) {
        printf("🚨 Fila Cheia! Nao ha espaco para mais pecas futuras. 🚨\n");
        return;
    }

    Peca novaPeca = gerarPeca();

    if (estaVazia()) {
        frente = 0; // Se vazia, o primeiro item é frente e trás
    }
    
    // Lógica da Fila Circular: avança 'tras' e usa o operador módulo
    tras = (tras + 1) % CAPACIDADE; 
    fila[tras] = novaPeca;
    
    printf("✅ Peça [%c %d] inserida ao final da fila (enqueue).\n", novaPeca.tipo, novaPeca.id);
}

// --- 3. Jogar uma peça (dequeue) ---
/**
 * @brief Remove a peça da frente da fila (dequeue).
 */
void dequeue() {
    if (estaVazia()) {
        printf("⚠️ Fila Vazia! Nao ha pecas para jogar. ⚠️\n");
        return;
    }

    Peca pecaRemovida = fila[frente];
    
    if (frente == tras) {
        // Se havia apenas um elemento, a fila fica vazia
        frente = -1;
        tras = -1;
    } else {
        // Lógica da Fila Circular: avança 'frente' e usa o operador módulo
        frente = (frente + 1) % CAPACIDADE; 
    }

    printf("🕹️ Peça [%c %d] jogada com sucesso (dequeue). Espaco liberado.\n", pecaRemovida.tipo, pecaRemovida.id);
}

// --- 4. Exibir o estado atual da fila ---
/**
 * @brief Exibe o estado atual da fila, mostrando o tipo e ID de cada peça.
 */
void exibirFila() {
    printf("\n--- Fila de Pecas Futuras (Capacidade Max: %d) ---\n", CAPACIDADE);
    
    if (estaVazia()) {
        printf("  [Fila vazia]\n");
        return;
    }

    int i = frente;
    // Loop para percorrer a fila circular do 'frente' até o 'tras'
    do {
        printf("[ %c %d ] ", fila[i].tipo, fila[i].id);
        if (i == tras) break; // Sai do loop quando o 'tras' for atingido
        
        i = (i + 1) % CAPACIDADE; // Avança para o próximo índice na fila circular
    } while (i != (tras + 1) % CAPACIDADE);

    printf("\n");
    printf("Status: Frente (Peca a Jogar) = [%c %d] | Tras = [%c %d]\n", 
           fila[frente].tipo, fila[frente].id, fila[tras].tipo, fila[tras].id);
}