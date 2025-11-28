#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ======================================================
// DEFINIÇÕES DE CONSTANTES DE PISTAS (para evitar erros)
// ======================================================
#define PISTA_HALL        "Pegadas de sapato masculino perto da porta"
#define PISTA_ESTAR       "Taça de vinho com batom na borda"
#define PISTA_BIBLIOTECA  "Livro de venenos faltando na prateleira"
#define PISTA_ESCRITORIO  "Cofre aberto com documentos revirados"
#define PISTA_COZINHA     "Faca da cozinha desaparecida"
#define PISTA_DESPENSA    "Frascos de produtos quimicos derramados"
#define PISTA_JARDIM      "Terra revirada proxima ao canteiro"

// ======================================================
// ESTRUTURA: Sala (nó da árvore binária da mansão)
// ======================================================
typedef struct Sala {
    char nome[50];
    char pista[120];   // pista associada ao cômodo (estática, definida no código)
    struct Sala *esq;
    struct Sala *dir;
} Sala;

// ======================================================
// FUNÇÃO: criarSala()
// Cria dinamicamente um cômodo com nome e pista associada.
// ======================================================
Sala* criarSala(const char *nome, const char *pista) {
    Sala *nova = (Sala *) malloc(sizeof(Sala));
    if (!nova) {
        printf("Erro ao alocar memória para sala!\n");
        exit(1);
    }

    strncpy(nova->nome, nome, sizeof(nova->nome) - 1);
    nova->nome[sizeof(nova->nome) - 1] = '\0';

    if (pista != NULL) {
        strncpy(nova->pista, pista, sizeof(nova->pista) - 1);
        nova->pista[sizeof(nova->pista) - 1] = '\0';
    } else {
        nova->pista[0] = '\0'; // sem pista
    }

    nova->esq = NULL;
    nova->dir = NULL;

    return nova;
}

// ======================================================
// ESTRUTURA: Nó da BST de pistas coletadas
// ======================================================
typedef struct PistaNode {
    char pista[120];
    struct PistaNode *esq;
    struct PistaNode *dir;
} PistaNode;

// ======================================================
// FUNÇÃO: inserirPista()
// Insere uma pista na BST de forma ordenada (ordem alfabética).
// Não insere duplicadas.
// ======================================================
PistaNode* inserirPista(PistaNode *raiz, const char *pista) {
    if (pista == NULL || strlen(pista) == 0) {
        return raiz; // não insere pistas vazias
    }

    if (raiz == NULL) {
        PistaNode *nova = (PistaNode *) malloc(sizeof(PistaNode));
        if (!nova) {
            printf("Erro ao alocar memória para pista!\n");
            exit(1);
        }
        strncpy(nova->pista, pista, sizeof(nova->pista) - 1);
        nova->pista[sizeof(nova->pista) - 1] = '\0';
        nova->esq = NULL;
        nova->dir = NULL;
        return nova;
    }

    int cmp = strcmp(pista, raiz->pista);
    if (cmp < 0) {
        raiz->esq = inserirPista(raiz->esq, pista);
    } else if (cmp > 0) {
        raiz->dir = inserirPista(raiz->dir, pista);
    }
    // se for igual, não insere (evita duplicata)

    return raiz;
}

// ======================================================
// FUNÇÃO: adicionarPista()
// Wrapper para inserirPista(), recebendo ponteiro para raiz.
// ======================================================
void adicionarPista(PistaNode **raiz, const char *pista) {
    *raiz = inserirPista(*raiz, pista);
}

// ======================================================
// ESTRUTURA: Tabela Hash (pista -> suspeito)
// ======================================================
#define HASH_SIZE 31

typedef struct HashEntry {
    char pista[120];
    char suspeito[50];
    struct HashEntry *next;
} HashEntry;

typedef HashEntry* HashTable[HASH_SIZE];

// Função hash simples para string
unsigned int hashString(const char *str) {
    unsigned int h = 0;
    while (*str) {
        h = h * 31 + (unsigned char)(*str);
        str++;
    }
    return h % HASH_SIZE;
}

// ======================================================
// FUNÇÃO: inserirNaHash()
// Insere uma associação pista/suspeito na tabela hash.
// ======================================================
void inserirNaHash(HashTable tabela, const char *pista, const char *suspeito) {
    unsigned int idx = hashString(pista);

    HashEntry *novo = (HashEntry *) malloc(sizeof(HashEntry));
    if (!novo) {
        printf("Erro ao alocar memória para hash!\n");
        exit(1);
    }

    strncpy(novo->pista, pista, sizeof(novo->pista) - 1);
    novo->pista[sizeof(novo->pista) - 1] = '\0';

    strncpy(novo->suspeito, suspeito, sizeof(novo->suspeito) - 1);
    novo->suspeito[sizeof(novo->suspeito) - 1] = '\0';

    novo->next = tabela[idx];
    tabela[idx] = novo;
}

// ======================================================
// FUNÇÃO: encontrarSuspeito()
// Dada uma pista, retorna o suspeito associado (ou NULL).
// ======================================================
const char* encontrarSuspeito(HashTable tabela, const char *pista) {
    unsigned int idx = hashString(pista);
    HashEntry *atual = tabela[idx];

    while (atual) {
        if (strcmp(atual->pista, pista) == 0) {
            return atual->suspeito;
        }
        atual = atual->next;
    }

    return NULL;
}

// ======================================================
// FUNÇÃO: exibirPistasColetadas()
// Imprime as pistas da BST em ordem alfabética.
// ======================================================
void exibirPistasColetadas(PistaNode *raiz) {
    if (raiz == NULL) return;

    exibirPistasColetadas(raiz->esq);
    printf("- %s\n", raiz->pista);
    exibirPistasColetadas(raiz->dir);
}

// ======================================================
// FUNÇÃO AUXILIAR: contarPistasDoSuspeito()
// Percorre a BST e conta quantas pistas apontam para o suspeito.
// ======================================================
int contarPistasDoSuspeito(PistaNode *raiz, HashTable tabela, const char *suspeitoBuscado) {
    if (raiz == NULL) return 0;

    int cont = 0;
    cont += contarPistasDoSuspeito(raiz->esq, tabela, suspeitoBuscado);

    const char *suspeito = encontrarSuspeito(tabela, raiz->pista);
    if (suspeito && strcmp(suspeito, suspeitoBuscado) == 0) {
        cont++;
    }

    cont += contarPistasDoSuspeito(raiz->dir, tabela, suspeitoBuscado);

    return cont;
}

// ======================================================
// FUNÇÃO: verificarSuspeitoFinal()
// Conduz a fase de julgamento final: pergunta, conta pistas e
// mostra se há evidências suficientes (>= 2).
// ======================================================
void verificarSuspeitoFinal(PistaNode *raizPistas, HashTable tabela) {
    char suspeitoAcusado[50];

    printf("\n========================================\n");
    printf("PISTAS COLETADAS (em ordem alfabética):\n");
    printf("----------------------------------------\n");

    if (raizPistas == NULL) {
        printf("Nenhuma pista foi coletada. Você não pode acusar ninguém com segurança.\n");
        return;
    }

    exibirPistasColetadas(raizPistas);

    printf("========================================\n");
    printf("Suspeitos conhecidos:\n");
    printf("- Mordomo\n");
    printf("- Cozinheira\n");
    printf("- Jardineiro\n");
    printf("- Hospede Misterioso\n");
    printf("========================================\n");
    printf("Digite o nome exato do suspeito que deseja acusar:\n> ");
    // consome \n anterior se houver
    getchar();
    fgets(suspeitoAcusado, sizeof(suspeitoAcusado), stdin);
    // remover \n
    size_t len = strlen(suspeitoAcusado);
    if (len > 0 && suspeitoAcusado[len - 1] == '\n') {
        suspeitoAcusado[len - 1] = '\0';
    }

    int quantidade = contarPistasDoSuspeito(raizPistas, tabela, suspeitoAcusado);

    printf("\nVerificando evidências contra \"%s\"...\n", suspeitoAcusado);
    printf("Pistas que apontam para esse suspeito: %d\n", quantidade);

    if (quantidade >= 2) {
        printf("DECISÃO: Há evidências suficientes. \"%s\" é considerado CULPADO!\n", suspeitoAcusado);
    } else if (quantidade == 1) {
        printf("DECISÃO: Apenas UMA pista aponta para esse suspeito. As evidências são fracas.\n");
    } else {
        printf("DECISÃO: Nenhuma pista aponta diretamente para \"%s\". Acusação não sustentada.\n", suspeitoAcusado);
    }
}

// ======================================================
// FUNÇÃO: explorarSalas()
// Navega pela árvore da mansão (e/d/s), mostra sala,
// exibe pista e a adiciona na BST de pistas coletadas.
// ======================================================
void explorarSalas(Sala *atual, PistaNode **arvorePistas, HashTable tabela) {
    char escolha;

    while (1) {
        printf("\n========================================\n");
        printf("Você está em: %s\n", atual->nome);

        if (strlen(atual->pista) > 0) {
            printf("Pista encontrada: \"%s\"\n", atual->pista);
            adicionarPista(arvorePistas, atual->pista);
        } else {
            printf("Nenhuma pista neste cômodo.\n");
        }

        printf("----------------------------------------\n");
        printf("Escolha o próximo passo:\n");
        if (atual->esq)
            printf("  (e) Ir para a esquerda → %s\n", atual->esq->nome);
        if (atual->dir)
            printf("  (d) Ir para a direita → %s\n", atual->dir->nome);
        printf("  (s) Encerrar exploração e ir ao julgamento\n");
        printf("Opção: ");
        scanf(" %c", &escolha);

        if (escolha == 's') {
            printf("\nVocê decidiu encerrar a exploração.\n");
            break;
        } else if (escolha == 'e' && atual->esq != NULL) {
            atual = atual->esq;
        } else if (escolha == 'd' && atual->dir != NULL) {
            atual = atual->dir;
        } else {
            printf("Opção inválida! Tente novamente.\n");
        }
    }
}

// ======================================================
// FUNÇÃO PRINCIPAL
// Monta o mapa da mansão, a tabela hash,
// inicia a exploração e, ao fim, faz o julgamento.
// ======================================================
int main() {
    // Inicializa tabela hash com NULL
    HashTable tabelaPistasSuspeitos;
    for (int i = 0; i < HASH_SIZE; i++) {
        tabelaPistasSuspeitos[i] = NULL;
    }

    // ----- Montagem da mansão (árvore binária fixa) -----
    /*
                     Hall de Entrada
                    /               \
           Sala de Estar          Cozinha
             /      \             /      \
      Biblioteca  Escritorio  Despensa  Jardim
    */

    Sala *hall        = criarSala("Hall de Entrada", PISTA_HALL);
    Sala *estar       = criarSala("Sala de Estar", PISTA_ESTAR);
    Sala *cozinha     = criarSala("Cozinha", PISTA_COZINHA);
    Sala *biblio      = criarSala("Biblioteca", PISTA_BIBLIOTECA);
    Sala *escritorio  = criarSala("Escritorio", PISTA_ESCRITORIO);
    Sala *despensa    = criarSala("Despensa", PISTA_DESPENSA);
    Sala *jardim      = criarSala("Jardim", PISTA_JARDIM);

    hall->esq = estar;
    hall->dir = cozinha;

    estar->esq = biblio;
    estar->dir = escritorio;

    cozinha->esq = despensa;
    cozinha->dir = jardim;

    // ----- Associação pista -> suspeito (tabela hash) -----
    inserirNaHash(tabelaPistasSuspeitos, PISTA_HALL,       "Mordomo");
    inserirNaHash(tabelaPistasSuspeitos, PISTA_ESTAR,      "Hospede Misterioso");
    inserirNaHash(tabelaPistasSuspeitos, PISTA_BIBLIOTECA, "Cozinheira");
    inserirNaHash(tabelaPistasSuspeitos, PISTA_ESCRITORIO, "Hospede Misterioso");
    inserirNaHash(tabelaPistasSuspeitos, PISTA_COZINHA,    "Cozinheira");
    inserirNaHash(tabelaPistasSuspeitos, PISTA_DESPENSA,   "Cozinheira");
    inserirNaHash(tabelaPistasSuspeitos, PISTA_JARDIM,     "Jardineiro");

    // ----- Exploração e coleta de pistas -----
    PistaNode *pistasColetadas = NULL;

    printf("=========== DETECTIVE QUEST — JULGAMENTO FINAL ===========\n");
    printf("Explore a mansão, colete pistas e, ao final, acuse o culpado.\n");

    explorarSalas(hall, &pistasColetadas, tabelaPistasSuspeitos);

    // ----- Julgamento final -----
    verificarSuspeitoFinal(pistasColetadas, tabelaPistasSuspeitos);

    return 0;
}
