#include <stdio.h>
#include "arquivos.h"
#include "cores.h"
#include "entrada.h"

void cmd_criar(void)
{
    FILE *arquivo;
    char nome[TAM];
    char palavra[TAM];

    if (ler_palavra(nome) == 0 || nome[0] == '\0')
    {
        printf(COR_VERMELHO "Erro: " COR_RESET "nome do arquivo vazio. Uso: criar <arquivo> <texto>\n");
        return;
    }

    if (tem_barra(nome) == 1)
    {
        printf(COR_VERMELHO "Erro: " COR_RESET "o nome nao pode conter barras.\n");
        return;
    }

    if (ler_palavra(palavra) == 0)
    {
        printf(COR_VERMELHO "Erro: " COR_RESET "texto ausente. Uso: criar <arquivo> <texto>\n");
        return;
    }

    arquivo = fopen(nome, "w");
    if (arquivo == NULL) {
        printf(COR_VERMELHO "Erro: " COR_RESET "falha ao escrever arquivo %s.\n", nome);
        return;
    }

    fprintf(arquivo, "%s", palavra);
    while (ler_palavra(palavra) == 1)
    {
        fprintf(arquivo, " %s", palavra);
    }

    fclose(arquivo);
    printf("Arquivo %s criado.\n", nome);
}

void cmd_cat(void){
    FILE *arquivo;
    char nome[TAM];
    int letra;

    if (ler_palavra(nome) == 0) {
        printf(COR_VERMELHO "Erro: " COR_RESET "falta o nome do arquivo. Uso: cat <arquivo>\n");
        return;
    }
    arquivo = fopen(nome, "r");
    if (arquivo == NULL) {
        printf(COR_VERMELHO "arquivo nao encontrado\n" COR_RESET);
        return;
    }
    letra = fgetc(arquivo);
    while (letra != EOF) {
        printf("%c", letra);
        letra = fgetc(arquivo);
    }
    fclose(arquivo);
    printf("\n");
}
