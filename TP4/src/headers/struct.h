#pragma once

// ====== ENUMS ======

typedef enum {
    TIPO_NO_CORRESPONDE = -1, 
    TIPO_VOID, TIPO_CHAR, TIPO_SHORT, TIPO_INT, TIPO_FLOAT, 
    TIPO_DOUBLE, TIPO_STRUCT, TIPO_UNION, TIPO_ENUM, 
    CANT_TIPO_DE_DATO
} TipoDeDatoSimple;

typedef enum {
    MOD_UNSIGNED = 0,
    MOD_CONST,
    MOD_PUNTERO,
    MOD_SHORT,
    MOD_LONG,
    MOD_LONG_LONG,
    CANT_MODIFICADORES_DE_TIPO
} ModificadorDeTipo;

typedef enum {
    POR_VALOR = 0,
    POR_REFERENCIA
} TipoDeParametro;

typedef enum {
    ERROR_SEMANTICO = 0,
    ERROR_SINTACTICO,
    ERROR_LEXICO,
    CANT_LISTADOS_ERRORES
} TipoDeError;

typedef enum {
    VARIABLES_DECLARADAS = 0,
    FUNCIONES_DECLARADAS,
    CANT_TABLA_SIMBOLOS
} TipoDeTablaSimbolos;

typedef enum {
    SCOPE_GLOBAL = 0,
    SCOPE_FUNCION,
    SCOPE_BLOQUE,
    CANT_SCOPES
} Scopes;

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

typedef struct {
    TipoDeDatoSimple tipo;
    int esUnsigned : 1;
    int esConst : 1;
    int esPuntero : 1;
    int esShort : 1;
    int esLong : 2;  // 0=no, 1=long, 2=long long
    int esArray : 1;
    unsigned int tamanioArray;
} TipoDeDato;

// ====== STRUCTS PARTICULARES ======

typedef struct {
    char *nombre;  // Cambiado de const char* a char*
    TipoDeDato tipo;
    unsigned int linea;
    unsigned int columna;
} Info_General;

typedef struct {
    Info_General *info;
    unsigned int scope;
    TipoDeParametro por_referencia;
} Variable;

typedef struct {
    Info_General *info;
    Lista *parametros;
    int es_definicion;  // 0 = declaración, 1 = definición
} Funcion;

// ====== VARIABLES GLOBALES ======

extern const char* g_TipoDeDatoSimpleStrings[CANT_TIPO_DE_DATO];
extern const char* g_ModificadoresDeTipoStrings[CANT_MODIFICADORES_DE_TIPO];

extern Lista *g_TablaDeSimbolos[CANT_TABLA_SIMBOLOS];
extern Lista *g_ListadosDeErrores[CANT_LISTADOS_ERRORES];