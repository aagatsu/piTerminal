#include <stdio.h>
#include "../cores.h"
#include "auth.h"

int encerrar_sessao(void)
{
    if (logado == 0) {
        return 0;
    }
    printf("Sessao encerrada.\n");
    logado = 0;
    usuario_logado[0] = '\0';
    return 1;
}

void cmd_logout(void)
{
    if (encerrar_sessao() == 0) {
        printf(COR_AMARELO "Nao ha usuario logado.\n" COR_RESET);
    }
}
