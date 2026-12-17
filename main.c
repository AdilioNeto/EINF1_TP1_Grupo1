#include "pilha.c" // Usou-se a extensão .c a por questões de desenvolvimento e devido a IDE utilizada
#include <locale.h>
#include <stdlib.h>
#include "cores.h"

Pilha *pilha = NULL;

void inserir();

int main()
{

    setlocale(LC_ALL, ".UTF-8");

    pilha = criar_pilha();

    int opcao;

    do
    {

        system("cls");

        printf(COR_VERDE_CLARO ":::::::::::::::::::::::::::::::::::::::::::::::::::\n");
        printf("::                                               ::\n");
        printf("::               " COR_VERMELHO "PILHAS - GRUPO 1" COR_VERDE_CLARO "                ::\n");
        printf("::                                               ::\n");
        printf(COR_VERDE_CLARO ":::::::::::::::::::::::::::::::::::::::::::::::::::\n");

        printf(COR_RESET "\n---------------------------------------------------\n");

        imprimir_pilha(pilha);

        printf(COR_AZUL "\n:: : OPERAÇÕES : ::\n" COR_CINZA_CLARO);
        printf("1. Inserir item a pilha.\n");
        printf("2. Remover o primeiro item da pilha.\n");
        printf("3. Verificar string xCy.\n");
        printf(COR_VERMELHO "0. Sair\n" COR_RESET);

        printf("\nEscolha uma opção: " COR_AZUL);
        scanf("%d", &opcao);

        switch (opcao)
        {
        case 1:
            inserir();
            break;
        case 2:
            desempilhar(&pilha);
            break;
        case 3:
            char *string;

            printf(COR_PRETO_CLARO "\nDigite a string que pretende verificar: \n" COR_RESET);
            scanf("%s", string);

            if (string_xCy_palindroma(string))
            {
                printf(COR_VERDE "\nA string cumpre com o formato xCy.\n" COR_RESET);
            }
            else
            {
                printf(COR_VERMELHO "\nA string não cumpre com o formato xCy.\n" COR_RESET);
            }

            system("pause");
            break;
        }

    } while (opcao);

    destruir_pilha(&pilha);

    printf(COR_RESET "");
    return 0;
}

void inserir()
{

    char caractere;

    printf(COR_PRETO_CLARO "\nDigite o caractere a ser empilhado: \n" COR_RESET);
    fflush(stdin);
    scanf(" %c", &caractere);

    pilha = empilhar(pilha, caractere);
}