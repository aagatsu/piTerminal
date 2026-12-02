#include <stdio.h>
#include <string.h>
#include "comandos.h"
#include "cores.h"
#include "entrada.h"
#include "vigenere.h"

static int validar_chave(char chave[])
{
    int i;
    
    if (chave[0] == '\0')
    {
        return 0;
    }

    for(i = 0; chave[i] !=  '\0'; i++)
    {
         if (!((chave[i] >= 'A' && chave[i] <= 'Z') ||
              (chave[i] >= 'a' && chave[i] <= 'z'))) {
            return 0;
        }
    }
   
    return 1;
}

static void vigenere_arquivo(char nome[], char chave[], int decifrar)
{
    FILE *entrada;
    FILE *saida;

    char nome_saida[TAM + 16];

    int letra;
    int indice = 0;
    int tamanho;

    entrada = fopen(nome, "r");

    if(entrada == NULL){
        printf(COR_VERMELHO "Erro: " COR_RESET
        "arquivo nao encontrado. \n");

        return;
    }

    if (decifrar == 1){
        tamanho = snprintf(nome_saida, sizeof(nome_saida),
        "%s.decifrado", nome);
        }
        else
        {
            tamanho = snprintf(nome_saida, sizeof(nome_saida),
                "%s.cifrado",nome);
        }
         if (tamanho < 0 || tamanho >= sizeof(nome_saida)) {
        printf(COR_VERMELHO "Erro: " COR_RESET
               "nome do arquivo muito grande.\n");
        fclose(entrada);
        return;
    }

    saida = fopen(nome_saida, "w");

    if (saida == NULL) {
        printf(COR_VERMELHO "Erro: " COR_RESET
               "nao foi possivel criar %s.\n", nome_saida);
        fclose(entrada);
        return;
    }

    letra = fgetc(entrada);

    while (letra != EOF) {

        fputc(vigenere_letra((*char*)letra, chave,
                             &indice, decifrar), saida);

        letra = fgetc(entrada);
    }

    fclose(entrada);
    fclose(saida);

    printf("Resultado gravado em %s\n", nome_saida);
}

void cmd_vigenere(void) {

    char operacao[TAM];
    char modo[TAM];
    char alvo[TAM];
    char chave[TAM];
    char sobra[TAM];

    int tem_modo;
    int tem_alvo;
    int tem_chave;
    int tem_sobra;

    int decifrar;

    if (ler_palavra(operacao) == 0) {
        printf(COR_VERMELHO "Erro: " COR_RESET
               "use 'vigenere cifrar' ou 'vigenere decifrar'.\n");
        return;
    }

    if (iguais(operacao, "cifrar") == 1) {
        decifrar = 0;
    } else if (iguais(operacao, "decifrar") == 1) {
        decifrar = 1;
    } else {
        printf(COR_VERMELHO "Erro: " COR_RESET
               "use 'vigenere cifrar' ou 'vigenere decifrar'.\n");
        return;
    }

    tem_modo = ler_palavra(modo);
    tem_alvo = ler_palavra(alvo);
    tem_chave = ler_palavra(chave);
    tem_sobra = ler_palavra(sobra);

    if (tem_modo == 0 || tem_alvo == 0 ||
        tem_chave == 0 || tem_sobra == 1) {

        printf(COR_VERMELHO "Erro: " COR_RESET
               "numero de argumentos incorreto.\n");

        printf("Uso: vigenere %s -t \"texto\" <chave>\n",
               operacao);
        printf("     vigenere %s -f <arquivo> <chave>\n",
               operacao);

        return;
    }

    if (iguais(modo, "-t") == 0 &&
        iguais(modo, "-f") == 0) {

        printf(COR_VERMELHO "Erro: " COR_RESET
               "use -t (texto) ou -f (arquivo).\n");
        return;
    }

    if (alvo[0] == '\0') {
        printf(COR_VERMELHO "Erro: " COR_RESET
               "texto ou nome do arquivo vazio.\n");
        return;
    }

    if (validar_chave(chave) == 0) {
        printf(COR_VERMELHO "Erro: " COR_RESET
               "a chave deve conter somente letras.\n");
        return;
    }

    if (iguais(modo, "-t") == 1) {

        vigenere_texto(alvo, chave, decifrar);

        printf("%s\n", alvo);

    } else {

        vigenere_arquivo(alvo, chave, decifrar);
    }
}
    

