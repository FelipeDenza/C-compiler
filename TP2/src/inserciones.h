#include "estructuras.h"
#include "funcionalidades.h"

#ifndef INSERCIONES_H
#define INSERCIONES_H

void insertarInicio(NodoGenerico **lista, void *elemento, size_t tamElemento);

void insertarFinal(NodoGenerico **lista, void *elemento, size_t tamElemento);

void insertarOrdenado(NodoGenerico **lista, void *nuevo_elemento, size_t tamElemento, int (*cmp)(const void *, const void *));

void insertarOperador(NodoGenerico **lista, void *nuevo_elemento, size_t tamElemento);

void insertarPR(NodoGenerico **lista, const char *palabra, int linea_actual, int *columna_actual, int longitud);

#endif