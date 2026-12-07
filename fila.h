#ifndef FILA_H
#define FILA_H

#include "musica.h"

typedef struct NoFila {
    Musica dados;
    struct NoFila *proximo;
} NoFila;

typedef struct {
    NoFila *inicio;
    NoFila *fim;
    int tamanho;
} Fila;

Fila* criar_fila();
int fila_vazia(Fila *f);
int enfileirar(Fila *f, Musica m);              
int enfileirar_inicio(Fila *f, Musica m);       
int desenfileirar(Fila *f, Musica *saida);    
int consultar_frente(Fila *f, Musica *saida);
void exibir_fila(Fila *f);
void liberar_fila(Fila *f);

#endif