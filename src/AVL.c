// Arvore AVL 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define OPERACOES 10000
#define JOGADORES_INICIAIS 1000
#define PONTUACAO_MAXIMA 100000
#define TAM_NOME 50

#define INSERIR 1
#define REMOVER 2

typedef struct {
    int id;
    char nome[TAM_NOME];
    int pontuacao;
} Jogador;

typedef struct {
    int tipo;
    Jogador jogador;
} Operacao;

typedef struct No {
    Jogador jogador;
    int altura;
    struct No* esquerda;
    struct No* direita;
} No;

typedef struct {
    No* raiz;
    int rotacoes;
    int quantidade;
} Ranking;

int compJogadores(Jogador a, Jogador b) {
    if (a.pontuacao < b.pontuacao) return -1;
    if (a.pontuacao > b.pontuacao) return 1;

    if (a.id < b.id) return -1;
    if (a.id > b.id) return 1;

    return 0;
}

void imprimirJogador(Jogador jogador) {
    printf("ID: %d | Nome: %s | Pontuacao: %d\n", jogador.id, jogador.nome, jogador.pontuacao);
}

int maior(int a, int b) {
    return a > b ? a : b;
}

int altura(No* no) {
    if (no == NULL) {
        return 0;
    }

    return no->altura;
}

void atualizarAltura(No* no) {
    if (no != NULL) {
        no->altura = 1 + maior(altura(no->esquerda), altura(no->direita));
    }
}

int balanceamento(No* no) {
    if (no == NULL) {
        return 0;
    }

    return altura(no->esquerda) - altura(no->direita);
}

void inicializar(Ranking* ranking) {
    ranking->raiz = NULL;
    ranking->rotacoes = 0;
    ranking->quantidade = 0;
}

No* criarNo(Ranking* ranking, Jogador jogador) {
    No* novo = (No*) malloc(sizeof(No));
    
    if (novo == NULL) {
        printf("ERRO: Falha ao alocar memoria para novo no.\n");
        return NULL;
    }

    novo->jogador = jogador;
    novo->altura = 1;
    novo->esquerda = NULL;
    novo->direita = NULL;

    return novo;
}

No* buscarNo(Ranking* ranking, Jogador jogador) {
    No* atual = ranking->raiz;

    while (atual != NULL) {
        int comparacao = compJogadores(jogador, atual->jogador);

        if (comparacao == 0) {
            return atual;
        }

        if (comparacao < 0) {
            atual = atual->esquerda;
        } else {
            atual = atual->direita;
        }
    }

    return NULL;
}

Jogador* buscarPorNome(Ranking* ranking, No* no, const char* nome) {
    if (no == NULL) {
        return NULL;
    }

    if (strcmp(no->jogador.nome, nome) == 0) {
        return &no->jogador;
    }

    Jogador* encontrado = buscarPorNome(ranking, no->esquerda, nome);

    if (encontrado != NULL) {
        return encontrado;
    }

    return buscarPorNome(ranking, no->direita, nome);
}

No* rotacaoEsquerda(Ranking* ranking, No* x) {
    ranking->rotacoes++;

    No* y = x->direita;
    No* t2 = y->esquerda;

    y->esquerda = x;
    x->direita = t2;

    atualizarAltura(x);
    atualizarAltura(y);

    return y;
}

No* rotacaoDireita(Ranking* ranking, No* y) {
    ranking->rotacoes++;

    No* x = y->esquerda;
    No* t2 = x->direita;

    x->direita = y;
    y->esquerda = t2;

    atualizarAltura(y);
    atualizarAltura(x);

    return x;
}

No* balancear(Ranking* ranking, No* no) {
    int fator = balanceamento(no);

    if (fator > 1 && balanceamento(no->esquerda) >= 0) {
        return rotacaoDireita(ranking, no);
    }

    if (fator > 1 && balanceamento(no->esquerda) < 0) {
        no->esquerda = rotacaoEsquerda(ranking, no->esquerda);
        return rotacaoDireita(ranking, no);
    }

    if (fator < -1 && balanceamento(no->direita) <= 0) {
        return rotacaoEsquerda(ranking, no);
    }

    if (fator < -1 && balanceamento(no->direita) > 0) {
        no->direita = rotacaoDireita(ranking, no->direita);
        return rotacaoEsquerda(ranking, no);
    }

    return no;
}

No* inserirNo(Ranking* ranking, No* no, Jogador jogador) {
    if (no == NULL) {
        return criarNo(ranking, jogador);
    }

    int comparacao = compJogadores(jogador, no->jogador);

    if (comparacao < 0) {
        no->esquerda = inserirNo(ranking, no->esquerda, jogador);
    } else if (comparacao > 0) {
        no->direita = inserirNo(ranking, no->direita, jogador);
    } else {
        return no;
    }

    atualizarAltura(no);

    return balancear(ranking, no);
}

void inserir(Ranking* ranking, Jogador jogador) {
    if (buscarNo(ranking, jogador) != NULL) {
        return;
    }

    ranking->raiz = inserirNo(ranking, ranking->raiz, jogador);
    
     if (ranking->raiz != NULL) {
        ranking->quantidade++;
    }
}

No* menorNo(Ranking* ranking, No* no) {
    while (no->esquerda != NULL) {
        no = no->esquerda;
    }

    return no;
}

No* removerNo(Ranking* ranking, No* raiz, Jogador jogador) {
    if (raiz == NULL) {
        return NULL;
    }

    int comparacao = compJogadores(jogador, raiz->jogador);

    if (comparacao < 0) {
        raiz->esquerda = removerNo(ranking, raiz->esquerda, jogador);
    } else if (comparacao > 0) {
        raiz->direita = removerNo(ranking, raiz->direita, jogador);
    } else {
        if (raiz->esquerda == NULL || raiz->direita == NULL) {
            No* filho = raiz->esquerda != NULL ? raiz->esquerda : raiz->direita;

            if (filho == NULL) {
                free(raiz);
                return NULL;
            } else {
                No* antigo = raiz;
                raiz = filho;
                free(antigo);
            }
        } else {
            No* sucessor = menorNo(ranking, raiz->direita);
            raiz->jogador = sucessor->jogador;
            raiz->direita = removerNo(ranking, raiz->direita, sucessor->jogador);
        }
    }

    if (raiz == NULL) {
        return NULL;
    }

    atualizarAltura(raiz);

    return balancear(ranking, raiz);
}

void remover(Ranking* ranking, Jogador jogador) {
    if (buscarNo(ranking, jogador) == NULL) {
        return;
    }

    ranking->raiz = removerNo(ranking, ranking->raiz, jogador);
    ranking->quantidade--;
}

void buscarPorPontuacaoEImprimir(Ranking* ranking, No* no, int pontuacao, int* encontrados) {
    if (no == NULL) return;

    if (pontuacao < no->jogador.pontuacao) {
        buscarPorPontuacaoEImprimir(ranking, no->esquerda, pontuacao, encontrados);
    } else if (pontuacao > no->jogador.pontuacao) {
        buscarPorPontuacaoEImprimir(ranking, no->direita, pontuacao, encontrados);
    } else {
        buscarPorPontuacaoEImprimir(ranking, no->esquerda, pontuacao, encontrados);

        imprimirJogador(no->jogador);
        (*encontrados)++;

        buscarPorPontuacaoEImprimir(ranking, no->direita, pontuacao, encontrados);
    }
}

void liberarNos(Ranking* ranking, No* no) {
    if (no == NULL) return;

    liberarNos(ranking, no->esquerda);
    liberarNos(ranking, no->direita);
    free(no);
}

void liberar(Ranking* ranking) {
    liberarNos(ranking, ranking->raiz);
}

Jogador criarJogador(int id) {
    Jogador jogador;

    jogador.id = id;
    sprintf(jogador.nome, "jogador_%d", id);
    jogador.pontuacao = rand() % (PONTUACAO_MAXIMA + 1);

    return jogador;
}

void gerarJogadoresIniciais(Jogador jogadores[]) {
    for (int i = 0; i < JOGADORES_INICIAIS; i++) {
        jogadores[i] = criarJogador(i + 1);
    }
}

void gerarOperacoes(Operacao operacoes[], Jogador jogadoresIniciais[]) {
    int capacidade = JOGADORES_INICIAIS + OPERACOES + 10;
    Jogador* ativos = (Jogador*) malloc(sizeof(Jogador) * capacidade);
    
    if (ativos == NULL) {
        printf("ERRO: Falha ao alocar memoria para array de jogadores ativos.\n");
        exit(1);
    }

    int quantidadeAtivos = JOGADORES_INICIAIS;
    int proximoId = JOGADORES_INICIAIS + 1;

    for (int i = 0; i < JOGADORES_INICIAIS; i++) {
        ativos[i] = jogadoresIniciais[i];
    }

    for (int i = 0; i < OPERACOES; i++) {
        int deveInserir = quantidadeAtivos == 0 || (rand() % 100) < 60;

        if (deveInserir) {
            Jogador novo = criarJogador(proximoId);

            ativos[quantidadeAtivos] = novo;
            quantidadeAtivos++;

            operacoes[i].tipo = INSERIR;
            operacoes[i].jogador = novo;

            proximoId++;
        } else {
            int indice = rand() % quantidadeAtivos;
            Jogador removido = ativos[indice];

            ativos[indice] = ativos[quantidadeAtivos - 1];
            quantidadeAtivos--;

            operacoes[i].tipo = REMOVER;
            operacoes[i].jogador = removido;
        }
    }

    free(ativos);
}

void executarOperacoes(Ranking* ranking, Operacao operacoes[], int* insercoes, int* remocoes) {
    for (int i = 0; i < OPERACOES; i++) {
        if (operacoes[i].tipo == INSERIR) {
            inserir(ranking, operacoes[i].jogador);
            (*insercoes)++;
        } else {
            remover(ranking, operacoes[i].jogador);
            (*remocoes)++;
        }
    }
}

void exemploImprimir(Ranking* ranking, No* no, int* quantidade) {
    if (no == NULL || *quantidade >= 5) {
        return;
    }

    exemploImprimir(ranking, no->esquerda, quantidade);

    if (*quantidade < 5) {
        imprimirJogador(no->jogador);
        (*quantidade)++;
    }

    exemploImprimir(ranking, no->direita, quantidade);
}

void resultado(Ranking* ranking, double tempo, int insercoes, int remocoes) {
    printf("=== RELATORIO FINAL ===\n\n");

    printf("Operacoes: %d\n", OPERACOES);
    printf("Insercoes: %d\n", insercoes);
    printf("Remocoes: %d\n", remocoes);
    printf("Jogadores: %d\n", ranking->quantidade);
    printf("Rotacoes: %d\n", ranking->rotacoes);
    printf("Tempo de execucao: %.3f ms\n", tempo);

    printf("\n== PARA TESTE ==\n");

    int quantidadeExibida = 0;
    exemploImprimir(ranking, ranking->raiz, &quantidadeExibida);
}

void menuBusca(Ranking* ranking) {
    int opcao;

    do {
        printf("\n= MENU DE BUSCA =\n");
        printf("1 - Buscar jogador por pontuacao\n");
        printf("2 - Buscar jogador por nome\n");
        printf("0 - Finalizar\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Opcao invalida.\n");

            while (getchar() != '\n');

            opcao = -1;
            continue;
        }

        if (opcao == 1) {
            int pontuacao;
            int encontrados = 0;

            printf("Digite a pontuacao: ");
            scanf("%d", &pontuacao);

            buscarPorPontuacaoEImprimir(ranking, ranking->raiz, pontuacao, &encontrados);

            if (encontrados == 0) {
                printf("Nenhum jogador encontrado com essa pontuacao.\n");
            } else {
                printf("Total encontrado: %d\n", encontrados);
            }
        } else if (opcao == 2) {
            char nome[TAM_NOME];

            printf("Digite o nome do jogador: ");
            scanf("%49s", nome);

            Jogador* encontrado = buscarPorNome(ranking, ranking->raiz, nome);

            if (encontrado == NULL) {
                printf("Jogador nao encontrado.\n");
            } else {
                imprimirJogador(*encontrado);
            }
        } else if (opcao != 0) {
            printf("Opcao invalida.\n");
        }

    } while (opcao != 0);
}

int main() {
    srand(time(NULL));

    Jogador jogadoresIniciais[JOGADORES_INICIAIS];
    Operacao operacoes[OPERACOES];
    Ranking ranking;

    int insercoes = 0;
    int remocoes = 0;

    gerarJogadoresIniciais(jogadoresIniciais);
    gerarOperacoes(operacoes, jogadoresIniciais);

    inicializar(&ranking);

    for (int i = 0; i < JOGADORES_INICIAIS; i++) {
        inserir(&ranking, jogadoresIniciais[i]);
    }

    ranking.rotacoes = 0;

    clock_t inicio = clock();
    executarOperacoes(&ranking, operacoes, &insercoes, &remocoes);
    clock_t fim = clock();

    double tempo = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000.0;

    resultado(&ranking, tempo, insercoes, remocoes);

    menuBusca(&ranking);

    liberar(&ranking);

    return 0;
}