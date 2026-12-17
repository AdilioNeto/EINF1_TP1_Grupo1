#ifndef PILHA_H
#define PILHA_H

#include <stdio.h>
#include <stdlib.h>

typedef struct pilha Pilha;
typedef struct no No;

Pilha *criar_pilha();
Pilha *empilhar(Pilha *p, char valor);
char desempilhar(Pilha **p);
void imprimir_pilha(Pilha *p); //Sem destruir a pilha
void destruir_pilha(Pilha **p);
int string_xCy_palindroma(char *string); //1 para verdadeiro e 0 para falso

#endif // PILHA_H