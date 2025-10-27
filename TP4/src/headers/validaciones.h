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
    USO_VALOR_VOID,
    OK
} TErrorSemantico;

// ====== FUNCIONES DE BÚSQUEDA ======

Info_General *buscar_en_TS(TipoDeTablaSimbolos indice_lista, Info_General *buscado);
Info_General* buscar_variable(Info_General* exp);
Info_General* buscar_funcion(Info_General* exp);

// ====== FUNCIONES DE VALIDACIÓN ATÓMICAS ======

// Validaciones de existencia

TErrorSemantico existe_variable(Info_General *exp);
TErrorSemantico existe_funcion(Info_General *exp);
TErrorSemantico existe_simbolo(Info_General *exp);

// Comparación de tipos

BOOLEANO tipo_es_aritmetico(Info_General* exp);
BOOLEANO tipo_es_void(Info_General* exp);
BOOLEANO tipos_son_identicos(Info_General* exp1, Info_General* exp2);
BOOLEANO tipos_son_compatibles(Info_General* exp1, Info_General* exp2);
BOOLEANO es_lvalue_modificable(Info_General* exp);

// Verificaciones específicas para variables

BOOLEANO es_redeclaracion_variable_mismo_tipo(Info_General* exp);
BOOLEANO es_redeclaracion_variable_distinto_tipo(Info_General* exp);
BOOLEANO es_conflicto_variable_con_funcion(Info_General *exp);

// Verificaciones específicas para funciones

BOOLEANO es_redeclaracion_funcion_mismo_tipo(Info_General *exp);
BOOLEANO es_redeclaracion_funcion_distinto_tipo(Info_General *exp);
BOOLEANO es_redefinicion_funcion(Info_General *exp);
BOOLEANO es_conflicto_funcion_con_variable(Info_General *exp);

// Verificaciones de invocación

TErrorSemantico tiene_cantidad_correcta_argumentos(Info_General *func);
BOOLEANO es_funcion_invocable(Info_General *func);

// Verificaciones de asignación

BOOLEANO es_asignacion_a_const(Info_General *var);
BOOLEANO son_tipos_compatibles_para_asignacion(Info_General* tipo_izq, Info_General* tipo_der);

// Verificaciones de return
BOOLEANO return_tiene_valor_correcto(Info_General* tipo_func, Info_General* tipo_expr, int tiene_valor);

// Variables globales para contexto actual
extern Info_General *funcion_actual;
extern int dentro_de_funcion;