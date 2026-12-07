#ifndef MUSICA_H
#define MUSICA_H

typedef struct {
    int id;
    char titulo[100];
    char artista[100];
    int duracao_segundos;
    char caminho_arquivo[200];
} Musica;

#endif