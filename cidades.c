#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cidades.h"

Estrada *getEstrada(const char *nomeArquivo) {
    FILE *file = fopen(nomeArquivo, "r");
    if (file == NULL) {
        return NULL;
    }

    int T, N;
    fscanf(file, "%d", &T);
    fscanf(file, "%d", &N);

    if (T < 3 || T > 1000000 || N < 2 || N > 10000) {
        fclose(file);
        return NULL;
    }

    Estrada *estrada = (Estrada *)malloc(sizeof(Estrada));
    if (estrada == NULL) {
        fclose(file);
        return NULL;
    }
    estrada->T = T;
    estrada->N = N;
    estrada->C = (Cidade *)malloc(N * sizeof(Cidade));
    if (estrada->C == NULL) {
        free(estrada);
        fclose(file);
        return NULL;
    }

    for (int i = 0; i < N; i++) {
        fscanf(file, "%d %s", &estrada->C[i].Posicao, estrada->C[i].Nome);
        if (estrada->C[i].Posicao <= 0 || estrada->C[i].Posicao >= T) {
            free(estrada->C);
            free(estrada);
            fclose(file);
            return NULL;
        }
    }

    fclose(file);
    return estrada;
}

double calcularMenorVizinhanca(const char *nomeArquivo) {
    Estrada *estrada = getEstrada(nomeArquivo);
    if (estrada == NULL) {
        return -1.0;
    }

    double menor_vizinhanca = (double)estrada->T;
    for (int i = 0; i < estrada->N - 1; i++) {
        double vizinhanca = abs(estrada->C[i].Posicao - estrada->C[i + 1].Posicao) + ((double)estrada->C[i + 1].Posicao / (double)estrada->T);
        if (vizinhanca < menor_vizinhanca) {
            menor_vizinhanca = vizinhanca;
        }
    }

    free(estrada->C);
    free(estrada);
    return menor_vizinhanca;
}

char *cidadeMenorVizinhanca(const char *nomeArquivo) {
    Estrada *estrada = getEstrada(nomeArquivo);
    if (estrada == NULL) {
        return NULL;
    }

    double menor_vizinhanca = (double)estrada->T;
    int index_menor = 0;
    for (int i = 0; i < estrada->N - 1; i++) {
        double vizinhanca = abs(estrada->C[i].Posicao - estrada->C[i + 1].Posicao) + ((double)estrada->C[i + 1].Posicao / (double)estrada->T);
        if (vizinhanca < menor_vizinhanca) {
            menor_vizinhanca = vizinhanca;
            index_menor = i;
        }
    }

    char *nome_cidade = (char *)malloc((strlen(estrada->C[index_menor].Nome) + 1) * sizeof(char));
    if (nome_cidade == NULL) {
        free(estrada->C);
        free(estrada);
        return NULL;
    }
    strcpy(nome_cidade, estrada->C[index_menor].Nome);

    free(estrada->C);
    free(estrada);
    return nome_cidade;
}
