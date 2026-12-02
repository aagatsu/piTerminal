#include <stdio.h>
#include <string.h>
#include "comandos.h"
#include "cores.h"
#include "entrada.h"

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
