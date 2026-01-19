#include "FE.h"

Fila* criaFila(){//aloca memoria para a fila
    Fila *fila = (Fila*)malloc(sizeof(Fila));
    fila->tamanho = fila->inicio = fila->final = 0;
    return fila;
}

void push_Fila(Fila *fila, int x){//coloca um ep na fila
    fila->duracao[fila->final] = x;
    fila->final = (fila->final + 1) % MAX;
    fila->tamanho ++;
}

int pop_Fila(Fila *fila){//retira um ep da fila
    int aux = fila->duracao[fila->inicio];
    fila->inicio = (fila->inicio + 1) % MAX;
    fila->tamanho --;
    return aux;
}

int vazia_Fila(Fila *fila){ //verifica se a fila esta vazia
    return fila->tamanho == 0 ? 1 : 0;
}

int quant_real_assistir(int baixados, int assistir){
    if(assistir > baixados){  //Arruma a quantidade de eps para nao assistir mais que a
        assistir = baixados;  //quantidade baixada
    }
    return assistir;
}

void esvazia_Fila(Fila *fila){//retira todos os eps restantes da fila
    int remove;
    while(!vazia_Fila(fila))
        remove = pop_Fila(fila);
}

void termina_Fila(Fila *fila){
    free(fila);
} // libera memoria alocada da fila

