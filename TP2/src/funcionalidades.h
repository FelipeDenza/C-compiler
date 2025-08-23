#ifndef FUNCIONALIDADES_H
#define FUNCIONALIDADES_H

#include <stddef.h>
#include <stdio.h>
#include "estructuras.h"

NodoGenerico *crearNodo(void *nuevo_elemento, size_t tamElemento);

void cargarDato(DatoCargado *dato, const char *palabra, int linea, int columna);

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
