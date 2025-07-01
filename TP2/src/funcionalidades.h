#ifndef FUNCIONALIDADES_H
#define FUNCIONALIDADES_H

#include <stddef.h>
#include "estructuras.h"

NodoConstante *crearNodo(void *nuevo_elemento, size_t tamElemento);

void insertarInicio(NodoConstante **lista, void *elemento, size_t tamElemento);

void imprimirEnteros(NodoConstante *lista, int base);

void imprimirReales(NodoConstante *lista);

void imprimirConstCaracter(NodoConstante *lista);

#endif
