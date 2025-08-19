#ifndef STRUCTS_H
#define STRUCTS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Nodo {
    void *dato;
    struct Nodo *sig;
} Nodo;

typedef struct {
    Nodo *primero;   
    Nodo *ultimo;    
    int cant;       
    void (*destructor)(void *);
} Cola;


typedef struct {
    char *nombre;
    char *tipo;
    int linea;
} Variable;

typedef struct {
    char *nombre;
    char *tipo;
    char *parametros;
    char *retorno;
    int linea;
} Funcion;

typedef struct {
    char *tipo;
    int linea;
    int columna;
} Sentencia;

typedef struct {
    char *cadena;
    int linea;
} SintacticaNoReconocida;

typedef struct {
    char *cadena;
    int linea;
    int columna;
} CadenaNoReconocida;

extern Cola *variables;
extern Cola *funciones;
extern Cola *sentencias;
extern Cola *sintacticas_no_reconocidas;
extern Cola *cadenas_no_reconocidas;

#endif