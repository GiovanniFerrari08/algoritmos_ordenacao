#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> // Biblioteca para medir tempo.

#define MAX_NOME 100      // Define o tamanho m�ximo de um nome que o usu�rio escolher.
#define NUM_EXECUCOES 100 // Define o n�mero de execu��es para calcular o tempo m�dio.
#define MAX_CHAR 256      // Número máximo de caracteres ASCII

// Declara��o de fun��es
void countingSort(char **nomes, int n, int pos);
void countingSortDecrescente(char **nomes, int n, int pos);
int maxLen(char **nomes, int n);
void radixSort(char **nomes, int n);                                     // Fun��o para ordenar nomes usando Radix Sort.
void radixSortDecrescente(char **nomes, int n);                          // Fun��o para ordenar nomes em ordem decrescente.
void adicionarNome(char ***nomes, int *n);                               // Fun��o para adicionar um nome � lista.
int lerNomesDoArquivo(const char *nomeArquivo, char ***nomes);           // Fun��o para ler nomes de um arquivo.
void liberarMemoria(char **nomes, int n);                                // Fun��o para liberar a mem�ria alocada para os nomes.
void gravarNomesOrdenados(const char *nomeArquivo, char **nomes, int n); // Fun��o para gravar nomes ordenados em um arquivo.

int main()
{
    char **nomes = NULL; // Inicializa um ponteiro duplo para armazenar os nomes. Ele ser� usado para criar um array din�mico de strings.
    int n = 0;           // Contador para o n�mero de nomes.
    char continuar;      // Vari�vel para verificar se o usu�rio deseja continuar.

    do
    {
        int item; // Vari�vel para a escolha do usu�rio sobre a quantidade de nomes.
        do
        {
            // Menu para o usu�rio escolher a quantidade de nomes a ordenar.
            printf("\nOrdenando nomes com Radix Sort\n");
            printf("\nEscolha um item com a quantidade de nomes para ordenar:\n");
            printf("1. 10 Nomes\n");
            printf("2. 100 Nomes\n");
            printf("3. 500 Nomes\n");
            printf("4. 10.000 Nomes\n");
            printf("\nEscolha um item: ");
            scanf("%d", &item); // L� a escolha do usu�rio.

            // Verifica se a escolha � v�lida.
            if (item < 1 || item > 4)
            {
                printf("Opcao invalida. Tente novamente.\n");
            }
        } while (item < 1 || item > 4); // Loop at� uma escolha v�lida.

        // Dependendo da escolha do usu�rio, um arquivo correspondente � selecionado para leitura. Os arquivos cont�m listas de nomes que ser�o ordenados.
        const char *nomeArquivo;
        switch (item)
        {

        case 1:
            nomeArquivo = "nomes_10.txt";
            break;

        case 2:
            nomeArquivo = "nomes_100.txt";
            break;
        case 3:
            nomeArquivo = "nomes_500.txt";
            break;

        case 4:
            nomeArquivo = "nomes_10000.txt";
            break;
        }

        // Esta linha chama a fun��o lerNomesDoArquivo, que l� os nomes do arquivo selecionado e armazena-os na mem�ria din�mica. O n�mero de nomes lidos � armazenado em n.
        n = lerNomesDoArquivo(nomeArquivo, &nomes);

        char escolha; // Vari�vel para verificar se o usu�rio deseja adicionar mais nomes.
        printf("Deseja adicionar mais nomes? (s/n): ");
        scanf(" %c", &escolha);

        // Enquanto o usu�rio quiser adicionar nomes, solicita a entrada de novos nomes.
        while (escolha == 's')
        {
            adicionarNome(&nomes, &n); // Adiciona um novo nome.
            printf("Deseja adicionar mais nomes? (s/n): ");
            scanf(" %c", &escolha);
        }

        // O tempo para ordenar os nomes no melhor caso (n�meros j� ordenados) � medido. O tempo � armazenado em segundos.
        radixSort(nomes, n);
        clock_t inicioMelhorCaso = clock();                                                     // In�cio
        radixSort(nomes, n);                                                                    // Executa o algoritmo de ordena��o.
        clock_t fimMelhorCaso = clock();                                                        // Fim
        double tempoMelhorCaso = ((double)(fimMelhorCaso - inicioMelhorCaso)) / CLOCKS_PER_SEC; // Calcula o tempo gasto.

        // Tempo m�dio do melhor caso
        double tempoTotalMelhorCaso = 0.0; // Acumulador de tempo total.
        for (int i = 0; i < NUM_EXECUCOES; i++)
        {
            radixSort(nomes, n);                                                             // Executa o algoritmo para calcular o tempo m�dio.
            clock_t inicioExecucao = clock();
            radixSort(nomes, n);
            clock_t fimExecucao = clock();
            tempoTotalMelhorCaso += ((double)(fimExecucao - inicioExecucao)) / CLOCKS_PER_SEC; // Acumula o tempo.
        }
        double tempoMedioMelhorCaso = tempoTotalMelhorCaso / NUM_EXECUCOES; // Calcula o tempo m�dio.

        // Tempo do pior caso (n�meros ordenados em ordem decrescente)
        radixSortDecrescente(nomes, n);                                                   // Ordena em ordem decrescente.
        clock_t inicioPiorCaso = clock();                                                 // In�cio da contagem do tempo.
        radixSort(nomes, n);                                                              // Executa o algoritmo de ordena��o novamente.
        clock_t fimPiorCaso = clock();                                                    // Fim da contagem do tempo.
        double tempoPiorCaso = ((double)(fimPiorCaso - inicioPiorCaso)) / CLOCKS_PER_SEC; // Calcula o tempo gasto.

        // Tempo m�dio do pior caso
        double tempoTotalPiorCaso = 0.0; // Acumulador de tempo total.
        for (int i = 0; i < NUM_EXECUCOES; i++)
        {
            radixSortDecrescente(nomes, n);
            clock_t inicioExecucaoP = clock();
            radixSort(nomes, n);
            clock_t fimExecucaoP = clock();
                                                      // Executa o algoritmo para o pior caso.
            tempoTotalPiorCaso += ((double)(fimExecucaoP - inicioExecucaoP)) / CLOCKS_PER_SEC; // Acumula o tempo.
        }
        double tempoMedioPiorCaso = tempoTotalPiorCaso / NUM_EXECUCOES; // Calcula o tempo m�dio.

        // Exibe os tempos para o usu�rio
        printf("\nVisualizacao de Melhor, Pior e Tempo medio\n");
        printf("\nMelhor Tempo: %.15f segundos\n", tempoMelhorCaso);
        printf("Tempo Medio: %.15f segundos\n", tempoMedioMelhorCaso);
        printf("\nPior Tempo: %.15f segundos\n", tempoPiorCaso);
        printf("Tempo medio: %.15f segundos\n", tempoMedioPiorCaso);


        // Grava os nomes ordenados em ordem crescente
        radixSort(nomes, n); // Ordena os nomes em ordem crescente antes de gravar
        gravarNomesOrdenados("nomes_ordenados_crescente.txt", nomes, n);

        // Reordena os nomes em ordem decrescente para gravar no arquivo correspondente.
        radixSortDecrescente(nomes, n);
        gravarNomesOrdenados("nomes_ordenados_decrescente.txt", nomes, n); // Grava os nomes ordenados em ordem decrescente

        liberarMemoria(nomes, n); // Libera a mem�ria alocada para os nomes.

        // Pergunta se o usu�rio deseja realizar outra opera��o
        printf("\nDeseja escolher outra quantidade de nomes? (s/n): ");
        scanf(" %c", &continuar);
        nomes = NULL; // Reinicia o ponteiro para evitar acesso � mem�ria liberada.

    } while (continuar == 's'); // Continua enquanto o usu�rio desejar.

    return 0; // Finaliza o programa.
}

// Fun��o para ler nomes de um arquivo e armazen�-los em um array din�mico.
int lerNomesDoArquivo(const char *nomeArquivo, char ***nomes)
{
    FILE *file = fopen(nomeArquivo, "r"); // Abre o arquivo no modo leitura.
    if (!file)
    { // Verifica se o arquivo foi aberto corretamente.
        printf("Erro ao abrir o arquivo %s\n", nomeArquivo);
        return 0; // Retorna 0 se houve erro ao abrir.
    }

    int n = 0;             // Inicializa o contador de nomes.
    char buffer[MAX_NOME]; // Buffer para armazenar o nome lido.

    // L� cada linha do arquivo
    while (fgets(buffer, MAX_NOME, file))
    {
        buffer[strcspn(buffer, "\n")] = 0;                  // Remove a nova linha ao final do nome.
        *nomes = realloc(*nomes, (n + 1) * sizeof(char *)); // Realoca mem�ria para o array de nomes.
        if (*nomes == NULL)
        { // Verifica se a realoca��o foi bem-sucedida.
            fprintf(stderr, "Erro ao alocar memoria.\n");
            fclose(file);
            exit(EXIT_FAILURE); // Sai do programa se houve erro.
        }
        // Aloca mem�ria para o nome e copia o conte�do do buffer.
        (*nomes)[n] = malloc(MAX_NOME * sizeof(char));
        if ((*nomes)[n] == NULL)
        { // Verifica se a aloca��o foi bem-sucedida.
            fprintf(stderr, "Erro ao alocar memoria.\n");
            fclose(file);
            exit(EXIT_FAILURE); // Sai do programa se houve erro.
        }
        strcpy((*nomes)[n], buffer); // Copia o nome para o array.
        n++;                         // Incrementa o contador de nomes.
    }

    fclose(file); // Fecha o arquivo.
    return n;     // Retorna o n�mero de nomes lidos.
}

// Fun��o para adicionar um nome ao array de nomes.
void adicionarNome(char ***nomes, int *n)
{
    // Realoca mem�ria para o novo nome. Redimensiona o array para acomodar o novo nome. Essa fun��o pode aumentar ou diminuir o tamanho do bloco de mem�ria.
    *nomes = realloc(*nomes, (*n + 1) * sizeof(char *));
    if (*nomes == NULL)
    { // Verifica se a realoca��o foi bem-sucedida.
        fprintf(stderr, "Erro ao alocar memoria.\n");
        exit(EXIT_FAILURE); // Sai do programa se houve erro.
    }

    // Aloca mem�ria para o nome e l� a entrada do usu�rio.
    (*nomes)[*n] = malloc(MAX_NOME * sizeof(char));
    if ((*nomes)[*n] == NULL)
    { // Verifica se a aloca��o foi bem-sucedida.
        fprintf(stderr, "Erro ao alocar memoria.\n");
        exit(EXIT_FAILURE); // Sai do programa se houve erro.
    }
    printf("Digite o nome: ");
    scanf(" %[^\n]", (*nomes)[*n]); // L� o nome do usu�rio, permitindo espa�os.
    (*n)++;                         // Incrementa o contador de nomes.
}

// Função de Counting Sort para Radix Sort (ordem crescente)
void countingSort(char **nomes, int n, int pos)
{
    char **output = malloc(n * sizeof(char *));
    int count[MAX_CHAR] = {0};

    for (int i = 0; i < n; i++)
    {
        int index = (strlen(nomes[i]) > pos) ? (int)(unsigned char)nomes[i][pos] : 0;
        count[index]++;
    }

    for (int i = 1; i < MAX_CHAR; i++)
    {
        count[i] += count[i - 1];
    }

    for (int i = n - 1; i >= 0; i--)
    {
        int index = (strlen(nomes[i]) > pos) ? (int)(unsigned char)nomes[i][pos] : 0;
        output[count[index] - 1] = nomes[i];
        count[index]--;
    }

    for (int i = 0; i < n; i++)
    {
        nomes[i] = output[i];
    }

    free(output);
}

// Função de Counting Sort para Radix Sort (ordem decrescente)
void countingSortDecrescente(char **nomes, int n, int pos)
{
    char **output = malloc(n * sizeof(char *));
    int count[MAX_CHAR] = {0};

    for (int i = 0; i < n; i++)
    {
        int index = (strlen(nomes[i]) > pos) ? (int)(unsigned char)nomes[i][pos] : 0;
        count[index]++;
    }

    for (int i = MAX_CHAR - 2; i >= 0; i--)
    {
        count[i] += count[i + 1];
    }

    for (int i = 0; i < n; i++)
    {
        int index = (strlen(nomes[i]) > pos) ? (int)(unsigned char)nomes[i][pos] : 0;
        output[count[index] - 1] = nomes[i];
        count[index]--;
    }

    for (int i = 0; i < n; i++)
    {
        nomes[i] = output[i];
    }

    free(output);
}

// Função para encontrar o comprimento máximo das strings
int maxLen(char **nomes, int n)
{
    int max = strlen(nomes[0]);
    for (int i = 1; i < n; i++)
    {
        if (strlen(nomes[i]) > max)
        {
            max = strlen(nomes[i]);
        }
    }
    return max;
}

// Função Radix Sort para strings em ordem crescente
void radixSort(char **nomes, int n)
{
    int max_length = maxLen(nomes, n);
    for (int pos = max_length - 1; pos >= 0; pos--)
    {
        countingSort(nomes, n, pos);
    }
}

// Função Radix Sort para strings em ordem decrescente
void radixSortDecrescente(char **nomes, int n)
{
    int max_length = maxLen(nomes, n);
    for (int pos = max_length - 1; pos >= 0; pos--)
    {
        countingSortDecrescente(nomes, n, pos);
    }
}

// Fun��o para gravar os nomes ordenados em um arquivo.
void gravarNomesOrdenados(const char *nomeArquivo, char **nomes, int n)
{
    FILE *file = fopen(nomeArquivo, "w"); // Abre o arquivo no modo escrita.
    if (!file)
    { // Verifica se o arquivo foi aberto corretamente.
        fprintf(stderr, "Erro ao abrir o arquivo %s\n", nomeArquivo);
        return; // Sai da fun��o se houve erro.
    }

    // Escreve cada nome no arquivo.
    for (int i = 0; i < n; i++)
    {
        fprintf(file, "%s\n", nomes[i]); // Grava o nome seguido de uma nova linha.
    }

    fclose(file); // Fecha o arquivo.
}

// A fun��o liberarMemoria � importante para evitar vazamentos de mem�ria. Ela percorre todos os nomes e libera a mem�ria alocada para cada um, al�m de liberar o array principal.
void liberarMemoria(char **nomes, int n)
{
    for (int i = 0; i < n; i++)
    {
        free(nomes[i]); // Libera cada nome.
    }
    free(nomes); // Libera o array de nomes.
}
