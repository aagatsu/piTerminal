#include <stdio.h>
#include "cores.h"
#include "entrada.h"
#include "comandos.h"
#include "arquivos.h"
#include "cesar.h"
#include "auth/auth.h"

/* Comandos permitidos sem sessao ativa */
static int comando_livre(char comando[])
{
    return iguais(comando, "login") == 1 ||
           iguais(comando, "registrar") == 1 ||
           iguais(comando, "ajuda") == 1 ||
           iguais(comando, "sair") == 1;
}

int main(void){
    char comando[TAM];
    int continuar = 1;

    printf(COR_CIANO "==============================================================================\n");
    printf("                                      MATRIX\n");
    printf("==============================================================================\n\n" COR_RESET);

    printf("Terminal PI II - digite " COR_AMARELO " 'ajuda' " COR_RESET " para consultar as opcoes de acesso.\n");

    while (continuar == 1) {
        if (logado == 1) {
            printf(COR_VERDE "%s" COR_RESET "> ", usuario_logado);
        } else {
            printf("> ");
        }
        fflush(stdout);

        if (ler_linha() == 0) {
            break;
        }
        pos = 0;
        if (ler_palavra(comando) == 0) {
            continue;
        }

        /* Bloqueio: sem sessao, so os comandos livres */
        if (logado == 0 && comando_livre(comando) == 0) {
            printf(COR_VERMELHO "Acesso negado: " COR_RESET
                   "faca login ou registre-se primeiro.\n");
            continue;
        }

        if (iguais(comando, "ajuda") == 1) {
            cmd_ajuda();
        } else if (iguais(comando, "comandos") == 1) {
            cmd_comandos();
        } else if (iguais(comando, "sair") == 1) {
            encerrar_sessao();
            printf("Ate logo!\n");
            continuar = 0;
        } else if (iguais(comando, "ec") == 1) {
            cmd_ec();
        } else if (iguais(comando, "criar") == 1) {
            cmd_criar();
        } else if (iguais(comando, "cat") == 1) {
            cmd_cat();
        } else if (iguais(comando, "cesar") == 1) {
            cmd_cesar();
        } else if (iguais(comando, "vigenere") == 1) {
            cmd_vigenere();
        } else if (iguais(comando, "registrar") == 1) {
            cmd_registrar();
        } else if (iguais(comando, "login") == 1) {
            cmd_login();
        } else if (iguais(comando, "logout") == 1) {
            cmd_logout();
        } else if (iguais(comando, "quem-sou") == 1) {
            cmd_quem_sou();
        } else {
            printf(COR_AMARELO "Comando desconhecido: %s (digite ajuda)\n" COR_RESET, comando);
        }
    }
    return 0;
}