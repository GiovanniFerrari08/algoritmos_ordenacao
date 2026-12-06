# Algoritmos de ordenação

Programa em C para analisar o desempenho de algoritmos de ordenação sobre listas de nomes, comparando métodos simples e avançados nos casos melhor, médio e pior (Big-O).

Projeto acadêmico (APS) de Ciência da Computação (UNIP).

## Algoritmos

| Arquivo | Algoritmo |
|---|---|
| `bubblesort.c` | Bubble Sort |
| `selectionsort.c` | Selection Sort |
| `insertSort.c` | Insertion Sort |
| `binaryInsertSort.c` | Binary Insertion Sort |
| `mergeSort.c` | Merge Sort |
| `quicksort.c` | Quick Sort |
| `heapsort.c` | Heap Sort |
| `bucketSort.c` | Bucket Sort |
| `radixSort.c` | Radix Sort |

Outros arquivos:

- `menuordenacao.c`: menu que chama cada algoritmo.
- `geradordenomes.c`: gera as listas de nomes aleatórios usadas nos testes.
- `nomes_10.txt`, `nomes_100.txt`, `nomes_500.txt`, `nomes_10000.txt`: listas geradas (nomes fictícios).

## Como compilar e executar

O menu chama cada algoritmo pelo nome do arquivo, sem a extensão. Com o GCC, compile cada um com esse nome e depois o próprio menu:

```bash
gcc bubblesort.c -o bubblesort
gcc quicksort.c -o quicksort
gcc selectionsort.c -o selectionsort
gcc heapsort.c -o heapsort
gcc insertSort.c -o insertSort
gcc binaryInsertSort.c -o binaryInsertSort
gcc mergeSort.c -o mergeSort
gcc bucketSort.c -o bucketSort
gcc radixSort.c -o radixSort
gcc menuordenacao.c -o menu
```

Rode o `menu` na mesma pasta dos executáveis e das listas de nomes. Cada algoritmo grava o resultado em `nomes_ordenados_crescente.txt` e `nomes_ordenados_decrescente.txt`.

## Exemplos

Bubble Sort ordenando a lista de 500 nomes:

![Bubble Sort com 500 nomes](docs/img/bubblesort-500.png)

Merge Sort com a lista de 10.000 nomes:

![Merge Sort com 10.000 nomes](docs/img/mergesort-10000.png)
