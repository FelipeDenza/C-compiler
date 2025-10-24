#pragma once

// ====== DEFINES ======
#define CANTIDAD_LISTAS 2

// ====== ENUMS ======

typedef enum {
    TIPO_NO_CORRESPONDE = -1,
    TIPO_VOID, TIPO_CHAR, TIPO_UNSIGNED_CHAR, TIPO_SHORT, TIPO_UNSIGNED_SHORT,
    TIPO_INT, TIPO_UNSIGNED_INT, TIPO_LONG, TIPO_UNSIGNED_LONG, TIPO_FLOAT,
    TIPO_DOUBLE, TIPO_LONG_DOUBLE, TIPO_STRUCT, TIPO_UNION, TIPO_ENUM,
    CANTIDAD_TIPO_DE_DATO
} TipoDeDato;

typedef enum {
    POR_VALOR = 0,
    POR_REFERENCIA
} TipoDeParametro;

// ====== STRUCTS GENERICOS ======

typedef struct Nodo{
    void *dato;
    struct Nodo *siguiente;
} Nodo;

typedef struct {
    Nodo *inicio;
    Nodo *fin;
    unsigned int cantidad;
    void (*destructor)(void *);
} Lista;

// ====== STRUCTS PARTICULARES ======

typedef struct {
    const char *nombre;
    TipoDeDato tipo;
    unsigned int linea;
    unsigned int columna;
} Info_General;

// - El Scope o Ambito, indica el nivel de profundidad de la variable,
// - 0 Global, 1 Funcion, 2+ Bloque (los bloques pueden ser if, for, while, etc)
// - por_referencia es un bool para el tipo de parametro, 0 -> Valor : 1 -> Referencia (*var)
typedef struct {
    Info_General info;
    unsigned int scope;
    TipoDeParametro por_referencia;
} Variable;

typedef struct {
    Info_General info;
    Lista *parametros;
} Funcion;

// Sentencia, SintacticaNoReconocida, CadenaNoReconocida, son Info_General con tipo == TIPO_NO_CORRESPONDE

// ====== VARIABLES GLOBALES ======

extern Lista g_TablaDeSimbolos[CANTIDAD_LISTAS];                    // contiene listas de variables y funciones (semanticas)
extern const char* g_TipoDeDatoStrings[CANTIDAD_TIPO_DE_DATO];      // contiene los strings de los tipos de datos (para imprimirlos)