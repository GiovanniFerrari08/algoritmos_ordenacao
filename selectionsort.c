#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>       // Biblioteca para medir tempo.

#define MAX_NOME 100          // Define o tamanho máximo de um nome que o usuário escolher.
#define NUM_EXECUCOES 100     // Define o número de execuções para calcular o tempo médio.

// Declaração de funções
void selectionSort(char **nomes, int n);                       // Função para ordenar nomes usando Selection Sort.
void selectionSortDecrescente(char **nomes, int n);           // Função para ordenar nomes em ordem decrescente.
void adicionarNome(char ***nomes, int *n);                     // Função para adicionar um nome à lista.
int lerNomesDoArquivo(const char *nomeArquivo, char ***nomes); // Função para ler nomes de um arquivo.
void gravarNomesOrdenados(const char *nomeArquivo, char **nomes, int n); // Função para gravar nomes ordenados em um arquivo.
void liberarMemoria(char **nomes, int n);                     // Função para liberar a memória alocada para os nomes.






int main() {
    char **nomes = NULL;   //Inicializa um ponteiro duplo para armazenar os nomes. Ele será usado para criar um array dinâmico de strings.
    int n = 0;             // Contador para o número de nomes.
    char continuar;        // Variável para verificar se o usuário deseja continuar.

    do {
        int item;          // Variável para a escolha do usuário sobre a quantidade de nomes.
        do {
            // Menu para o usuário escolher a quantidade de nomes a ordenar.
            printf("\nOrdenando nomes com SelectionSort\n");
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

        // Dependendo da escolha do usuário, um arquivo correspondente é selecionado para leitura. Os arquivos contêm listas de nomes que serão ordenados.
        const char *nomeArquivo;
        switch (item) {

            case 1: nomeArquivo = "nomes_10.txt";
            break;

            case 2: nomeArquivo = "nomes_100.txt";
            break;
            case 3: nomeArquivo = "nomes_500.txt";
            break;

            case 4: nomeArquivo = "nomes_10000.txt";
            break;
        }

        // Esta linha chama a função lerNomesDoArquivo, que lê os nomes do arquivo selecionado e armazena-os na memória dinâmica. O número de nomes lidos é armazenado em n.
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






        // O tempo para ordenar os nomes no melhor caso (números já ordenados) é medido. O tempo é armazenado em segundos.
        selectionSort(nomes, n);
        clock_t inicioMelhorCaso = clock(); // Início
        selectionSort(nomes, n);             // Executa o algoritmo de ordenação.
        clock_t fimMelhorCaso = clock();     // Fim
        double tempoMelhorCaso = ((double)(fimMelhorCaso - inicioMelhorCaso)) / CLOCKS_PER_SEC; // Calcula o tempo gasto.

        // Tempo médio do melhor caso
        double tempoTotalMelhorCaso = 0.0; // Acumulador de tempo total.
        for (int i = 0; i < NUM_EXECUCOES; i++) {
            selectionSort(nomes, n);
            clock_t inicioExecucao = clock();
            selectionSort(nomes, n); // Executa o algoritmo para calcular o tempo médio.
            clock_t fimExecucao = clock();
            tempoTotalMelhorCaso += ((double)(fimExecucao - inicioExecucao)) / CLOCKS_PER_SEC; // Acumula o tempo.
        }
        double tempoMedioMelhorCaso = tempoTotalMelhorCaso / NUM_EXECUCOES; // Calcula o tempo médio.





        // Tempo do pior caso (números ordenados em ordem decrescente)
        selectionSortDecrescente(nomes, n); // Ordena em ordem decrescente.
        clock_t inicioPiorCaso = clock(); // Início da contagem do tempo.
        selectionSort(nomes, n);           // Executa o algoritmo de ordenação novamente.
        clock_t fimPiorCaso = clock();     // Fim da contagem do tempo.
        double tempoPiorCaso = ((double)(fimPiorCaso - inicioPiorCaso)) / CLOCKS_PER_SEC; // Calcula o tempo gasto.

        // Tempo médio do pior caso
        double tempoTotalPiorCaso = 0.0; // Acumulador de tempo total.
        for (int i = 0; i < NUM_EXECUCOES; i++) {
            selectionSortDecrescente(nomes, n);
            clock_t inicioExecucaoP = clock();
            selectionSort(nomes, n); // Executa o algoritmo para o pior caso.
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


        // Grava os nomes ordenados em ordem crescente
        selectionSort(nomes, n); // Ordena os nomes em ordem crescente antes de gravar
        gravarNomesOrdenados("nomes_ordenados_crescente.txt", nomes, n);


        // Reordena os nomes em ordem decrescente para gravar no arquivo correspondente.
        selectionSortDecrescente(nomes, n);
        gravarNomesOrdenados("nomes_ordenados_decrescente.txt", nomes, n);// Grava os nomes ordenados em ordem decrescente


        liberarMemoria(nomes, n); // Libera a memória alocada para os nomes.

        // Pergunta se o usuário deseja realizar outra operação
        printf("\nDeseja escolher outra quantidade de nomes? (s/n): ");
        scanf(" %c", &continuar);
        nomes = NULL; // Reinicia o ponteiro para evitar acesso à memória liberada.

    } while (continuar == 's'); // Continua enquanto o usuário desejar.

    return 0; // Finaliza o programa.
}







// Função para ler nomes de um arquivo e armazená-los em um array dinâmico.
int lerNomesDoArquivo(const char *nomeArquivo, char ***nomes) {
    FILE *file = fopen(nomeArquivo, "r"); // Abre o arquivo no modo leitura.
    if (!file) { // Verifica se o arquivo foi aberto corretamente.
        printf("Erro ao abrir o arquivo %s\n", nomeArquivo);
        return 0; // Retorna 0 se houve erro ao abrir.
    }

    int n = 0; // Inicializa o contador de nomes.
    char buffer[MAX_NOME]; // Buffer para armazenar o nome lido.

    // Lê cada linha do arquivo
    while (fgets(buffer, MAX_NOME, file)) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove a nova linha ao final do nome.
        *nomes = realloc(*nomes, (n + 1) * sizeof(char *)); // Realoca memória para o array de nomes.
        if (*nomes == NULL) { // Verifica se a realocação foi bem-sucedida.
            fprintf(stderr, "Erro ao alocar memoria.\n");
            fclose(file);
            exit(EXIT_FAILURE); // Sai do programa se houve erro.
        }
        // Aloca memória para o nome e copia o conteúdo do buffer.
        (*nomes)[n] = malloc(MAX_NOME * sizeof(char));
        if ((*nomes)[n] == NULL) { // Verifica se a alocação foi bem-sucedida.
            fprintf(stderr, "Erro ao alocar memoria.\n");
            fclose(file);
            exit(EXIT_FAILURE); // Sai do programa se houve erro.
        }
        strcpy((*nomes)[n], buffer); // Copia o nome para o array.
        n++; // Incrementa o contador de nomes.
    }

    fclose(file); // Fecha o arquivo.
    return n; // Retorna o número de nomes lidos.
}






// Função para adicionar um nome ao array de nomes.
void adicionarNome(char ***nomes, int *n) {
    // Realoca memória para o novo nome. Redimensiona o array para acomodar o novo nome. Essa função pode aumentar ou diminuir o tamanho do bloco de memória.
    *nomes = realloc(*nomes, (*n + 1) * sizeof(char *));
    if (*nomes == NULL) { // Verifica se a realocação foi bem-sucedida.
        fprintf(stderr, "Erro ao alocar memoria.\n");
        exit(EXIT_FAILURE); // Sai do programa se houve erro.
    }

    // Aloca memória para o nome e lê a entrada do usuário.
    (*nomes)[*n] = malloc(MAX_NOME * sizeof(char));
    if ((*nomes)[*n] == NULL) { // Verifica se a alocação foi bem-sucedida.
        fprintf(stderr, "Erro ao alocar memoria.\n");
        exit(EXIT_FAILURE); // Sai do programa se houve erro.
    }
    printf("Digite o nome: ");
    scanf(" %[^\n]", (*nomes)[*n]); // Lê o nome do usuário, permitindo espaços.
    (*n)++; // Incrementa o contador de nomes.
}






// Função para ordenar nomes usando Selection Sort.
void selectionSort(char **nomes, int n) {
    for (int i = 0; i < n - 1; i++) {
        int menorIndex = i; // Assume que o menor nome é o atual.
        for (int j = i + 1; j < n; j++) {
            // Compara os nomes e atualiza o índice do menor nome. Compara duas strings lexicograficamente.
            if (strcmp(nomes[j], nomes[menorIndex]) < 0) {
                menorIndex = j; // Atualiza o índice do menor nome.
            }
        }
        // Troca o menor nome encontrado com o nome atual.
        if (menorIndex != i) {
            char *temp = nomes[i]; // Armazena o nome atual temporariamente.
            nomes[i] = nomes[menorIndex]; // Troca os nomes.
            nomes[menorIndex] = temp; // Completa a troca.
        }
    }
}







// Função para ordenar nomes em ordem decrescente.
void selectionSortDecrescente(char **nomes, int n) {
    for (int i = 0; i < n - 1; i++) {
        int maiorIndex = i; // Assume que o maior nome é o atual.
        for (int j = i + 1; j < n; j++) {
            // Compara os nomes e atualiza o índice do maior nome.
            if (strcmp(nomes[j], nomes[maiorIndex]) > 0) {
                maiorIndex = j; // Atualiza o índice do maior nome.
            }
        }
        // Troca o maior nome encontrado com o nome atual.
        if (maiorIndex != i) {
            char *temp = nomes[i]; // Armazena o nome atual temporariamente.
            nomes[i] = nomes[maiorIndex]; // Troca os nomes.
            nomes[maiorIndex] = temp; // Completa a troca.
        }
    }
}







// Função para gravar os nomes ordenados em um arquivo.
void gravarNomesOrdenados(const char *nomeArquivo, char **nomes, int n) {
    FILE *file = fopen(nomeArquivo, "w"); // Abre o arquivo no modo escrita.
    if (!file) { // Verifica se o arquivo foi aberto corretamente.
        fprintf(stderr, "Erro ao abrir o arquivo %s\n", nomeArquivo);
        return; // Sai da função se houve erro.
    }

    // Escreve cada nome no arquivo.
    for (int i = 0; i < n; i++) {
        fprintf(file, "%s\n", nomes[i]); // Grava o nome seguido de uma nova linha.
    }

    fclose(file); // Fecha o arquivo.
}







// A função liberarMemoria é importante para evitar vazamentos de memória. Ela percorre todos os nomes e libera a memória alocada para cada um, além de liberar o array principal.
void liberarMemoria(char **nomes, int n) {
    for (int i = 0; i < n; i++) {
        free(nomes[i]); // Libera cada nome.
    }
    free(nomes); // Libera o array de nomes.
}
