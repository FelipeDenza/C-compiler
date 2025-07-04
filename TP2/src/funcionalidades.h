#ifndef FUNCIONALIDADES_H
#define FUNCIONALIDADES_H

#include <stddef.h>
#include "estructuras.h"

NodoGenerico *crearNodo(void *nuevo_elemento, size_t tamElemento);

void insertarInicio(NodoGenerico **lista, void *elemento, size_t tamElemento);

void insertarFinal(NodoGenerico **lista, void *elemento, size_t tamElemento);

void insertarOrdenado(NodoGenerico **lista, void *nuevo_elemento, size_t tamElemento, int (*cmp)(const void *, const void *));

void insertarOperador(NodoGenerico **lista, void *nuevo_elemento, size_t tamElemento);

int compararChar(const void* a, const void* b);

int compararInt(const void *a, const void *b);

int compararHexa(const void *a, const void *b);

int compararOctal(const void *a, const void *b);

int compararCadenaLongitud(const void *a, const void *b);

void cargarDato(DatoCargado *dato, char *palabra, int linea, int columna);

void imprimirIdentificadores(NodoGenerico *lista);

void imprimirPR(NodoGenerico *lista);

void imprimirEnteros(NodoGenerico *lista, int base);

void imprimirReales(NodoGenerico *lista);

void imprimirCaracteres(NodoGenerico *lista);

void imprimirLiteralCadena(NodoGenerico *lista) ;

void imprimirOperadorPuntuacion(NodoGenerico *lista);

void imprimirNoReconocidas(NodoGenerico *lista);

#endif
