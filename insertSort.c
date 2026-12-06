#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NOME 100
#define NUM_EXECUCOES 100


void adicionarNomes(char ***nomes, int *n);
int lerNomes(const char *nomeArquivo, char ***nomes);
void arquivoOrdenado(const char *nomeArquivo, char **nomes, int n);
void liberarMemoria(char **nomes, int n);
void insertionSort(char **nomes, int n);
void insertionSortD(char **nomes, int n);





// Função de adicionar nomes
void adicionarNomes(char ***nomes, int *n) {
    // Realoca memória para novo nome
    *nomes = realloc(*nomes, (*n + 1) * sizeof(char *));
    if (*nomes == NULL) {
        fprintf(stderr, "Erro ao alocar memória.\n");
        exit(EXIT_FAILURE);
    }
    // Alocando memória para o novo nome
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

    // Laço para ler as linhas do arquivo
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

    // Grava cada nome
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

// Função insertionSort
void insertionSort(char **nomes, int n) {
    int i, j;
    char *aux;


    for (i = 1; i < n; i++) {
        aux = nomes[i];
        j = i - 1;

        while (j >= 0 && strcmp(nomes[j], aux) > 0) {
            nomes[j + 1] = nomes[j];
            j--;

        }
        nomes[j + 1] = aux;

    }
}

// Função insertionSortDecrescente
void insertionSortD(char **nomes, int n) {
    int i, j;
    char *aux;


    for (i = 1; i < n; i++) {
        aux = nomes[i];
        j = i - 1;

        while (j >= 0 && strcmp(nomes[j], aux) < 0) {
            nomes[j + 1] = nomes[j];
            j--;

        }
        nomes[j + 1] = aux;

    }
}

// Iniciando o main()
int main() {
    char **nomes = NULL;
    int n = 0;
    char continuar;

    do {
        int item;

        // Laço para chamar o arquivo
        do {
            printf("\nOrdenando nomes com Insertion Sort.\n");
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

        // Ponteiro dos arquivos
        const char *nomeArquivo;
        switch (item) {
            case 1: nomeArquivo = "nomes_10.txt"; break;
            case 2: nomeArquivo = "nomes_100.txt"; break;
            case 3: nomeArquivo = "nomes_500.txt"; break;
            case 4: nomeArquivo = "nomes_10000.txt"; break;
        }

        // Ler arquivos
        n = lerNomes(nomeArquivo, &nomes);

        // Função de adicionar mais nomes ao arquivo
        char escolha;
        do {
            printf("Deseja adicionar mais nomes? (s/n): ");
            scanf(" %c", &escolha);
            if (escolha == 's') {
                adicionarNomes(&nomes, &n);
            }
        } while (escolha == 's');





        // Iniciando função do relógio
        insertionSort(nomes, n);
        clock_t inicioCrescente = clock();
        insertionSort(nomes, n);
        clock_t fimCrescente = clock();
        double tempoCrescente = ((double)(fimCrescente - inicioCrescente)) / CLOCKS_PER_SEC;



        // Tempo médio do melhor caso
        double tempoTotalMelhorCaso = 0.0; // Acumulador de tempo total.
        for (int i = 0; i < NUM_EXECUCOES; i++) {
            insertionSort(nomes, n); // Executa o algoritmo para calcular o tempo médio.
            clock_t inicioExecucao = clock();
            insertionSort(nomes, n);
            clock_t fimExecucao = clock();
            tempoTotalMelhorCaso += ((double)(fimExecucao - inicioExecucao)) / CLOCKS_PER_SEC; // Acumula o tempo.
        }
        double tempoMedioMelhorCaso = tempoTotalMelhorCaso / NUM_EXECUCOES; // Calcula o tempo médio.





        // Ordenação decrescente
        insertionSortD(nomes, n);
        clock_t inicioDecrescente = clock();
        insertionSort(nomes, n);
        clock_t fimDecrescente = clock();
        double tempoDecrescente = ((double)(fimDecrescente - inicioDecrescente)) / CLOCKS_PER_SEC;



        // Tempo médio do pior caso
        double tempoTotalPiorCaso = 0.0; // Acumulador de tempo total.
        for (int i = 0; i < NUM_EXECUCOES; i++) {
            insertionSortD(nomes, n); // Executa o algoritmo para o pior caso.
            clock_t inicioExecucaoP = clock();
            insertionSort(nomes, n);
            clock_t fimExecucaoP = clock();
            tempoTotalPiorCaso += ((double)(fimExecucaoP - inicioExecucaoP)) / CLOCKS_PER_SEC; // Acumula o tempo.
        }
        double tempoMedioPiorCaso = tempoTotalPiorCaso / NUM_EXECUCOES; // Calcula o tempo médio.



        printf("\nVisualizacao de Melhor, Pior e Tempo medio\n");
        printf("\nMelhor Tempo: %.15f segundos\n", tempoCrescente);
        printf("Tempo Medio: %.15f segundos\n", tempoMedioMelhorCaso);
        printf("\nPior Tempo: %.15f segundos\n",tempoDecrescente);
        printf("Tempo medio: %.15f segundos\n", tempoMedioPiorCaso);


        // Salvar arquivo ordenado
        insertionSort(nomes, n);
        arquivoOrdenado("nomes_ordenados_crescente.txt", nomes, n);



        // Salvar arquivo ordenado decrescente
        insertionSortD(nomes, n);
        arquivoOrdenado("nomes_ordenados_decrescente.txt", nomes, n);




        // Libera espaço de memória
        liberarMemoria(nomes, n);

        // Pergunta se deseja escolher outra quantidade de nomes
        printf("\nDeseja escolher outra quantidade de nomes? (s/n): ");
        scanf(" %c", &continuar);
        nomes = NULL;

    } while (continuar == 's');

    return 0;
}
