#include <stdio.h>
#include <stdlib.h>
#include "lista.h"

/**
 * Aloca e inicializa uma nova lista encadeada vazia para a biblioteca.
 */
Lista* criar_lista() {
    Lista *l = (Lista*) malloc(sizeof(Lista));
    if (l != NULL) {
        l->inicio = NULL;
        l->fim = NULL;
        l->tamanho = 0;
    }
    return l;
}

/**
 * Verifica se a lista está vazia.
 * Retorna 1 se vazia, 0 caso contrário.
 */
int lista_vazia(Lista *l) {
    return (l == NULL || l->inicio == NULL);
}

/**
 * Insere uma nova música no final da biblioteca (Lista Encadeada).
 * Atribui automaticamente um ID sequencial à música.
 */
int inserir_fim_lista(Lista *l, Musica m) {
    if (l == NULL) return 0;

    NoLista *novo = (NoLista*) malloc(sizeof(NoLista));
    if (novo == NULL) return 0;

    m.id = l->tamanho + 1;
    novo->dados = m;
    novo->proximo = NULL;

    if (lista_vazia(l)) {
        l->inicio = novo;
    } else {
        l->fim->proximo = novo;
    }

    l->fim = novo;
    l->tamanho++;
    return 1;
}

/**
 * Busca uma música na biblioteca pelo seu ID.
 * Copia os dados para 'saida' e retorna 1 se encontrar, ou 0 caso contrário.
 */
int buscar_por_id(Lista *l, int id, Musica *saida) {
    if (lista_vazia(l) || saida == NULL) return 0;

    NoLista *atual = l->inicio;
    while (atual != NULL) {
        if (atual->dados.id == id) {
            *saida = atual->dados;
            return 1;
        }
        atual = atual->proximo;
    }
    return 0;
}

/**
 * Exibe todas as músicas disponíveis no catálogo da biblioteca.
 */
void exibir_lista(Lista *l) {
    if (lista_vazia(l)) {
        printf("  [Biblioteca de musicas vazia]\n");
        return;
    }

    NoLista *atual = l->inicio;
    while (atual != NULL) {
        int min = atual->dados.duracao_segundos / 60;
        int seg = atual->dados.duracao_segundos % 60;
        printf("  [%d] %s - %s (%02d:%02d) -> (%s)\n",
               atual->dados.id,
               atual->dados.titulo,
               atual->dados.artista,
               min, seg,
               atual->dados.caminho_arquivo);
        atual = atual->proximo;
    }
}

/**
 * Libera toda a memória alocada para os nós e para a própria lista.
 */
void liberar_lista(Lista *l) {
    if (l == NULL) return;

    NoLista *atual = l->inicio;
    while (atual != NULL) {
        NoLista *temp = atual;
        atual = atual->proximo;
        free(temp);
    }
    free(l);
}

/**
 * Percorre toda a Lista Encadeada (Biblioteca) e insere todas as músicas na Fila.
 * Retorna a quantidade de músicas adicionadas à fila.
 */
int enfileirar_toda_lista(Lista *l, Fila *f) {
    if (lista_vazia(l) || f == NULL) return 0;

    int adicionadas = 0;
    NoLista *atual = l->inicio;

    while (atual != NULL) {
        if (enfileirar(f, atual->dados)) {
            adicionadas++;
        }
        atual = atual->proximo;
    }

    return adicionadas;
}