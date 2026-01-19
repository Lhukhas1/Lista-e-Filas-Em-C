#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A pilha que esta com o include da listas 
// #include "PD.h" 
#include "PE.h"

int main(){
    Anime *anime;
    Pilha *pilha = criaPilha();//retorna o endereço de uma pilha
    char opcao[10];    
    int quant_assistir, tempo, quant_baixar, duracao;
    /* quant_assistir = quantidade de episodios que talvez serão assisidos
       tempo = soma das duraçoes dos eps da fila 
       quant_baixar = quantidade de episodios que talvez serão baixados
       duracao = tempo de cada ep */
    do{
        scanf(" %s", opcao); // le a opcao 

        if(!strcmp(opcao, "comeca")){
            anime = criaAnime(); // aloca memoria para o anime

            scanf(" %s %d", anime->nome, &anime->total_ep);//le o nome e o total de eps

            comeca(pilha, anime); //coloca o anime na pilha
            
            printf("comecando %s\n", anime->nome);
        }

        else if(!strcmp(opcao, "download")){

            scanf(" %d %d", &quant_baixar, &duracao);//le a quantidade de eps para baixar e suas duraçoes

            if(vazia_Pilha(pilha)) //nenhum ep pra baixar
                printf("Nenhum anime a baixar no momento\n");

            else{
                anime = anime_Topo(pilha); //Retorna o anime que esta no topo da pilha

                quant_baixar = quant_real_baixar(anime, quant_baixar); //verifica se o valor lido pode ser realmente baixado
                                                                       
                download(anime, quant_baixar, duracao);// coloca a quantidade certa de eps na fila do anime do topo
                
                printf("%d eps de %s baixados\n", quant_baixar, anime->nome);
            }
        }

        else if(!strcmp(opcao, "assiste")){
            
            scanf(" %d", &quant_assistir);//le a quantidade de eps para assistir

            if(vazia_Pilha(pilha)) // Sem nenhum ep pra assistir
                printf("Nenhum anime a assistir no momento\n");
            
            else{
                anime = anime_Topo(pilha); // Retorna o anime do topo da pilha

                quant_assistir = quant_real_assistir(anime->baixados, quant_assistir);//verifica se o valor lido pode ser realmente assistido

                tempo = assiste(anime, quant_assistir);//retorna a soma dos eps assistidos

                printf("%d eps de %s assistidos (%d minutos)\n", quant_assistir, anime->nome, tempo);
                
                if(anime->assistidos == anime->total_ep){  //teste se a anime acabou
                    printf("acabou %s\n", anime->nome);
                    termina_Anime(pilha);//retira o anime do topo da pilha libera a memoria da fila e do anime
                }
            }
        }
    }while(strcmp(opcao, "F") != 0);

    printf("---\n");

    while(!vazia_Pilha(pilha)){
        Anime *remover = anime_Topo(pilha);

        printf("%s: faltam baixar %d eps e assistir %d eps\n", remover->nome, remover->quant_faltam, 
                                                              (remover->total_ep - remover->assistidos));

        if(!vazia_Fila(remover->fila)) // Como nao sabemos se a fila esta vazia damos pop nela e depois liberamos a memoria
            esvazia_Fila(remover->fila); //retira tudo da fila mts pops
            
        termina_Anime(pilha); //free na fila e no anime
    }
    
    termina_Pilha(pilha);//libera a memoria da pilha
    
    return 0;
}
