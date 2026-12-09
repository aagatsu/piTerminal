#include <stdio.h>
#include "../cores.h"
#include "../entrada.h"
#include "auth.h"

void cmd_login(void)
{
    char usuario[TAM];
    char extra[TAM];
    char senha[TAM];
    char senha_transformada[TAM];
    char guardada[TAM];

    if (logado == 1) {
        printf(COR_VERMELHO "Erro: " COR_RESET "ja existe uma sessao ativa (%s). Use logout antes.\n",
               usuario_logado);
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
    if (tamanho(senha) > LIMITE_USUARIO) {
        printf(COR_VERMELHO "Erro: " COR_RESET "senha incorreta.\n");
        return;
    }

    transformar_senha(senha, senha_transformada);

    if (iguais(senha_transformada, guardada) == 0) {
        printf(COR_VERMELHO "Erro: " COR_RESET "senha incorreta.\n");
        return;
    }

    logado = 1;
    copiar(usuario_logado, usuario);
    printf(COR_VERDE "Bem-vindo, %s! digite:" COR_AMARELO" 'comandos' " COR_VERDE "para ver a lista de comandos.\n" COR_RESET, usuario_logado);
}
