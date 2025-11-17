#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Estrutura da lista simplesmente encadeada
typedef struct nodo {
    int valor;
    struct nodo *prox;
} Nodo;

// Cria nodo
Nodo* criar_nodo(int valor) {
    Nodo *n = (Nodo*) malloc(sizeof(Nodo));
    if (!n) {
        printf("Erro de memoria.\n");
        exit(1);
    }
    n->valor = valor;
    n->prox = NULL;
    return n;
}

// Insere no final
void inserir_fim(Nodo **lista, int valor) {
    Nodo *novo = criar_nodo(valor);

    if (*lista == NULL) {
        *lista = novo;
        return;
    }

    Nodo *temp = *lista;
    while (temp->prox != NULL) temp = temp->prox;
    temp->prox = novo;
}

// Copia lista
Nodo* copiar_lista(Nodo *orig) {
    Nodo *nova = NULL;

    while (orig != NULL) {
        inserir_fim(&nova, orig->valor);
        orig = orig->prox;
    }
    return nova;
}

// Imprime lista em 1 linha
void imprimir_linha(Nodo *lista) {
    while (lista != NULL) {
        printf("%d ", lista->valor);
        lista = lista->prox;
    }
}

// Libera memória
void liberar_lista(Nodo *lista) {
    Nodo *tmp;
    while (lista != NULL) {
        tmp = lista;
        lista = lista->prox;
        free(tmp);
    }
}

// Bubble Sort
void bubble_sort(Nodo *lista) {
    if (!lista) return;

    int trocou, temp;
    Nodo *atual;
    Nodo *ultimo = NULL;

    do {
        trocou = 0;
        atual = lista;

        while (atual->prox != ultimo) {
            if (atual->valor > atual->prox->valor) {
                temp = atual->valor;
                atual->valor = atual->prox->valor;
                atual->prox->valor = temp;
                trocou = 1;
            }
            atual = atual->prox;
        }

        ultimo = atual;

    } while (trocou);
}

// Insertion Sort
Nodo* insertion_sort(Nodo *lista) {
    Nodo *ordenada = NULL;

    while (lista != NULL) {
        Nodo *corr = lista;
        lista = lista->prox;

        if (ordenada == NULL || corr->valor < ordenada->valor) {
            corr->prox = ordenada;
            ordenada = corr;
        } else {
            Nodo *aux = ordenada;
            while (aux->prox != NULL && aux->prox->valor < corr->valor)
                aux = aux->prox;

            corr->prox = aux->prox;
            aux->prox = corr;
        }
    }

    return ordenada;
}

// Gera lista aleatória
Nodo* gerar_lista(int n) {
    Nodo *lista = NULL;

    for (int i = 0; i < n; i++) {
        inserir_fim(&lista, rand() % 10000 + 1);
    }

    return lista;
}

// Programa principal
int main() {
    srand(time(NULL));

    int n, opcao;

    printf("Digite o tamanho da lista: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Valor invalido.\n");
        return 0;
    }

    // GERA LISTA ORIGINAL UMA VEZ
    Nodo *lista_original = gerar_lista(n);

    printf("\nLISTA ORIGINAL:\n");
    imprimir_linha(lista_original);
    printf("\n");

    do {
        printf("\nTestar algoritmos:\n");
        printf("1 - Bubble Sort\n");
        printf("2 - Insertion Sort\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        if (opcao == 0) break;

        // Copiar lista original para ordenar
        Nodo *lista_teste = copiar_lista(lista_original);

        if (opcao == 1) {
            bubble_sort(lista_teste);
            printf("\nResultado (Bubble): ");
        }
        else if (opcao == 2) {
            lista_teste = insertion_sort(lista_teste);
            printf("\nResultado (Insertion): ");
        }
        else {
            printf("\nOpcao invalida.\n");
            liberar_lista(lista_teste);
            continue;
        }

        imprimir_linha(lista_teste);
        printf("\n");

        liberar_lista(lista_teste);

    } while (opcao != 0);

    liberar_lista(lista_original);

    return 0;
}
