#include <stdio.h>
#include "../entrada.h"
#include "../vigenere.h"
#include "auth.h"

int logado = 0;
char usuario_logado[TAM];

int tamanho(char texto[])
{
    int i = 0;

    while (texto[i] != '\0') {
        i++;
    }
    return i;
}

int tem_aspas(char texto[])
{
    int i;

    for (i = 0; texto[i] != '\0'; i++) {
        if (texto[i] == '"') {
            return 1;
        }
    }
    return 0;
}

int tem_espaco(char texto[])
{
    int i;

    for (i = 0; texto[i] != '\0'; i++) {
        if (texto[i] == ' ' || texto[i] == '\t') {
            return 1;
        }
    }
    return 0;
}

int tem_somente_numeros(char texto[])
{
    int i;

    if (texto[0] == '\0') {
        return 0;
    }
    for (i = 0; texto[i] != '\0'; i++) {
        if (texto[i] < '0' || texto[i] > '9') {
            return 0;
        }
    }
    return 1;
}

void copiar(char destino[], char origem[])
{
    int i = 0;

    while (origem[i] != '\0') {
        destino[i] = origem[i];
        i++;
    }
    destino[i] = '\0';
}

void transformar_senha(char senha[], char transformada[])
{
    copiar(transformada, senha);
    vigenere_texto(transformada, "matrix", 0);
}

int ler_linha_arquivo(FILE *arquivo)
{
    int letra;
    int i = 0;

    letra = fgetc(arquivo);
    if (letra == EOF) {
        return 0;
    }
    while (letra != '\n' && letra != EOF) {
        if (i < TAM - 1) {
            linha[i] = letra;
            i++;
        }
        letra = fgetc(arquivo);
    }
    linha[i] = '\0';
    return 1;
}

int buscar_usuario(char nome[], char guardada[])
{
    FILE *arquivo;
    char usuario[TAM];

    arquivo = fopen(ARQ_USUARIOS, "r");
    if (arquivo == NULL) {
        return 0;
    }
    while (ler_linha_arquivo(arquivo) == 1) {
        pos = 0;
        ler_palavra(usuario);
        ler_palavra(guardada);
        if (iguais(usuario, nome) == 1) {
            fclose(arquivo);
            return 1;
        }
    }
    fclose(arquivo);
    return 0;
}

int pedir_senha(char mensagem[], char destino[])
{
    printf("%s", mensagem);

    if (ler_linha() == 0) {
        destino[0] = '\0';
        return 0;
    }
    copiar(destino, linha);
    return 1;
}
