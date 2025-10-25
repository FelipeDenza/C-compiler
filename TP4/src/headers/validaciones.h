#pragma once

#include <headers_esenciales.h>

//Tipos de errores
typedef enum {
    TIPOS_DE_DATOS_INVALIDOS = 0,
    IDENTIFICADOR_SIN_DECLARAR,
    REDECLARACION_IDETIFICADOR_TIPO_DIFERENTE,
    REDECLARACION_IDENTIFICADOR_MISMO_TIPO_DISTINTOS_DATOS,
    REDECLARACION_IDENTIFICADOR_MISMO_TIPO_MISMOS_DATOS,
    REDECLARACION_IDENTIFICADOR_FUNCION_MISMO_NOMBRE_MISMOS_PARAMETROS,
    FUNCION_SIN_DECLARAR,
    INVOCACION_INCORRECTA,
    INVOCACION_FUNCION_MENOS_ARGUMENTOS,
    INVOCACION_FUNCION_MAS_ARGUMENTOS,
    INVOCACION_FUNCION_ASIGNACION_TIPOS_INCOMPATIBLES,
    INVOCACION_DE_FUNCION_OPERANDO_CON_VOID,
    INICIALIZACION_VARIABLE_NO_COMPATIBLE,
    REASIGNACION_A_CONSTANTE,
    ASIGNACION_L_VALUE_NO_MODIFICABLE,
    RETURN_TIPO_INCORRECTO,
}TErrorSemantico;



// Validaciones
int validar_tipo_de_dato(const char *nombre);
int validar_identificador_sin_declarar(const char *nombre);
int validar_redeclaracion_variable(const char *nombre);
int validar_redeclaracion_varia(const char *nombre);
int validar_(const char *nombre);
int validar_redeclaracion_funcion(const char *nombre);
int validar_nombre_en_uso(const char *nombre);

// Búsqueda
Variable* buscar_variable(const char *nombre);
Funcion* buscar_funcion(const char *nombre);

// Reportar errores
void validar_y_reportar_redeclaracion_variable(const char *nombre, unsigned int linea, unsigned int columna);
void validar_y_reportar_conflicto_simbolo(const char *nombre, unsigned int linea, unsigned int columna, int es_funcion_nueva);