#include <stdio.h>
#include <stdlib.h>
#include "cidades.h"

int main() {
    const char *nomeArquivo = "entrada.txt";
    Estrada *estrada = getEstrada(nomeArquivo);

    if (!estrada) {
        printf("Erro ao ler o arquivo ou verificar as restrições.\n");
        return 1;
    }

    double menorVizinhanca = calcularMenorVizinhanca(nomeArquivo);
    char *cidadeMenor = cidadeMenorVizinhanca(nomeArquivo);

    if (cidadeMenor) {
        printf("Menor vizinhança: %.2f\n", menorVizinhanca);
        printf("Cidade com menor vizinhança: %s\n", cidadeMenor);
        free(cidadeMenor);
    } else {
        printf("Erro ao calcular a menor vizinhança ou encontrar a cidade.\n");
    }

    free(estrada->C);
    free(estrada);

    return 0;
}

