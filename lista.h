#ifndef LISTA_H
#define LISTA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NOME_FRUTA 20

typedef struct Fruta
{
    int id;
    char nome [NOME_FRUTA];
    struct Fruta* anterior;
    struct Fruta* proximo;
} Fruta;

extern Fruta* primeiro;
extern Fruta* ultimo;

void incluir(Fruta* nova_fruta);
void remover(int id);
int id_existe(int id);
Fruta* buscar(Fruta* fruta, int id);
void desalocar();

#endif