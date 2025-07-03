#ifndef FUNCIONALIDADES_H
#define FUNCIONALIDADES_H

#include <stddef.h>
#include "estructuras.h"

NodoGenerico *crearNodo(void *nuevo_elemento, size_t tamElemento);

void insertarInicio(NodoGenerico **lista, void *elemento, size_t tamElemento);

void insertarOrdenado(NodoGenerico **lista, void *nuevo_elemento, size_t tamElemento, int (*cmp)(const void *, const void *));

void imprimirEnteros(NodoGenerico *lista, int base);

int compararChar(const void* a, const void* b);

void imprimirReales(NodoGenerico *lista);

void imprimirConstCaracter(NodoGenerico *lista);

void imprimirLiteralCadena(NodoGenerico *lista) ;

void imprimirOperadorPuntuacion(NodoGenerico *lista, const char* caracter);

#endif
