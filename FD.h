#ifndef FD_H_INCLUDED
#define FD_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>

typedef struct nodo_Fila{
    int duracao; // Tempo de duraçao de cada ep
    struct nodo_Fila *prox;
}Nodo_Fila;

typedef struct fila{
    Nodo_Fila *inicio, *final;
}Fila;

Fila* criaFila(); //aloca memoria para a struct fila

void push_Fila(Fila *fila, int x); //colca o ep na fila 

int pop_Fila(Fila *fila); //retira um ep da fila

int vazia_Fila(Fila *fila); //verifica se a fila esta vazia 

void esvazia_Fila(Fila *fila); // retira todos os eps que tem na fila

void termina_Fila(Fila *fila); //libera a memoria alocada para a fila

int quant_real_assistir(int baixados, int assistir);//Arruma a quantidade de eps para nao assistir mais que a 
                                                    //quantidade de eps baixados

#endif 