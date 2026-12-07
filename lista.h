#ifndef LISTA_H
#define LISTA_H

#include "musica.h"
#include "fila.h"

typedef struct NoLista {
    Musica dados;
    struct NoLista *proximo;
} NoLista;

typedef struct {
    NoLista *inicio;
    NoLista *fim;
    int tamanho;
} Lista;

Lista* criar_lista();
int lista_vazia(Lista *l);
int inserir_fim_lista(Lista *l, Musica m);
int buscar_por_id(Lista *l, int id, Musica *saida);
int enfileirar_toda_lista(Lista *l, Fila *f);
void exibir_lista(Lista *l);
void liberar_lista(Lista *l);

#endif