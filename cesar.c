#include <stdio.h>
#include "cesar.h"
#include "cores.h"
#include "entrada.h"

static char deslocar_letra(char c, int deslocamento) {
    if (c >= 'A' && c <= 'Z') {
        return 'A' + (c - 'A' + deslocamento) % 26;
    }
    if (c >= 'a' && c <= 'z') {
        return 'a' + (c - 'a' + deslocamento) % 26;
    }
    return c;
}

static int converter_numero(char texto[]) {
    int resultado = 0;
    int i;

    for (i = 0; texto[i] != '\0'; i++) {
        if (texto[i] < '0' || texto[i] > '9' || i >= 2) {
            return -1;
        }
        resultado = resultado * 10 + (texto[i] - '0');
    }
    if (i == 0) {
        return -1;
    }
    return resultado;
}

static void juntar_nome(char destino[], char nome[], char sufixo[]) {
    int i = 0;
    int j;

    for (j = 0; nome[j] != '\0'; j++) {
        destino[i] = nome[j];
        i++;
    }
    for (j = 0; sufixo[j] != '\0'; j++) {
        destino[i] = sufixo[j];
        i++;
    }
    destino[i] = '\0';
}

static void cesar_arquivo(char nome[], int deslocamento, int decifrar) {
    FILE *entrada;
    FILE *saida;
    char nome_saida[300];
    int letra;

    entrada = fopen(nome, "r");
    if (entrada == NULL) {
        printf(COR_VERMELHO "Erro: " COR_RESET "arquivo nao encontrado.\n");
        return;
    }
    if (decifrar == 1) {
        juntar_nome(nome_saida, nome, ".decifrado");
    } else {
        juntar_nome(nome_saida, nome, ".cifrado");
    }
    saida = fopen(nome_saida, "w");
    if (saida == NULL) {
        printf(COR_VERMELHO "Erro: " COR_RESET "nao foi possivel criar %s.\n", nome_saida);
        fclose(entrada);
        return;
    }
    letra = fgetc(entrada);
    while (letra != EOF) {
        fputc(deslocar_letra(letra, deslocamento), saida);
        letra = fgetc(entrada);
    }
    fclose(entrada);
    fclose(saida);
    printf("Resultado gravado em %s\n", nome_saida);
}

void cmd_cesar(void){
    char operacao[TAM];
    char modo[TAM];
    char alvo[TAM];
    char desl_texto[TAM];
    char sobra[TAM];
    int tem_modo, tem_alvo, tem_desl, tem_sobra;
    int decifrar;
    int deslocamento;
    int i;

    if(ler_palavra(operacao) == 0){
        printf(COR_VERMELHO "Erro: " COR_RESET "use 'cesar cifrar' ou 'cesar decifrar'.\n");
        return;
    }
    if (iguais(operacao, "cifrar") == 1) {
        decifrar = 0;
    } else if (iguais(operacao, "decifrar") == 1) {
        decifrar = 1;
    } else {
        printf(COR_VERMELHO "Erro: " COR_RESET "use 'cesar cifrar' ou 'cesar decifrar'.\n");
        return;
    }

    tem_modo  = ler_palavra(modo);
    tem_alvo  = ler_palavra(alvo);
    tem_desl  = ler_palavra(desl_texto);
    tem_sobra = ler_palavra(sobra);

    if (tem_modo == 0 || tem_alvo == 0 || tem_desl == 0 || tem_sobra == 1) {
        printf(COR_VERMELHO "Erro: " COR_RESET "numero de argumentos incorreto.\n");
        printf("Uso: cesar %s -t \"texto\" <deslocamento>\n", operacao);
        printf("     (texto com espacos deve ficar entre aspas)\n");
        return;
    }

    if (iguais(modo, "-t") == 0 && iguais(modo, "-f") == 0) {
        printf(COR_VERMELHO "Erro: " COR_RESET "use -t (texto) ou -f (arquivo).\n");
        return;
    }

    deslocamento = converter_numero(desl_texto);
    if (deslocamento < 0 || deslocamento > 25) {
        printf(COR_VERMELHO "Erro: " COR_RESET "deslocamento deve ser um numero de 0 a 25.\n");
        return;
    }

    if (decifrar == 1) {
        deslocamento = (26 - deslocamento) % 26;
    }

    if (iguais(modo, "-t") == 1) {
        for (i = 0; alvo[i] != '\0'; i++) {
            printf("%c", deslocar_letra(alvo[i], deslocamento));
        }
        printf("\n");
    } else {
        cesar_arquivo(alvo, deslocamento, decifrar);
    }
}
