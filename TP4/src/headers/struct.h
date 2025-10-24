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
    SCOPE_BLOQUE_NESTED,
    SCOPE_BLOQUE_NESTED_2,
    SCOPE_BLOQUE_NESTED_3,
    SCOPE_BLOQUE_NESTED_4,
    SCOPE_BLOQUE_NESTED_5,
    SCOPE_BLOQUE_NESTED_6,
    SCOPE_BLOQUE_NESTED_7,
    SCOPE_BLOQUE_NESTED_8,
    SCOPE_BLOQUE_NESTED_9,
    SCOPE_BLOQUE_NESTED_10,
    CANT_SCOPES
} Scopes;
// Mejor que sobre por si a algun loquito se le ocurre hacer 10 for anidados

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
    unsigned int esUnsigned  : 1;   // booleano
    unsigned int esConst     : 1;   // booleano
    unsigned int esPuntero   : 1;   // booleano
    unsigned int esShort     : 1;   // booleano
    unsigned int esLong      : 2;   // long puede ser long o long long
    // El (: 1) indica la cantidad de bits que usa el campo, es decir q solo puede ser 1 o 0 (booleano)
} TipoDeDato;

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
    Info_General *info;
    unsigned int scope;
    TipoDeParametro por_referencia;
} Variable;

typedef struct {
    Info_General *info;
    Lista *parametros;
} Funcion;


// Sentencia, SintacticaNoReconocida, CadenaNoReconocida, son Info_General con tipo == TIPO_NO_CORRESPONDE


// ====== VARIABLES GLOBALES ======
// Para el reporte se usa la Tabla de simbolos y los Listados de errores

extern const char* g_TipoDeDatoSimpleStrings[CANT_TIPO_DE_DATO];                // [] Nombres de los tipos de datos simples
extern const char* g_ModificadoresDeTipoStrings[CANT_MODIFICADORES_DE_TIPO];    // [] Nombres de los modificadores de tipo

extern Lista *g_TablaDeSimbolos[CANT_TABLA_SIMBOLOS];                            // [Variables Declaradas, Funciones Declaradas y Definidas]
extern Lista *g_ListadosDeErrores[CANT_LISTADOS_ERRORES];                        // [Errores semánticos, Errores sintácticos, Errores léxicos]