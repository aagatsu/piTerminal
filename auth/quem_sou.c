#include <stdio.h>
#include "../cores.h"
#include "auth.h"

void cmd_quem_sou(void)
{
    if (logado == 1) {
        printf("%s\n", usuario_logado);
    } else {
        printf(COR_AMARELO "Nao ha sessao ativa.\n" COR_RESET);
    }
}
