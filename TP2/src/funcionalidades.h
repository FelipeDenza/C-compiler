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

void imprimirIdentificadores(NodoGenerico *lista, FILE *output);

void imprimirPR(NodoGenerico *lista, FILE *output);

void imprimirEnteros(NodoGenerico *lista, int base, FILE *output);

void imprimirReales(NodoGenerico *lista, FILE *output);

void imprimirCaracteres(NodoGenerico *lista, FILE *output);

void imprimirLiteralCadena(NodoGenerico *lista, FILE *output);

void imprimirOperadorPuntuacion(NodoGenerico *lista, FILE *output);

void imprimirNoReconocidas(NodoGenerico *lista, FILE *output);

void imprimirResultados(FILE *output);

#endif
