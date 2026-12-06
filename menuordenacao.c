#include <stdio.h>  // Biblioteca padrao para entrada e saida
#include <stdlib.h> // Biblioteca para funcoes gerais, como system()


// Funcao principal que executa o programa
int main() {
    int item; // Variavel para armazenar a escolha do usuario

    do {
        // Exibe o menu de opcoes para o usuario
        printf("Algoritmos de Ordenacao\n");
        printf("\nEscolha um algoritmo para ordenar:\n");
        printf("1. BubbleSort\n");
        printf("2. QuickSort\n");
        printf("3. SelectionSort\n");
        printf("4. HeapSort\n");
        printf("5. InsertionSort\n");
        printf("6. BinaryInsertionSort\n");
        printf("7. MergeSort\n");
        printf("8. BucketSort\n");
        printf("9. Radix\n");
        printf("10. Sair\n");
        printf("\nEscolha um item: ");

        // Le a escolha do usuario e verifica se a entrada e valida
        if (scanf("%d", &item) != 1) {
            printf("Entrada invalida. Tente novamente.\n");
            while(getchar() != '\n'); // Limpa o buffer de entrada se a entrada nao for valida
            continue; // Retorna ao inicio do loop
        }

        // Verifica se a opcao escolhida esta dentro do intervalo valido
        if (item < 1 || item > 10) {
            printf("Opcao invalida. Tente novamente.\n");
            continue; // Retorna ao inicio do loop
        }

        // Sai do loop se o usuario escolher 10
        if (item == 10) {
            printf("Saindo do programa.\n");
            break; // Encerra o programa
        }

        // Processa a escolha do usuario com base no item selecionado
        switch (item) {
            case 1:
                if (system("bubblesort") == 0) {
                    continue;
                }
                break;

            case 2:
                if (system("quicksort") == 0) {
                    continue;
                }
                break;

            case 3:
                if (system("selectionsort") == 0) {
                    continue;
                }
                break;

            case 4:
                if (system("heapsort") == 0) {
                    continue;
                }
                break;
            case 5:
                if (system("insertSort") == 0) {
                    continue;
                }
                break;

            case 6:
                if (system("binaryInsertSort") == 0) {
                    continue;
                }
                break;

            case 7:
                if (system("mergeSort") == 0) {
                    continue;
                }
                break;

            case 8:
                if (system("bucketSort") == 0) {
                    continue;
                }
                break;
            case 9:
                if (system("radixSort") == 0) {
                    continue;
                }
                break;


            default:
                // Caso o usuario insira uma opcao invalida
                printf("Opcao invalida. Tente novamente.\n");
                break;
        }

    } while (1); // Loop continuo para manter o programa em execucao ate o usuario escolher sair

    return 0; // Retorna 0 para indicar que o programa terminou com sucesso
}
