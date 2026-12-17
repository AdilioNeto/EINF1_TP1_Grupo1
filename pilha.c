#ifndef PILHA_C
#define PILHA_C

#include "pilha.h"
#include "cores.h"
#include <ctype.h>
#include <string.h>

struct no
{
    int valor;
    struct no *proximo;
};

struct pilha
{
    struct no *topo;
};

Pilha *criar_pilha()
{

    Pilha *p = (Pilha *)malloc(sizeof(Pilha));

    if (!p)
    {
        printf("Erro ao alocar memória para a pilha.\n");
        return NULL;
    }

    p->topo = NULL;

    return p;
}

Pilha *empilhar(Pilha *p, int valor)
{

    if (!p)
    {
        printf("Erro: Pilha inexistente.");
        return p;
    }

    No *novo_no = (No *)malloc(sizeof(No));

    if (!novo_no)
    {
        printf("Erro: Não foi possível alocar espaço para um novo no.");
        return p;
    }

    novo_no->valor = valor;
    novo_no->proximo = p->topo;
    p->topo = novo_no;

    return p;
}

void imprimir_pilha(Pilha *p)
{

    if (!p)
    {
        printf(COR_VERMELHO "\nErro: Pilha inexistente." COR_RESET);
        return;
    }

    printf(COR_PRETO_CLARO "\n:::                                             :::");
    printf("\n::                                               ::");

    if (!p->topo) // Pilha vazia
    {
        printf("\n::                 " COR_VERMELHO_CLARO " Pilha vazia " COR_PRETO_CLARO "                 ::");
        printf("\n::                                               ::");
    }

    No *aux = p->topo;

    while (aux)
    {
        printf("\n:: " COR_RESET ".------------------------------------------. " COR_PRETO_CLARO " ::");
        printf("\n:: " COR_RESET "| " COR_AZUL "%-40d" COR_RESET " | " COR_PRETO_CLARO " ::", aux->valor);
        printf("\n:: " COR_RESET "'------------------------------------------' " COR_PRETO_CLARO " ::");
        aux = aux->proximo;
    }
    printf("\n:::::::::::::::::::::::::::::::::::::::::::::::::::\n");
}

int desempilhar(Pilha **p)
{
    if (!(*p))
    {
        printf("Erro: Pilha inexistente.");
        return -1;
    }

    if (!(*p)->topo)
    {
        printf("Erro: Pilha vazia.");
        return -1;
    }

    int valor = (*p)->topo->valor;

    No *aux = (*p)->topo;
    (*p)->topo = (*p)->topo->proximo;

    free(aux);

    return valor;
}

void destruir_pilha(Pilha **p)
{

    if (!(*p))
    {
        printf("Erro: Pilha inexistente.");
        return;
    }

    No *aux = (*p)->topo;
    No *temp = NULL;

    while (aux)
    {
        temp = aux->proximo;
        free(aux);
        aux = temp;
    }

    free(*p);
    *p = NULL;
}

int string_xCy_palindroma(char *string)
{ // 1 para verdadeiro e 0 para falso

    if (!string)
    {
        printf("Erro: String vazia.");
        return 0;
    }

    if (strlen(string) % 2 == 0) // O tamanho deve ser sempre um número ímpar
    {
        return 0;
    }

    if (toupper(string[strlen(string) / 2]) != 'C') // O caracter central é diferente de C
    {
        return 0;
    }

    Pilha *pilha_string = criar_pilha();

    /*
        Utilizou-se a mesma pilha de números inteiros
        por que a conversão entre números inteiros e caracteres é
        feita de forma automática na linguagem C

        Comparação: a comparação entre os caracteres
        será feita com base nos valores inteiros correspondentes da cada caracter.
    */

    for (int i = 0; string[i] != '\0'; i++)
    {
        pilha_string = empilhar(pilha_string, toupper(string[i]));
    }

    for (int i = 0; string[i] != '\0'; i++)
    {
        if (toupper(string[i]) != desempilhar(&pilha_string))
        {
            return 0;
        }
    }

    return 1;
}

#endif // PILHA_C