#ifndef ENTRADA_H
#define ENTRADA_H

#define TAM 256

// Declaradas aqui, definidas em entrada.c
extern char linha[TAM];
extern int pos;

int iguais(char a[], char b[]);
int ler_linha(void);
int ler_palavra(char destino[]);
int tem_barra(char nome[]);

#endif
