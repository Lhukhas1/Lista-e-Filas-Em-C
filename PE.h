#ifndef PE_H_INCLUDED
#define PE_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#define MAX 2000

#include "FE.h"
// #include "FD.h"

typedef struct anime{
    char nome[200];
    int total_ep, baixados, assistidos, quant_faltam;
    Fila *fila;
     /* nome: nome do anime
        total_ep: quantidade total de eps
        baixados: quantidade de eps baixados e o tamanho da fila
        assistidos: quantidade de eps assistidos
        quant_faltam: quantidade que falta baixar */
}Anime;

typedef struct pilha{
    Anime *animes[MAX];
    int topo;
}Pilha;

Anime* criaAnime(); //aloca memoria para um anime e ja cria a fila vaiza 

Anime* anime_Topo(Pilha *pilha); //retorna o endereço do anime que esta no topo do pilha

Pilha* criaPilha(); //aloca memoria para a struct pilha

void push_Pilha(Pilha *pilha, Anime *anime); //empilha o endereço de um anime

Anime* pop_Pilha(Pilha *pilha); //retira o anime do topo da pilha e retorna ele

int vazia_Pilha(Pilha *pilha); //verifica se a pilha esta vazia

void comeca(Pilha *pilha, Anime *anime); //coloca a anime no topo e arruma as variaveis 

void download(Anime *anime, int epi_baixar, int duracao); //faz o download dos eps e corrige as variaveis

int assiste(Anime *anime, int assistir); //assiste os eps da fila se for possivel

int quant_real_baixar(Anime *anime, int baixar); //corrige a variavel para nao baixar mais que o possivel

void termina_Anime(Pilha *pilha); //libera a memoria do anime e de sua fila 

void termina_Pilha(Pilha *pilha); //libera memoria da pilha

#endif 
 
