#include "FD.h"

Fila* criaFila(){ // aloca memoria para a struct fila
    Fila *fila = (Fila*)malloc(sizeof(Fila));
    fila->final = fila->inicio = NULL;
    return fila;
}

void push_Fila(Fila *fila, int x){//colca o ep na fila 
    Nodo_Fila *novo = (Nodo_Fila*)malloc(sizeof(Nodo_Fila));
    novo->duracao = x;
    novo->prox = NULL;

    if(fila->final == NULL)
        fila->inicio = novo;
    else
        fila->final->prox = novo;
    fila->final = novo;
}

int pop_Fila(Fila *fila){ // retira a duraçao do ep da fila
    int aux = fila->inicio->duracao;
    Nodo_Fila *prox = fila->inicio->prox;

    if(fila->inicio == fila->final)
        fila->final = NULL;

    free(fila->inicio);
    fila->inicio = prox;
    return aux;
}

int vazia_Fila(Fila *fila){ // verifica se a fila esta vazia 
    return fila->final == NULL ? 1 : 0;
}

int quant_real_assistir(int baixados, int assistir){
    if(assistir > baixados){  //Arruma a quantidade de eps para nao assistir mais que a
        assistir = baixados;  //quantidade de eps baixados
    }
    return assistir;
}

void esvazia_Fila(Fila *fila){ // retira todos os eps que tem na fila
    int remove;
    while(!vazia_Fila(fila)){
        remove = pop_Fila(fila);
    }
}

void termina_Fila(Fila *fila){ //libera a memoria alocada para a fila
    free(fila);
} 