#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> // Biblioteca para medir tempo.

#define MAX_NOME 100          // Define o tamanho máximo de um nome que o usuário escolher.
#define NUM_EXECUCOES 100     // Define o número de execuções para calcular o tempo médio.

// Declaração de funções
void heapify(char **nomes, int n, int i, int ordem); // Função para manter a propriedade de heap.
void heapsort(char **nomes, int n);       // Função para ordenar nomes usando Heapsort.
void heapsortDecrescente(char **nomes, int n); // Função para ordenar nomes em ordem decrescente.
void adicionarNome(char ***nomes, int *n); // Função para adicionar um nome à lista.
int lerNomesDoArquivo(const char *nomeArquivo, char ***nomes); // Função para ler nomes de um arquivo.
void gravarNomesOrdenados(const char *nomeArquivo, char **nomes, int n); // Função para gravar nomes ordenados em um arquivo.
void liberarMemoria(char **nomes, int n); // Função para liberar a memória alocada para os nomes.

int main() {
    char **nomes = NULL;   // Inicializa um ponteiro duplo para armazenar os nomes.
    int n = 0;             // Contador para o número de nomes.
    char continuar;        // Variável para verificar se o usuário deseja continuar.

    do {
        int item;          // Variável para a escolha do usuário sobre a quantidade de nomes.
        do {
            // Menu para o usuário escolher a quantidade de nomes a ordenar.
            printf("\nOrdenando nomes com Heapsort\n");
            printf("\nEscolha um item com a quantidade de nomes para ordenar:\n");
            printf("1. 10 Nomes\n");
            printf("2. 100 Nomes\n");
            printf("3. 500 Nomes\n");
            printf("4. 10.000 Nomes\n");
            printf("\nEscolha um item: ");
            scanf("%d", &item); // Lê a escolha do usuário.

            // Verifica se a escolha é válida.
            if (item < 1 || item > 4) {
                printf("Opcao invalida. Tente novamente.\n");
            }
        } while (item < 1 || item > 4); // Loop até uma escolha válida.

        // Dependendo da escolha do usuário, um arquivo correspondente é selecionado para leitura.
        const char *nomeArquivo;
        switch (item) {
            case 1: nomeArquivo = "nomes_10.txt"; break;
            case 2: nomeArquivo = "nomes_100.txt"; break;
            case 3: nomeArquivo = "nomes_500.txt"; break;
            case 4: nomeArquivo = "nomes_10000.txt"; break;
        }

        // Lê os nomes do arquivo selecionado e armazena-os na memória dinâmica.
        n = lerNomesDoArquivo(nomeArquivo, &nomes);

        char escolha; // Variável para verificar se o usuário deseja adicionar mais nomes.
        printf("Deseja adicionar mais nomes? (s/n): ");
        scanf(" %c", &escolha);

        // Enquanto o usuário quiser adicionar nomes, solicita a entrada de novos nomes.
        while (escolha == 's') {
            adicionarNome(&nomes, &n); // Adiciona um novo nome.
            printf("Deseja adicionar mais nomes? (s/n): ");
            scanf(" %c", &escolha);
        }

        // Tempo para ordenar os nomes no melhor caso (números já ordenados) é medido.
        heapsort(nomes, n);
        clock_t inicioMelhorCaso = clock(); // Início
        heapsort(nomes, n);                  // Executa o algoritmo de ordenação.
        clock_t fimMelhorCaso = clock();     // Fim
        double tempoMelhorCaso = ((double)(fimMelhorCaso - inicioMelhorCaso)) / CLOCKS_PER_SEC; // Calcula o tempo gasto.

        // Tempo médio do melhor caso
        double tempoTotalMelhorCaso = 0.0; // Acumulador de tempo total.
        for (int i = 0; i < NUM_EXECUCOES; i++) {
            heapsort(nomes, n); // Executa o algoritmo para calcular o tempo médio.
            clock_t inicioExecucao = clock();
            heapsort(nomes, n);
            clock_t fimExecucao = clock();
            tempoTotalMelhorCaso += ((double)(fimExecucao - inicioExecucao)) / CLOCKS_PER_SEC; // Acumula o tempo.
        }
        double tempoMedioMelhorCaso = tempoTotalMelhorCaso / NUM_EXECUCOES; // Calcula o tempo médio.

        // Tempo do pior caso (números ordenados em ordem decrescente)
        heapsortDecrescente(nomes, n); // Ordena em ordem decrescente.
        clock_t inicioPiorCaso = clock(); // Início da contagem do tempo.
        heapsort(nomes, n); // Executa o algoritmo de ordenação novamente.
        clock_t fimPiorCaso = clock(); // Fim da contagem do tempo.
        double tempoPiorCaso = ((double)(fimPiorCaso - inicioPiorCaso)) / CLOCKS_PER_SEC; // Calcula o tempo gasto.

        // Tempo médio do pior caso
        double tempoTotalPiorCaso = 0.0; // Acumulador de tempo total.
        for (int i = 0; i < NUM_EXECUCOES; i++) {
            heapsortDecrescente(nomes, n); // Executa o algoritmo para o pior caso.
            clock_t inicioExecucaoP = clock();
            heapsort(nomes, n);
            clock_t fimExecucaoP = clock();
            tempoTotalPiorCaso += ((double)(fimExecucaoP - inicioExecucaoP)) / CLOCKS_PER_SEC; // Acumula o tempo.
        }
        double tempoMedioPiorCaso = tempoTotalPiorCaso / NUM_EXECUCOES; // Calcula o tempo médio.

        // Exibe os tempos para o usuário
        printf("\nVisualizacao de Melhor, Pior e Tempo medio\n");
        printf("\nMelhor Tempo: %.15f segundos\n", tempoMelhorCaso);
        printf("Tempo Medio: %.15f segundos\n", tempoMedioMelhorCaso);
        printf("\nPior Tempo: %.15f segundos\n", tempoPiorCaso);
        printf("Tempo medio: %.15f segundos\n", tempoMedioPiorCaso);

        // Grava os nomes ordenados em um arquivo
        heapsort(nomes, n); // Ordena os nomes em ordem crescente antes de gravar

        gravarNomesOrdenados("nomes_ordenados_crescente.txt", nomes, n);

        // Reordena os nomes em ordem decrescente para gravar no arquivo correspondente.
        heapsortDecrescente(nomes, n);
        gravarNomesOrdenados("nomes_ordenados_decrescente.txt", nomes, n); // Grava os nomes ordenados em ordem decrescente

        liberarMemoria(nomes, n); // Libera a memória alocada para os nomes.

        // Pergunta se o usuário deseja realizar outra operação
        printf("\nDeseja escolher outra quantidade de nomes? (s/n): ");
        scanf(" %c", &continuar);
        nomes = NULL; // Reinicia o ponteiro para evitar acesso à memória liberada.

    } while (continuar == 's'); // Continua enquanto o usuário desejar.

    return 0; // Finaliza o programa.
}

// Função para manter a propriedade de heap.
void heapify(char **nomes, int n, int i, int ordem) {
    int maior = i; // Inicializa o maior como raiz.
    int esquerda = 2 * i + 1; // Índice do filho esquerdo.
    int direita = 2 * i + 2; // Índice do filho direito.

    // Verifica se o filho esquerdo existe e é maior que a raiz.
    if (ordem == 1) { // Ordem crescente
        if (esquerda < n && strcmp(nomes[esquerda], nomes[maior]) > 0)
            maior = esquerda;
        if (direita < n && strcmp(nomes[direita], nomes[maior]) > 0)
            maior = direita;
    } else { // Ordem decrescente
        if (esquerda < n && strcmp(nomes[esquerda], nomes[maior]) < 0)
            maior = esquerda;
        if (direita < n && strcmp(nomes[direita], nomes[maior]) < 0)
            maior = direita;
    }

    // Se o maior não for a raiz, troca e continua o heapify.
    if (maior != i) {
        char *temp = nomes[i]; // Armazena a raiz temporariamente.
        nomes[i] = nomes[maior]; // Move o maior para a raiz.
        nomes[maior] = temp; // Completa a troca.

        // Chama heapify na árvore afetada.
        heapify(nomes, n, maior, ordem);
    }
}

// Função para ordenar nomes usando Heapsort.
void heapsort(char **nomes, int n) {
    // Constrói o heap (rearranja o array).
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(nomes, n, i, 1); // Ordem crescente

    // Extrai elementos do heap um a um.
    for (int i = n - 1; i > 0; i--) {
        char *temp = nomes[0]; // Armazena a raiz temporariamente.
        nomes[0] = nomes[i]; // Move o elemento atual para a raiz.
        nomes[i] = temp; // Completa a troca.
        heapify(nomes, i, 0, 1); // Chama heapify na raiz.
    }
}

// Função para ordenar nomes em ordem decrescente.
void heapsortDecrescente(char **nomes, int n) {
    // Constrói o heap (rearranja o array).
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(nomes, n, i, 0); // Ordem decrescente

    // Extrai elementos do heap um a um.
    for (int i = n - 1; i > 0; i--) {
        char *temp = nomes[0]; // Armazena a raiz temporariamente.
        nomes[0] = nomes[i]; // Move o elemento atual para a raiz.
        nomes[i] = temp; // Completa a troca.
        heapify(nomes, i, 0, 0); // Chama heapify na raiz.
    }
}

// Função para adicionar um nome à lista.
void adicionarNome(char ***nomes, int *n) {
    (*n)++; // Aumenta o número de nomes.
    *nomes = realloc(*nomes, (*n) * sizeof(char *)); // Realoca memória.
    (*nomes)[*n - 1] = malloc(MAX_NOME * sizeof(char)); // Aloca memória para o novo nome.
    printf("Digite o nome: ");
    scanf(" %[^\n]", (*nomes)[*n - 1]); // Lê o nome do usuário.
}

// Função para ler nomes de um arquivo.
int lerNomesDoArquivo(const char *nomeArquivo, char ***nomes) {
    FILE *file = fopen(nomeArquivo, "r"); // Abre o arquivo para leitura.
    if (!file) {
        printf("Erro ao abrir o arquivo %s\n", nomeArquivo);
        return 0; // Retorna 0 se não conseguir abrir o arquivo.
    }

    int n = 0; // Inicializa o contador de nomes.
    *nomes = NULL; // Inicializa o ponteiro de nomes.

    char linha[MAX_NOME]; // Buffer temporário para leitura de cada linha.
    while (fgets(linha, MAX_NOME, file)) { // Lê uma linha do arquivo.
        linha[strcspn(linha, "\n")] = 0; // Remove o caractere de nova linha.

        // Verifica se a linha não está vazia antes de armazená-la.
        if (linha[0] != '\0') {
            n++; // Conta o número de nomes.
            *nomes = realloc(*nomes, n * sizeof(char *)); // Realoca memória para o novo nome.
            (*nomes)[n - 1] = malloc((strlen(linha) + 1) * sizeof(char)); // Aloca memória exata para o novo nome.
            strcpy((*nomes)[n - 1], linha); // Copia o nome do buffer para a lista.
        }
    }

    fclose(file); // Fecha o arquivo.
    return n; // Retorna o número de nomes lidos.
}

// Função para gravar nomes ordenados em um arquivo.
void gravarNomesOrdenados(const char *nomeArquivo, char **nomes, int n) {
    FILE *file = fopen(nomeArquivo, "w"); // Abre o arquivo para gravação.
    if (!file) {
        printf("Erro ao abrir o arquivo %s\n", nomeArquivo);
        return; // Retorna se não conseguir abrir o arquivo.
    }
    for (int i = 0; i < n; i++) {
        fprintf(file, "%s\n", nomes[i]); // Grava cada nome no arquivo.
    }
    fclose(file); // Fecha o arquivo.
}

// Função para liberar a memória alocada para os nomes.
void liberarMemoria(char **nomes, int n) {
    for (int i = 0; i < n; i++) {
        free(nomes[i]); // Libera cada nome.
    }
    free(nomes); // Libera o ponteiro de nomes.
}
