#include "PD.h"

Pilha* criaPilha(){//aloca memoria para a struct pilha
    Pilha *pilha = (Pilha*)malloc(sizeof(Pilha));
    pilha->topo = NULL;
    return pilha;
}

void push_Pilha(Pilha *pilha, Anime *anime){//empilha o anime
    Nodo_Pilha *novo = (Nodo_Pilha*)malloc(sizeof(Nodo_Pilha));
    novo->anime = anime;
    novo->prox = pilha->topo;
    pilha->topo = novo;
}

Anime* pop_Pilha(Pilha *pilha){//retira o anime do topo da pilha e retorna ele
    Anime *aux = pilha->topo->anime;
    Nodo_Pilha *prox = pilha->topo->prox;

    free(pilha->topo);
    pilha->topo = prox;
    return aux;
}

int vazia_Pilha(Pilha *pilha){ //verifica se a pilha esta vazia
    return pilha->topo == NULL ? 1 : 0;
}

Anime* anime_Topo(Pilha *pilha){ //retorna o endereço do anime que estava no topo
    Anime *aux = pop_Pilha(pilha);
    push_Pilha(pilha, aux);
    return aux;
}

Anime* criaAnime(){//aloca memoria para um anime e ja cria a fila vaiza 
    Anime *novo = (Anime*)malloc(sizeof(Anime));
    novo->fila = criaFila();
    novo->assistidos = novo->baixados = novo->quant_faltam = novo->total_ep = 0;
    return novo;
}

void comeca(Pilha *pilha, Anime *anime){ // coloca a anime no topo
    push_Pilha(pilha, anime);
    anime->quant_faltam = anime->total_ep;// faz a quantidade de eps que falta baixar ser o total
}

void download(Anime *anime, int quant_baixar, int duracao){ // faz o download dos eps e corrige as variaveis
    for(int i = 0; i < quant_baixar; i++)// coloca a duraçao dos eps na fila
        push_Fila(anime->fila, duracao);
                
    // arrumando as variaveis do anime
    anime->baixados += quant_baixar;
    anime->quant_faltam -= quant_baixar;
}

int assiste(Anime *anime, int assistir){ //assiste os eps da fila se for possivel
    int tempo = 0;
    if(!vazia_Fila(anime->fila))
        for(int i = 1; i <= assistir; i++)
            tempo += pop_Fila(anime->fila); //Soma o tempo de eps assistidos 
                
    //arrumando o anime
    anime->baixados -= assistir;
    anime->assistidos += assistir;

    return tempo;
}

int quant_real_baixar(Anime *anime, int baixar){ //corrige a variavel para nao baixar mais que o possivel
    if(baixar > anime->quant_faltam){  
        baixar = anime->quant_faltam; 
    }
    return baixar;
}

void termina_Anime(Pilha *pilha){ //libera a memoria do anime e de sua fila 
    Anime *anime = pop_Pilha(pilha);
    termina_Fila(anime->fila); // fila ja ta vazia entao so libera memoria alocada da fila
    free(anime); // libera memoria alocada do anime
}

void termina_Pilha(Pilha *pilha){
    free(pilha);//libera a memoria alocada pra pilha
}
