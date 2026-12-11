#ifndef AUTH_H
#define AUTH_H

#include "../entrada.h"

#define ARQ_USUARIOS "usuarios.txt"
#define LIMITE_USUARIO 50

extern int logado;
extern char usuario_logado[TAM];

int tamanho(char texto[]);
int tem_espaco(char texto[]);
int tem_aspas(char texto[]);
int tem_somente_numeros(char texto[]);
void copiar(char destino[], char origem[]);
void transformar_senha(char senha[], char transformada[]);
int buscar_usuario(char nome[], char guardada[]);
int pedir_senha(char mensagem[], char destino[]);

void cmd_registrar(void);
void cmd_login(void);
void cmd_logout(void);
void cmd_quem_sou(void);
int encerrar_sessao(void);

#endif
