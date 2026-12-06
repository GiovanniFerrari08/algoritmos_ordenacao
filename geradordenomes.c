#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_NAMES_10 10 //constantes definem o num de nomes a serem definidos p cada arquivo
#define NUM_NAMES_100 100
#define NUM_NAMES_500 500
#define NUM_NAMES_10000 10000

#define MAX_NAME_LENGTH 100 // comprimento max de cada nome completo

#define MAX_UNIQUE_NAMES 10000  // Ajustado para permitir 10.000 combinações únicas

// Arrays expandidos com mais nomes e sobrenomes para geração aleatória
const char *first_names[] = {
    "Ana", "Bruno", "Carlos", "Daniela", "Eduardo", "Fernanda", "Gabriel", "Helena", "Igor", "Joana",
    "Lara", "Marcelo", "Natalia", "Otavio", "Paula", "Renato", "Silvia", "Thiago", "Ursula", "Vitor",
    "Yara", "Zeca", "Beatriz", "Claudia", "Diogo", "Elisa", "Fabio", "Gustavo", "Heloisa", "Isabela",
    "Julia", "Kleber", "Lucas", "Manuela", "Nina", "Pedro", "Quintino", "Roberta", "Sergio", "Tatiana",
    "Vinicius", "Wagner", "Ximena", "Yago", "Zuleica", "Amanda", "Bernardo", "Camila", "Davi", "Eliane"
};

const char *last_names[] = {
    "Almeida", "Barbosa", "Costa", "Dias", "Fernandes", "Gomes", "Henrique", "Iglesias", "Jardim", "Lima",
    "Martins", "Nogueira", "Oliveira", "Pereira", "Queiroz", "Ribeiro", "Silva", "Teixeira", "Uchoa", "Vieira",
    "Xavier", "Zampieri", "Batista", "Cardoso", "Duarte", "Esteves", "Ferraz", "Guimaraes", "Hernandes", "Inacio",
    "Junqueira", "Klein", "Lacerda", "Monteiro", "Neves", "Oliva", "Pacheco", "Quaresma", "Ramos", "Siqueira",
    "Tavares", "Ulhoa", "Vasconcelos", "Werner", "Xisto", "Yamada", "Zaidan", "Braga", "Cavalcanti", "Dantas"
};

const int num_first_names = sizeof(first_names) / sizeof(first_names[0]);
const int num_last_names = sizeof(last_names) / sizeof(last_names[0]);

// Função para verificar se um nome completo já existe no conjunto
int is_unique(char unique_names[][MAX_NAME_LENGTH], int count, char *new_name)  //verifica se o new_name ja existe na lista de nomes unicos unique_names
    for (int i = 0; i < count; i++) {  //inicia o loop que percorre toda a matriz
        if (strcmp(unique_names[i], new_name) == 0) {  //stracmp compara o new_name com o nome unique_names armazenado na posicao i - retorna 0 se os dois nomes sao identicoss
            return 0; // Nome já existe
        }
    }
    return 1; // Nome é único
}

// Função para gerar nomes completos aleatórios e  salvar no arquivo especificado
void generate_names(const char *nfilename, int num_names) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Erro ao abrir o arquivo %s.\n", filename);
        return;
    }

    char unique_names[MAX_UNIQUE_NAMES][MAX_NAME_LENGTH];
    int unique_count = 0;

    while (unique_count < num_names) {
        int first_index = rand() % num_first_names;
        int last_index1 = rand() % num_last_names;
        int last_index2 = rand() % num_last_names;

        // Garante que os sobrenomes são diferentes
        while (last_index2 == last_index1) {
            last_index2 = rand() % num_last_names;
        }

        // Concatena o nome e os dois sobrenomes em uma única string
        char full_name[MAX_NAME_LENGTH];
        snprintf(full_name, sizeof(full_name), "%s %s %s",
                 first_names[first_index], last_names[last_index1], last_names[last_index2]);

        // Verifica se o nome completo é único
        if (is_unique(unique_names, unique_count, full_name)) {
            strcpy(unique_names[unique_count], full_name); // Adiciona ao conjunto de nomes únicos
            unique_count++;
            fprintf(file, "%s\n", full_name);
        }
    }

    fclose(file);
    printf("Arquivo %s gerado com sucesso com %d nomes únicos.\n", filename, num_names);
}

int main() {
    srand(time(NULL));  // Inicializa o gerador de números aleatórios com o tempo atual

    generate_names("nomes_10.txt", NUM_NAMES_10);
    generate_names("nomes_100.txt", NUM_NAMES_100);
    generate_names("nomes_500.txt", NUM_NAMES_500);
    generate_names("nomes_10000.txt", NUM_NAMES_10000);

    return 0;
}
