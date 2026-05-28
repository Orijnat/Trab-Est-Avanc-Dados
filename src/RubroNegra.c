// Rubro-Negra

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

#define VERMELHO 1
#define PRETO 0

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
    int cor;
    struct No* esquerda;
    struct No* direita;
    struct No* pai;
} No;

typedef struct {
    No* raiz;
    No* nulo;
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

int inicializar(Ranking* ranking) {
    ranking->nulo = (No*) malloc(sizeof(No));
    
    if (ranking->nulo == NULL) {
        printf("ERRO: Falha ao alocar no sentinela.\n");
        return 0;
    }

    ranking->nulo->cor = PRETO;
    ranking->nulo->esquerda = ranking->nulo;
    ranking->nulo->direita = ranking->nulo;
    ranking->nulo->pai = ranking->nulo;

    ranking->raiz = ranking->nulo;
    ranking->rotacoes = 0;
    ranking->quantidade = 0;
    
    return 1;
}

No* criarNo(Ranking* ranking, Jogador jogador) {
    No* novo = (No*) malloc(sizeof(No));
    
    if (novo == NULL) {
        printf("ERRO: Falha ao alocar no.\n");
        return NULL;
    }

    novo->jogador = jogador;
    novo->cor = VERMELHO;
    novo->esquerda = ranking->nulo;
    novo->direita = ranking->nulo;
    novo->pai = ranking->nulo;

    return novo;
}

No* buscarNo(Ranking* ranking, Jogador jogador) {
    No* atual = ranking->raiz;

    while (atual != ranking->nulo) {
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

    return ranking->nulo;
}

Jogador* buscarPorNome(Ranking* ranking, No* no, const char* nome) {
    if (no == ranking->nulo) {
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

void rotacaoEsquerda(Ranking* ranking, No* x) {
    ranking->rotacoes++;

    No* y = x->direita;

    x->direita = y->esquerda;

    if (y->esquerda != ranking->nulo) {
        y->esquerda->pai = x;
    }

    y->pai = x->pai;

    if (x->pai == ranking->nulo) {
        ranking->raiz = y;
    } else if (x == x->pai->esquerda) {
        x->pai->esquerda = y;
    } else {
        x->pai->direita = y;
    }

    y->esquerda = x;
    x->pai = y;
}

void rotacaoDireita(Ranking* ranking, No* y) {
    ranking->rotacoes++;

    No* x = y->esquerda;

    y->esquerda = x->direita;

    if (x->direita != ranking->nulo) {
        x->direita->pai = y;
    }

    x->pai = y->pai;

    if (y->pai == ranking->nulo) {
        ranking->raiz = x;
    } else if (y == y->pai->direita) {
        y->pai->direita = x;
    } else {
        y->pai->esquerda = x;
    }

    x->direita = y;
    y->pai = x;
}

void corrigirInsercao(Ranking* ranking, No* no) {
    while (no->pai->cor == VERMELHO) {
        if (no->pai == no->pai->pai->esquerda) {
            No* tio = no->pai->pai->direita;

            if (tio->cor == VERMELHO) {
                no->pai->cor = PRETO;
                tio->cor = PRETO;
                no->pai->pai->cor = VERMELHO;
                no = no->pai->pai;
            } else {
                if (no == no->pai->direita) {
                    no = no->pai;
                    rotacaoEsquerda(ranking, no);
                }

                no->pai->cor = PRETO;
                no->pai->pai->cor = VERMELHO;
                rotacaoDireita(ranking, no->pai->pai);
            }
        } else {
            No* tio = no->pai->pai->esquerda;

            if (tio->cor == VERMELHO) {
                no->pai->cor = PRETO;
                tio->cor = PRETO;
                no->pai->pai->cor = VERMELHO;
                no = no->pai->pai;
            } else {
                if (no == no->pai->esquerda) {
                    no = no->pai;
                    rotacaoDireita(ranking, no);
                }

                no->pai->cor = PRETO;
                no->pai->pai->cor = VERMELHO;
                rotacaoEsquerda(ranking, no->pai->pai);
            }
        }
    }

    ranking->raiz->cor = PRETO;
}

void inserir(Ranking* ranking, Jogador jogador) {
    if (buscarNo(ranking, jogador) != ranking->nulo) {
        return;
    }

    No* novo = criarNo(ranking, jogador);
    
    if (novo == NULL) {
        return;
    }
    
    No* pai = ranking->nulo;
    No* atual = ranking->raiz;

    while (atual != ranking->nulo) {
        pai = atual;

        if (compJogadores(novo->jogador, atual->jogador) < 0) {
            atual = atual->esquerda;
        } else {
            atual = atual->direita;
        }
    }

    novo->pai = pai;

    if (pai == ranking->nulo) {
        ranking->raiz = novo;
    } else if (compJogadores(novo->jogador, pai->jogador) < 0) {
        pai->esquerda = novo;
    } else {
        pai->direita = novo;
    }

    corrigirInsercao(ranking, novo);
    ranking->quantidade++;
}

No* menorNo(Ranking* ranking, No* no) {
    while (no->esquerda != ranking->nulo) {
        no = no->esquerda;
    }

    return no;
}

void transplantar(Ranking* ranking, No* antigo, No* novo) {
    if (antigo->pai == ranking->nulo) {
        ranking->raiz = novo;
    } else if (antigo == antigo->pai->esquerda) {
        antigo->pai->esquerda = novo;
    } else {
        antigo->pai->direita = novo;
    }

    novo->pai = antigo->pai;
}

void corrigirRemocao(Ranking* ranking, No* x) {
    while (x != ranking->raiz && x->cor == PRETO) {
        if (x == x->pai->esquerda) {
            No* irmao = x->pai->direita;

            if (irmao->cor == VERMELHO) {
                irmao->cor = PRETO;
                x->pai->cor = VERMELHO;
                rotacaoEsquerda(ranking, x->pai);
                irmao = x->pai->direita;
            }

            if (irmao->esquerda->cor == PRETO && irmao->direita->cor == PRETO) {
                irmao->cor = VERMELHO;
                x = x->pai;
            } else {
                if (irmao->direita->cor == PRETO) {
                    irmao->esquerda->cor = PRETO;
                    irmao->cor = VERMELHO;
                    rotacaoDireita(ranking, irmao);
                    irmao = x->pai->direita;
                }

                irmao->cor = x->pai->cor;
                x->pai->cor = PRETO;
                irmao->direita->cor = PRETO;
                rotacaoEsquerda(ranking, x->pai);
                x = ranking->raiz;
            }
        } else {
            No* irmao = x->pai->esquerda;

            if (irmao->cor == VERMELHO) {
                irmao->cor = PRETO;
                x->pai->cor = VERMELHO;
                rotacaoDireita(ranking, x->pai);
                irmao = x->pai->esquerda;
            }

            if (irmao->direita->cor == PRETO && irmao->esquerda->cor == PRETO) {
                irmao->cor = VERMELHO;
                x = x->pai;
            } else {
                if (irmao->esquerda->cor == PRETO) {
                    irmao->direita->cor = PRETO;
                    irmao->cor = VERMELHO;
                    rotacaoEsquerda(ranking, irmao);
                    irmao = x->pai->esquerda;
                }

                irmao->cor = x->pai->cor;
                x->pai->cor = PRETO;
                irmao->esquerda->cor = PRETO;
                rotacaoDireita(ranking, x->pai);
                x = ranking->raiz;
            }
        }
    }

    x->cor = PRETO;
    ranking->nulo->cor = PRETO;
}

void removerNo(Ranking* ranking, No* z) {
    No* y = z;
    No* x;
    int corOriginalY = y->cor;

    if (z->esquerda == ranking->nulo) {
        x = z->direita;
        transplantar(ranking, z, z->direita);
    } else if (z->direita == ranking->nulo) {
        x = z->esquerda;
        transplantar(ranking, z, z->esquerda);
    } else {
        y = menorNo(ranking, z->direita);
        corOriginalY = y->cor;
        x = y->direita;

        if (y->pai == z) {
            x->pai = y;
        } else {
            transplantar(ranking, y, y->direita);
            y->direita = z->direita;
            y->direita->pai = y;
        }

        transplantar(ranking, z, y);

        y->esquerda = z->esquerda;
        y->esquerda->pai = y;
        y->cor = z->cor;
    }

    free(z);

    if (corOriginalY == PRETO) {
        corrigirRemocao(ranking, x);
    }
}

void remover(Ranking* ranking, Jogador jogador) {
    No* no = buscarNo(ranking, jogador);

    if (no == ranking->nulo) {
        return;
    }

    removerNo(ranking, no);
    ranking->quantidade--;
}

void buscarPorPontuacaoEImprimir(Ranking* ranking, No* no, int pontuacao, int* encontrados) {
    if (no == ranking->nulo) return;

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
    if (no == ranking->nulo) return;

    liberarNos(ranking, no->esquerda);
    liberarNos(ranking, no->direita);
    free(no);
}

void liberar(Ranking* ranking) {
    liberarNos(ranking, ranking->raiz);
    free(ranking->nulo);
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
        printf("ERRO: Falha ao alocar vetor de jogadores ativos.\n");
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
    if (no == ranking->nulo || *quantidade >= 5) {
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

    if (!inicializar(&ranking)) {
        return 1;
    }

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