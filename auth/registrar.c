#include <stdio.h>
#include "../cores.h"
#include "../entrada.h"
#include "auth.h"

void cmd_registrar(void)
{
    FILE *arquivo;
    char usuario[TAM];
    char extra[TAM];
    char senha1[TAM];
    char senha2[TAM];
    char senha_guardada[TAM];
    char outra[TAM];

    if (ler_palavra(usuario) == 0) {
        printf(COR_VERMELHO "Erro: " COR_RESET "falta o nome de usuario. Uso: registrar <usuario>\n");
        return;
    }
    if (ler_palavra(extra) == 1) {
        printf(COR_VERMELHO "Erro: " COR_RESET "argumentos demais. Uso: registrar <usuario>\n");
        return;
    }
    if (usuario[0] == '\0' || tem_espaco(usuario) == 1 ||
        tamanho(usuario) > LIMITE_USUARIO) {
        printf(COR_VERMELHO "Erro: " COR_RESET "nome de usuario invalido (vazio, com espacos ou maior que %d).\n",
               LIMITE_USUARIO);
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
    if (tamanho(senha1) > LIMITE_USUARIO) {
        printf(COR_VERMELHO "Erro: " COR_RESET "senha muito longa (maximo %d letras).\n",
               LIMITE_USUARIO);
        return;
    }
    if (tem_espaco(senha1) == 1 || tem_aspas(senha1) == 1) {
        printf(COR_VERMELHO "Erro: " COR_RESET "a senha nao pode ter espacos nem aspas.\n");
        return;
    }
    if (tem_somente_numeros(senha1) == 1) {
        printf(COR_VERMELHO "Erro: " COR_RESET "a senha nao pode conter apenas numeros.\n");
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

    transformar_senha(senha1, senha_guardada);

    arquivo = fopen(ARQ_USUARIOS, "a");
    if (arquivo == NULL) {
        printf(COR_VERMELHO "Erro: " COR_RESET "nao foi possivel gravar em %s.\n",
               ARQ_USUARIOS);
        return;
    }
    fprintf(arquivo, "%s %s\n", usuario, senha_guardada);
    fclose(arquivo);

    printf(COR_VERDE "Usuario %s cadastrado com sucesso, agora voce poder fazer o login para ver os comandos!\n" COR_RESET, usuario);
}
