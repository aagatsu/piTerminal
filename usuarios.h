
#ifndef USUARIOS_H
#define USUARIOS_H

#include <stdio.h>
#include "cores.h"
#include "entrada.h"
#define ARQ_USUARIOS "usuarios.txt"
#define LIMITE 50      

int logado = 0;
char usuario_logado[TAM];


int tem_aspas(char texto[]) {
    int i;
    for (i = 0; texto[i] != '\0'; i++) {
        if (texto[i] == '"') {
            return 1;
        }
    }
    return 0;
}

int tamanho(char texto[]) {
    int i = 0;

    while (texto[i] != '\0') {
        i++;
    }
    return i;
}

int tem_espaco(char nome[]) {
    int i;
    for (i = 0; nome[i] != '\0'; i++) {
        if (nome[i] == ' ' || nome[i] == '\t') {
            return 1;
        }
    }
    return 0;
}

void copiar(char destino[], char origem[]) {
    int i = 0;

    while (origem[i] != '\0') {
        destino[i] = origem[i];
        i++;
    }
    destino[i] = '\0';
}


int ler_linha_arquivo(FILE *arquivo) {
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


int buscar_usuario(char nome[], char guardada[]) {
    FILE *arquivo;
    char usuario[TAM];

    arquivo = fopen(ARQ_USUARIOS, "r");
    if (arquivo == NULL) {
        return 0;   /* arquivo ainda nao existe: ninguem cadastrado */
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


int pedir_senha(char mensagem[], char destino[]) {
    printf("%s", mensagem);

    if (ler_linha() == 0) {
        destino[0] = '\0';
        return 0;
    }
    copiar(destino, linha);
    return 1;
}

void cmd_registrar(void) {
    FILE *arquivo;
    char usuario[TAM];
    char extra[TAM];
    char senha1[TAM];
    char senha2[TAM];
    char outra[TAM];

    if (ler_palavra(usuario) == 0) {
        printf(COR_VERMELHO "Erro: " COR_RESET "falta o nome de usuario. Uso: registrar <usuario>\n");
        return;
    }
    if (ler_palavra(extra) == 1) {
        printf(COR_VERMELHO "Erro: " COR_RESET "argumentos demais. Uso: registrar <usuario>\n");
        return;
    }
    if (usuario[0] == '\0' || tem_espaco(usuario) == 1 || tamanho(usuario) > LIMITE) {
        printf(COR_VERMELHO "Erro: " COR_RESET "nome de usuario invalido (vazio, com espacos ou maior que %d).\n", LIMITE);
        return;
    }
    if (buscar_usuario(usuario, outra) == 1) {
        printf(COR_VERMELHO "Erro: " COR_RESET "o usuario %s ja existe.\n", usuario);
        return;
    }

    if (pedir_senha("Senha: ", senha1) == 0 || senha1[0] == '\0') {
        printf(COR_VERMELHO "Erro: " COR_RESET "a senha nao pode ser vazia.\n");
        return;
    }
    if (tamanho(senha1) > LIMITE) {
        printf(COR_VERMELHO "Erro: " COR_RESET "senha muito longa (maximo %d letras).\n", LIMITE);
        return;
    }
    if (tem_espaco(senha1) == 1 || tem_aspas(senha1) == 1) {
        printf(COR_VERMELHO "Erro: " COR_RESET "a senha nao pode ter espacos nem aspas.\n");
        return;
    }
    if (pedir_senha("Repita a senha: ", senha2) == 0) {
        printf(COR_VERMELHO "Erro: " COR_RESET "senha nao confirmada.\n");
        return;
    }
    if (iguais(senha1, senha2) == 0) {
        printf(COR_VERMELHO "Erro: " COR_RESET "as senhas sao diferentes.\n");
        return;
    }

    arquivo = fopen(ARQ_USUARIOS, "a");   /* "a" adiciona no final */
    if (arquivo == NULL) {
        printf(COR_VERMELHO "Erro: " COR_RESET "nao foi possivel gravar em %s.\n", ARQ_USUARIOS);
        return;
    }
    fprintf(arquivo, "%s %s\n", usuario, senha1);
    fclose(arquivo);

    printf(COR_VERDE "Usuario %s cadastrado com sucesso.\n" COR_RESET, usuario);
}

void cmd_login(void) {
    char usuario[TAM];
    char extra[TAM];
    char senha[TAM];
    char guardada[TAM];

    if (logado == 1) {
        printf(COR_VERMELHO "Erro: " COR_RESET "ja existe uma sessao ativa (%s). Use logout antes.\n", usuario_logado);
        return;
    }
    if (ler_palavra(usuario) == 0) {
        printf(COR_VERMELHO "Erro: " COR_RESET "falta o nome de usuario. Uso: login <usuario>\n");
        return;
    }
    if (ler_palavra(extra) == 1) {
        printf(COR_VERMELHO "Erro: " COR_RESET "argumentos demais. Uso: login <usuario>\n");
        return;
    }

    if (buscar_usuario(usuario, guardada) == 0) {
        printf(COR_VERMELHO "Erro: " COR_RESET "usuario inexistente.\n");
        return;
    }

    if (pedir_senha("Senha: ", senha) == 0) {
        printf(COR_VERMELHO "Erro: " COR_RESET "senha nao informada.\n");
        return;
    }
    /* senha maior que o limite nunca foi cadastrada, entao esta errada */
    if (tamanho(senha) > LIMITE) {
        printf(COR_VERMELHO "Erro: " COR_RESET "senha incorreta.\n");
        return;
    }

    if (iguais(senha, guardada) == 0) {
        printf(COR_VERMELHO "Erro: " COR_RESET "senha incorreta.\n");
        return;
    }

    logado = 1;
    copiar(usuario_logado, usuario);
    printf(COR_VERDE "Bem-vindo, %s!\n" COR_RESET, usuario_logado);
}

int encerrar_sessao(void) {
    if (logado == 0) {
        return 0;
    }
    printf("Sessao encerrada.\n");
    logado = 0;
    usuario_logado[0] = '\0';
    return 1;
}

void cmd_logout(void) {
    if (encerrar_sessao() == 0) {
        printf(COR_AMARELO "Nao ha usuario logado.\n" COR_RESET);
    }
}

void cmd_quem_sou(void) {
    if (logado == 1) {
        printf("%s\n", usuario_logado);
    } else {
        printf(COR_AMARELO "Nao ha sessao ativa.\n" COR_RESET);
    }
}
#endif