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
    OK
} TErrorSemantico;

// ====== FUNCIONES DE BÚSQUEDA ======
Info_General* buscar_variable(Info_General *exp);
Info_General* buscar_funcion(Info_General *exp);

// ====== FUNCIONES DE VALIDACIÓN ATÓMICAS ======
// Solo verifican una condición y retornan TRUE/FALSE

// Validaciones de existencia
int existe_variable(Info_General *exp);
int existe_funcion(Info_General *exp);
int existe_simbolo(Info_General *exp);

// Comparación de tipos
int tipos_son_compatibles(Info_General* tipo1, Info_General* tipo2);
int tipos_son_identicos(Info_General* tipo1, Info_General* tipo2);
int tipo_es_aritmetico(Info_General* tipo);
int tipo_es_void(Info_General* tipo);
int es_lvalue_modificable(Info_General* tipo);

// Verificaciones específicas para variables
int es_redeclaracion_variable_mismo_tipo(Info_General* exp);
int es_redeclaracion_variable_distinto_tipo(Info_General* exp);
int es_conflicto_variable_con_funcion(Info_General *exp);

// Verificaciones específicas para funciones
int es_redeclaracion_funcion_mismo_tipo(Info_General *exp);
int es_redeclaracion_funcion_distinto_tipo(Info_General *exp);
int es_redefinicion_funcion(Info_General *exp);
int es_conflicto_funcion_con_variable(Info_General *exp);

// Verificaciones de invocación
int tiene_cantidad_correcta_argumentos(Info_General *func);
int es_funcion_invocable(Info_General *info);

// Verificaciones de asignación
int es_asignacion_a_const(Info_General *var);
int son_tipos_compatibles_para_asignacion(Info_General* tipo_izq, Info_General* tipo_der);

// Verificaciones de return
//int return_tiene_valor_correcto(TipoDeDato tipo_func, TipoDeDato tipo_expr, int tiene_valor);

// Variables globales para contexto actual
extern Info_General *funcion_actual;
extern int dentro_de_funcion;