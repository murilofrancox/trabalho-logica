#ifndef BIBLIOTECAS_H
#define BIBLIOTECAS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 20                              
#define ARQ_TABELA "campeonato_futsal.txt"  
#define ARQ_JOGOS "partidas_futsal.txt"     
#define ARQ_TMP "partidas_futsal.tmp"      

typedef struct {
    char nome[50];
    int pontos, jogos, vitorias, empates, derrotas, gp, gc;
} Time;

extern Time times[MAX];      
extern int qtd;             
extern int jogou[MAX][MAX];  

#endif
