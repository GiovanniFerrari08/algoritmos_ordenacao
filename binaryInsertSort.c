#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NOME 100
#define NUM_EXECUCOES 100





// Função de adicionar nomes
void adicionarNomes(char ***nomes, int *n) {
    *nomes = realloc(*nomes, (*n + 1) * sizeof(char *));
    if (*nomes == NULL) {
        fprintf(stderr, "Erro ao alocar memória.\n");
        exit(EXIT_FAILURE);
    }
    (*nomes)[*n] = malloc(MAX_NOME * sizeof(char));
    printf("Digite o nome a ser adicionado: ");
    scanf(" %[^\n]", (*nomes)[*n]);
    (*n)++;
}

// Função para ler arquivo
int lerNomes(const char *nomeArquivo, char ***nomes) {
    FILE *file = fopen(nomeArquivo, "r");
    if (!file) {
        printf("Erro ao abrir o arquivo %s\n", nomeArquivo);
        return 0;
    }

    int n = 0;
    char buffer[MAX_NOME];

    while (fgets(buffer, MAX_NOME, file)) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove o caractere de nova linha
        *nomes = realloc(*nomes, (n + 1) * sizeof(char *));
        if (*nomes == NULL) {
            fprintf(stderr, "Erro ao alocar memória\n");
            exit(EXIT_FAILURE);
        }
        (*nomes)[n] = malloc(MAX_NOME * sizeof(char));
        strcpy((*nomes)[n], buffer);
        n++;
    }
    fclose(file);
    return n;
}

// Função para gravar os nomes em um novo arquivo ordenado
void arquivoOrdenado(const char *nomeArquivo, char **nomes, int n) {
    FILE *file = fopen(nomeArquivo, "w");
    if (!file) {
        fprintf(stderr, "Erro ao abrir o arquivo %s\n", nomeArquivo);
        return;
    }

    for (int i = 0; i < n; i++) {
        fprintf(file, "%s\n", nomes[i]);
    }

    fclose(file);
}

// Função de liberar memória
void liberarMemoria(char **nomes, int n) {
    for (int m = 0; m < n; m++) {
        free(nomes[m]);
    }
    free(nomes);
}

// Função para buscar a posição de inserção usando busca binária
int buscaBinaria(char **nomes, int n, char *nome) {
    int esquerda = 0, direita = n - 1;
    while (esquerda <= direita) {
        int meio = esquerda + (direita - esquerda) / 2;
        if (strcmp(nomes[meio], nome) < 0) {
            esquerda = meio + 1;
        } else {
            direita = meio - 1;
        }
    }
    return esquerda;
}



// Função Binary Insertion Sort
void binaryInsertionSort(char **nomes, int n) {
    int i, j;
    char *aux;


    for (i = 1; i < n; i++) {
        aux = nomes[i];
        // Encontra a posição de inserção usando busca binária
        j = buscaBinaria(nomes, i, aux);

        // Move os elementos para a direita
        for (int k = i; k > j; k--) {
            nomes[k] = nomes[k - 1];
        }
        nomes[j] = aux; // Insere o elemento na posição correta

    }
}


int buscaBinariaD(char **nomes, int n, char *nome) {
    int esquerda = 0, direita = n - 1;
    while (esquerda <= direita) {
        int meio = esquerda + (direita - esquerda) / 2;
        // Alterar a comparação para ordem decrescente
        if (strcmp(nomes[meio], nome) > 0) {
            esquerda = meio + 1; // Procura à direita se o meio for maior
        } else {
            direita = meio - 1; // Procura à esquerda se o meio for menor ou igual
        }
    }
    return esquerda; // Retorna a posição de inserção
}


// Função Binary Insertion Sort Decrescente
void binaryInsertionSortD(char **nomes, int n) {
    int i, j;
    char *aux;


    for (i = 1; i < n; i++) {
        aux = nomes[i];
        // Encontra a posição de inserção usando busca binária
        j = buscaBinariaD(nomes, i, aux);

        // Move os elementos para a direita
        for (int k = i; k > j; k--) {
            nomes[k] = nomes[k - 1];
        }
        nomes[j] = aux; // Insere o elemento na posição correta

    }
}

// Iniciando o main()
int main() {
    char continuar;
    char **nomes = NULL;
    int n = 0;

    do{
            int item;
    do {
        printf("\nOrdenando nomes com Binary Insertion Sort.\n");
        printf("\nEscolha um item com a quantidade de nomes para ordenar:\n");
        printf("1. 10 Nomes\n");
        printf("2. 100 Nomes\n");
        printf("3. 500 Nomes\n");
        printf("4. 10.000 Nomes\n");
        printf("\nEscolha um item: ");
        scanf("%d", &item);

        if (item < 1 || item > 4) {
            printf("Opcao invalida.\n");
        }
    } while (item < 1 || item > 4);

    const char *nomeArquivo;
    switch (item) {
        case 1: nomeArquivo = "nomes_10.txt"; break;
        case 2: nomeArquivo = "nomes_100.txt"; break;
        case 3: nomeArquivo = "nomes_500.txt"; break;
        case 4: nomeArquivo = "nomes_10000.txt"; break;
    }

    n = lerNomes(nomeArquivo, &nomes);

    char escolha;
    do {
        printf("Deseja adicionar mais nomes? (s/n): ");
        scanf(" %c", &escolha);
        if (escolha == 's') {
            adicionarNomes(&nomes, &n);
        }
    } while (escolha == 's');





    // Iniciando função do relógio
    binaryInsertionSort(nomes, n);
    clock_t inicioAtual = clock();
    binaryInsertionSort(nomes, n);
    clock_t fimAtual = clock();
    double tempoMelhorCaso = ((double)(fimAtual - inicioAtual)) / CLOCKS_PER_SEC;


    // Tempo médio do melhor caso
    double tempoTotalMelhorCaso = 0.0; // Acumulador de tempo total.
    for (int i = 0; i < NUM_EXECUCOES; i++) {
        binaryInsertionSort(nomes, n); // Executa o algoritmo para calcular o tempo médio.
        clock_t inicioExecucao = clock();
        binaryInsertionSort(nomes, n);
        clock_t fimExecucao = clock();
        tempoTotalMelhorCaso += ((double)(fimExecucao - inicioExecucao)) / CLOCKS_PER_SEC; // Acumula o tempo.
    }
    double tempoMedioMelhorCaso = tempoTotalMelhorCaso / NUM_EXECUCOES; // Calcula o tempo médio.



    binaryInsertionSortD(nomes, n);
    clock_t inicioAtualP = clock();
    binaryInsertionSort(nomes, n);
    clock_t fimAtualP = clock();
    double tempoPior = ((double)(fimAtualP - inicioAtualP)) / CLOCKS_PER_SEC;

    // Tempo médio do pior caso
    double tempoTotalPiorCaso = 0.0; // Acumulador de tempo total.
    for (int i = 0; i < NUM_EXECUCOES; i++) {
        binaryInsertionSortD(nomes, n); // Executa o algoritmo para o pior caso.
        clock_t inicioExecucaoP = clock();
        binaryInsertionSort(nomes, n);
        clock_t fimExecucaoP = clock();
        tempoTotalPiorCaso += ((double)(fimExecucaoP - inicioExecucaoP)) / CLOCKS_PER_SEC; // Acumula o tempo.
    }
    double tempoMedioPiorCaso = tempoTotalPiorCaso / NUM_EXECUCOES; // Calcula o tempo médio.



    printf("\nMelhor Tempo: %.15f segundos\n", tempoMelhorCaso);
    printf("Tempo Medio: %.15f segundos\n", tempoMedioMelhorCaso);
    printf("\nPior Tempo: %.15f segundos\n", tempoPior) ;
    printf("Tempo medio: %.15f segundos\n", tempoMedioPiorCaso);




    // Salvar arquivo ordenado
    binaryInsertionSort(nomes, n);
    arquivoOrdenado("nomes_ordenados_crescente.txt", nomes, n);

    binaryInsertionSortD(nomes, n);
    arquivoOrdenado("nomes_ordenados_decrescente.txt", nomes, n);

    // Libera espaço de memória
    liberarMemoria(nomes, n);

    printf("\nDeseja escolher outra quantidade de nomes? (s/n): ");
        scanf(" %c", &continuar);
        nomes = NULL;


}while (continuar == 's');


    return 0;
}
