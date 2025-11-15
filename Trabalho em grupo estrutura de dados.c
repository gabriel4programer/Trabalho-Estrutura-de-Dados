#include <stdio.h> // Biblioteca para entrada e saida de dados
#include <stdlib.h> // Biblioteca para alocação de Memoria e tals
#include <string.h> // Biblioteca para Manipular as strings
#include <locale.h> // Biblioteca para interpretar UTF-8


// -----------------------------------------------------
// Funcao: limpar_buffer
// Remove caracteres restantes no buffer apos leituras.
// -----------------------------------------------------

void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

// -----------------------------------------------------
// Funcao: ler_char_seguro
// -----------------------------------------------------

char ler_char_seguro() {
    char c = getchar();

    // Ignora ENTER
    while (c == '\n' || c == '\r') {
        c = getchar();
    }

    // Limpa qualquer sobra de bytes
    limpar_buffer();
    return c;
}


// -----------------------------------------------------
// Funcao: imprimir_vetor
// -----------------------------------------------------


void imprimir_vetor(int *v, int n) {
    printf("[ ");
    for (int i = 0; i < n; i++) {
        printf("%d ", v[i]);
    }
    printf("]\n");
}

// -----------------------------------------------------
// Funcao: bubble_sort
// -----------------------------------------------------

void bubble_sort(int *v, int n) {
    int temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (v[j] > v[j+1]) {
                // troca os elementos
                temp = v[j];
                v[j] = v[j+1];
                v[j+1] = temp;
            }
        }
    }
}


// -----------------------------------------------------
// Funcao: insertion_sort
// -----------------------------------------------------

void insertion_sort(int *v, int n) {
    int chave, j;

    for (int i = 1; i < n; i++) {
        chave = v[i];
        j = i - 1;

        // desloca os maiores para direita
        while (j >= 0 && v[j] > chave) {
            v[j+1] = v[j];
            j--;
        }

        // insere a chave na posicao correta
        v[j+1] = chave;
    }
}

// -----------------------------------------------------
// Funcao: recomecar
// Retorna 1 para continuar, 0 para sair.
// -----------------------------------------------------

int recomecar() {
    printf("\nDeseja realizar outro teste? (s/n): ");
    char c = ler_char_seguro();
    return (c == 's' || c == 'S');
}


// -----------------------------------------------------
// Funcao principal (main)
// Controla o menu, alocacao dinamica, leitura do vetor.
// -----------------------------------------------------


int main() {
    setlocale(LC_ALL, "");  // apenas para exibicao padrao

    int *vetor = NULL;
    int n, opcao;

    do {
        // Menu principal
        printf("\n==============================\n");
        printf("        TESTE DE ORDENACAO    \n");
        printf("==============================\n");
        printf("1 - Bubble Sort\n");
        printf("2 - Insertion Sort\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        
        scanf("%d", &opcao);
        limpar_buffer();

        // Finaliza programa
        if (opcao == 0) {
            printf("Encerrando...\n");
            break;
        }

        // Verifica opcao valida
        if (opcao != 1 && opcao != 2) {
            printf("Opcao invalida!\n");
            continue;
        }

        // Quantidade de elementos
        printf("\nQuantos elementos deseja ordenar? ");
        scanf("%d", &n);
        limpar_buffer();

        if (n <= 0) {
            printf("Tamanho invalido.\n");
            continue;
        }


        // -------------------------------------------------
        // ALOCACAO DINAMICA DO VETOR
        // -------------------------------------------------


        vetor = (int*) malloc(n * sizeof(int));
        if (vetor == NULL) {
            printf("Erro ao alocar memoria!\n");
            exit(1);
        }

        // Leitura dos valores do vetor
        printf("\nDigite os %d valores:\n", n);
        for (int i = 0; i < n; i++) {
            printf("Elemento %d: ", i);
            scanf("%d", &vetor[i]);
        }

        printf("\nVetor inicial: ");
        imprimir_vetor(vetor, n);


        // -------------------------------------------------
        // Escolha do algoritmo
        // -------------------------------------------------


        if (opcao == 1) {
            bubble_sort(vetor, n);
            printf("\nBubble Sort executado.\n");
            printf("O algoritmo ordena trocando elementos vizinhos fora de ordem.\n");
        } 
        else {
            insertion_sort(vetor, n);
            printf("\nInsertion Sort executado.\n");
            printf("O algoritmo insere cada elemento na posicao correta da parte ordenada.\n");
        }

        printf("\nVetor final ordenado: ");
        imprimir_vetor(vetor, n);

        // Libera memoria apos uso
        free(vetor);
        vetor = NULL;

    } while (recomecar());

    printf("\nPrograma finalizado.\n");
    return 0;
}
