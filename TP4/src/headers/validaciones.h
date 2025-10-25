#pragma once

#include <headers_esenciales.h>

// ====== TIPOS DE ERRORES SEMÁNTICOS ======
typedef enum {
    TIPOS_DE_DATOS_INVALIDOS = 0,
    IDENTIFICADOR_SIN_DECLARAR,
    REDECLARACION_IDENTIFICADOR_TIPO_DIFERENTE,
    REDECLARACION_IDENTIFICADOR_MISMO_TIPO_DISTINTOS_DATOS,
    REDECLARACION_IDENTIFICADOR_MISMO_TIPO_MISMOS_DATOS,
    REDEFINICION_FUNCION,
    FUNCION_SIN_DECLARAR,
    INVOCACION_INCORRECTA,
    INVOCACION_FUNCION_MENOS_ARGUMENTOS,
    INVOCACION_FUNCION_MAS_ARGUMENTOS,
    INVOCACION_FUNCION_ASIGNACION_TIPOS_INCOMPATIBLES,
    INVOCACION_DE_FUNCION_OPERANDO_CON_VOID,
    INICIALIZACION_VARIABLE_NO_COMPATIBLE,
    REASIGNACION_A_CONSTANTE,
    ASIGNACION_L_VALUE_NO_MODIFICABLE,
    RETURN_SIN_VALOR,
    RETURN_TIPO_INCORRECTO,
} TErrorSemantico;

// ====== FUNCIONES DE BÚSQUEDA ======
Info_General* buscar_variable(const char *nombre);
Info_General* buscar_funcion(const char *nombre);

// ====== FUNCIONES DE VALIDACIÓN ======
// Validaciones básicas
int validar_redeclaracion_variable(const char *nombre);
int validar_redeclaracion_funcion(const char *nombre);
int validar_nombre_en_uso(const char *nombre);
int validar_variable_no_declarada(const char *nombre);
int validar_funcion_no_declarada(const char *nombre);

// Comparación de tipos
int tipos_son_compatibles(TipoDeDato tipo1, TipoDeDato tipo2);
int tipos_son_identicos(TipoDeDato tipo1, TipoDeDato tipo2);
int tipo_es_aritmetico(TipoDeDato tipo);
int tipo_es_void(TipoDeDato tipo);

// ====== VALIDACIONES SEMÁNTICAS COMPLETAS ======

// 1. Control de tipos en operador de multiplicación
void validar_operacion_multiplicacion(TipoDeDato tipo_izq, TipoDeDato tipo_der, 
                                       unsigned int linea, unsigned int columna);

// 2. Control de declaración de símbolos
void validar_declaracion_variable(const char *nombre, TipoDeDato tipo,
                                  unsigned int linea, unsigned int columna);
void validar_declaracion_funcion(const char *nombre, TipoDeDato tipo_retorno,
                                 Lista *parametros, int es_definicion,
                                 unsigned int linea, unsigned int columna);

// 3. Validación de invocación de funciones
void validar_invocacion_funcion(const char *nombre, Lista *argumentos,
                                unsigned int linea, unsigned int columna);
void validar_uso_identificador(const char *nombre, unsigned int linea, unsigned int columna);

// 4. Validación de asignación
void validar_asignacion(Info_General *var_izq, TipoDeDato tipo_der, int es_inicializacion,
                       unsigned int linea, unsigned int columna);
void validar_lvalue(Info_General *var, int linea, unsigned int columna);

// 5. Validación de return
void validar_sentencia_return(TipoDeDato tipo_retorno_funcion, TipoDeDato tipo_expresion,
                              int tiene_valor, unsigned int linea, unsigned int columna);

// ====== FUNCIONES AUXILIARES DE REPORTE ======
void validar_y_reportar_redeclaracion_variable(const char *nombre, 
                                               unsigned int linea, unsigned int columna);
void validar_y_reportar_conflicto_simbolo(const char *nombre, 
                                          unsigned int linea, unsigned int columna, 
                                          int es_funcion_nueva);

// Variables globales para contexto actual
extern Info_General *funcion_actual;
extern int dentro_de_funcion;