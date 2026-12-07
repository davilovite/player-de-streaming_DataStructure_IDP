#ifndef PILHA_H
#define PILHA_H

#include "musica.h"

// Nó da pilha encadeada
typedef struct NoPilha {
    Musica dados;
    struct NoPilha *abaixo;
} NoPilha;

// Estrutura de controle da Pilha
typedef struct {
    NoPilha *topo;
    int tamanho;
} Pilha;

// Protótipos das funções essenciais
Pilha* criar_pilha();
int pilha_vazia(Pilha *p);
int empilhar(Pilha *p, Musica m);          
int desempilhar(Pilha *p, Musica *saida);   
int consultar_topo(Pilha *p, Musica *saida); 
void exibir_pilha(Pilha *p);
void liberar_pilha(Pilha *p);

#endif