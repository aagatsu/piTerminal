#include <stdio.h>
#include "comandos.h"
#include "cores.h"
#include "entrada.h"
#include "auth/auth.h"

void cmd_comandos(void)
{
    printf(COR_VERDE "\nComandos disponiveis:\n" COR_RESET);
    printf("  " COR_ROXO "ajuda" COR_RESET " [comando]    explica um comando\n");
    printf("  " COR_ROXO "comandos" COR_RESET "           lista os comandos\n");
    printf("  " COR_ROXO "sair" COR_RESET "               encerra o terminal\n");
    printf("  " COR_ROXO "ec" COR_RESET " <texto>         repete o texto na tela\n");
    printf("  " COR_ROXO "criar" COR_RESET " <arq> <txt>  cria um arquivo com o texto\n");
    printf("  " COR_ROXO "cat" COR_RESET " <arq>          mostra o conteudo de um arquivo\n");
    printf("  " COR_ROXO "cesar cifrar" COR_RESET "       cifra com a cifra de Cesar\n");
    printf("  " COR_ROXO "cesar decifrar" COR_RESET "     decifra com a cifra de Cesar\n");
    printf("  " COR_ROXO "vigenere cifrar" COR_RESET "     cifra com a cifra de Vigenere\n");
    printf("  " COR_ROXO "vigenere decifrar" COR_RESET "   decifra com a cifra de Vigenere\n");
    printf("  " COR_ROXO "logout" COR_RESET "             encerra a sessao atual\n");
    printf("  " COR_ROXO "quem-sou" COR_RESET "           informa o usuario da sessao\n");
}

void cmd_ajuda(void)
{
    char nome[TAM];

    if (ler_palavra(nome) == 0)
    {
        if (logado == 0)
        {
            printf(COR_VERDE "\nPara acessar o terminal, faca login ou registro:\n" COR_RESET);
            printf("  " COR_ROXO "registrar" COR_RESET " <user>   cria uma conta de usuario\n");
            printf("  " COR_ROXO "login" COR_RESET " <user>       inicia uma sessao\n");
            printf("  " COR_ROXO "sair" COR_RESET "               encerra o terminal\n");
        }
        else
        {
            cmd_comandos();
        }
    }
    else if (iguais(nome, "ajuda") == 1)
    {
        printf(COR_VERDE "Sintaxe:" COR_RESET " ajuda ou ajuda <comando>\n");
        printf(COR_AMARELO "Exemplo:" COR_RESET " ajuda cesar\n");
    }
    else if (iguais(nome, "comandos") == 1)
    {
        printf(COR_VERDE "Sintaxe:" COR_RESET " comandos\n");
        printf(COR_AMARELO "Exemplo:" COR_RESET " comandos\n");
    }
    else if (iguais(nome, "sair") == 1)
    {
        printf(COR_VERDE "Sintaxe:" COR_RESET " sair\n");
        printf(COR_AMARELO "Exemplo:" COR_RESET " sair\n");
    }
    else if (iguais(nome, "ec") == 1)
    {
        printf(COR_VERDE "Sintaxe:" COR_RESET " ec <texto>\n");
        printf(COR_AMARELO "Exemplo:" COR_RESET " ec ola mundo\n");
    }
    else if (iguais(nome, "criar") == 1)
    {
        printf(COR_VERDE "Sintaxe:" COR_RESET " criar <arquivo> <texto>\n");
        printf(COR_AMARELO "Exemplo:" COR_RESET " criar msg.txt def\n");
    }
    else if (iguais(nome, "cat") == 1)
    {
        printf(COR_VERDE "Sintaxe:" COR_RESET " cat <arquivo>\n");
        printf(COR_AMARELO "Exemplo:" COR_RESET " cat msg.txt\n");
    }
    else if (iguais(nome, "cesar") == 1)
    {
        printf(COR_VERDE "Sintaxe:" COR_RESET " cesar cifrar -t <texto> <deslocamento>\n");
        printf("         cesar cifrar -f <arquivo> <deslocamento>\n");
        printf("         cesar decifrar -t <texto> <deslocamento>\n");
        printf("         cesar decifrar -f <arquivo> <deslocamento>\n");
        printf("O deslocamento vai de " COR_CIANO "0 a 25" COR_RESET ".\n");
        printf(COR_AMARELO "Exemplo:" COR_RESET " cesar cifrar -t ABC 3\n");
    }
    else if (iguais(nome, "vigenere") == 1)
    {
        printf(COR_VERDE "Sintaxe:" COR_RESET " vigenere cifrar -t \"texto\" <chave>\n");
        printf("         vigenere cifrar -f <arquivo> <chave>\n");
        printf("         vigenere decifrar -t \"texto\" <chave>\n");
        printf("         vigenere decifrar -f <arquivo> <chave>\n");
        printf(COR_AMARELO "Exemplo:" COR_RESET " vigenere cifrar -t ATAQUE SOL\n");
    }
    else if (iguais(nome, "registrar") == 1)
    {
        printf(COR_VERDE "Sintaxe:" COR_RESET " registrar <usuario>\n");
        printf("Pede a senha duas vezes e cria a conta.\n");
        printf("A senha nao pode conter apenas numeros.\n");
        printf(COR_AMARELO "Exemplo:" COR_RESET " registrar ana\n");
    }
    else if (iguais(nome, "login") == 1)
    {
        printf(COR_VERDE "Sintaxe:" COR_RESET " login <usuario>\n");
        printf("Pede a senha e inicia a sessao.\n");
        printf(COR_AMARELO "Exemplo:" COR_RESET " login ana\n");
    }
    else if (iguais(nome, "logout") == 1)
    {
        printf(COR_VERDE "Sintaxe:" COR_RESET " logout\n");
        printf(COR_AMARELO "Exemplo:" COR_RESET " logout\n");
    }
    else if (iguais(nome, "quem-sou") == 1)
    {
        printf(COR_VERDE "Sintaxe:" COR_RESET " quem-sou\n");
        printf(COR_AMARELO "Exemplo:" COR_RESET " quem-sou\n");
    }
    else
    {
        printf(COR_VERMELHO "Comando desconhecido: %s\n" COR_RESET, nome);
    }
}

void cmd_ec(void)
{
    char palavra[TAM];

    if (ler_palavra(palavra) == 0)
    {
        printf(COR_VERMELHO "Erro: " COR_RESET "falta o texto. Uso: ec <texto>\n");
        return;
    }
    printf("%s", palavra);
    while (ler_palavra(palavra) == 1)
    {
        printf(" %s", palavra);
    }
    printf("\n");
}