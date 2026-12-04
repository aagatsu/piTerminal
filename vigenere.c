
#include <stdio.h>
#include "vigenere.h"

char vigenere_letra(char letra, char chave[], int *indice, int decifrar)
{
    int deslocamento;
    int valor;

    if (chave[0] == '\0') {
        return letra;
    }

    if (letra >= 'A' && letra <= 'Z') {

        if (chave[*indice] >= 'a' && chave[*indice] <= 'z') {
            deslocamento = chave[*indice] - 'a';
        } else {
            deslocamento = chave[*indice] - 'A';
        }
        valor = letra - 'A';

        if (decifrar == 1) {
            valor = (valor - deslocamento + 26) % 26;
        } else {
            valor = (valor + deslocamento) % 26;
        }

        letra = 'A' + valor;

    } else if (letra >= 'a' && letra <= 'z') {

        if (chave[*indice] >= 'a' && chave[*indice] <= 'z') {
            deslocamento = chave[*indice] - 'a';
        } else {
            deslocamento = chave[*indice] - 'A';
        }

        valor = letra - 'a';

        if (decifrar == 1) {
            valor = (valor - deslocamento + 26) % 26;
        } else {
            valor = (valor + deslocamento) % 26;
        }

        letra = 'a' + valor;

    } else {
        return letra;
    }

    (*indice)++;

    if (chave[*indice] == '\0') {
        *indice = 0;
    }

    return letra;
}

void vigenere_texto(char texto[], char chave[], int decifrar)
{
    int i;
    int indice = 0;

    for (i = 0; texto[i] != '\0'; i++) {
        texto[i] = vigenere_letra(texto[i], chave, &indice, decifrar);
    }
}
