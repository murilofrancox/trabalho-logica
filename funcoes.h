#ifndef FUNCOES_H
#define FUNCOES_H

#include "bibliotecas.h"

void registrar(Time *t, int pro, int contra);
int melhor(Time a, Time b);
void tabela(FILE *f);
void nomeArquivo(const char *nome, char *arq);
void salvar();
int indice(const char *nome);
void tirarEnter(char *texto);
void limparBuffer();
void carregar();
void cadastrar();
int lerInt(const char *msg, int min, int max);
void registrarPartida();
int mencionaTime(const char *linha, const char *nome);
void excluir();

#endif
