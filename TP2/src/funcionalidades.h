#ifndef FUNCIONALIDADES_H
#define FUNCIONALIDADES_H

#include <stddef.h>
#include "estructuras.h"

NodoGenerico *crearNodo(void *nuevo_elemento, size_t tamElemento);

void insertarInicio(NodoGenerico **lista, void *elemento, size_t tamElemento);

void insertarFinal(NodoGenerico **lista, void *elemento, size_t tamElemento);

void insertarOrdenado(NodoGenerico **lista, void *nuevo_elemento, size_t tamElemento, int (*cmp)(const void *, const void *));

int compararChar(const void* a, const void* b);

int compararCadena(const void* a, const void* b);

void imprimirIdentificadores(NodoGenerico *lista);

void imprimirPRAlmacenamiento(NodoGenerico *lista);

void imprimirPREspecificadorTipo(NodoGenerico *lista);

void imprimirEnteros(NodoGenerico *lista, int base);

void imprimirReales(NodoGenerico *lista);

void imprimirConstCaracter(NodoGenerico *lista);

void imprimirLiteralCadena(NodoGenerico *lista) ;

void imprimirOperadorPuntuacion(NodoGenerico *lista);

void imprimirNoReconocidas(NodoGenerico *lista);

#endif
