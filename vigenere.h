#ifndef VIGENERE_H
#define VIGENERE_H

char vigenere_letra(char letra, char chave[], int *indice, int decifrar);
void vigenere_texto(char texto[], char chave[], int decifrar);

#endif