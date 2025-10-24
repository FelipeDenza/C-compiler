#pragma once

#include <headers_esenciales.h>
#include <gestion_memoria.h>

// ====== REGISTRAR SIMBOLOS Y ERRORES ======

void registrar_variable(TipoDeDato tipo, const char *nombre, unsigned int scope, TipoDeParametro por_referencia, unsigned int linea, unsigned int columna);
void registrar_funcion(TipoDeDato tipo_retorno, const char *nombre, const char *str_parametros, unsigned int linea, unsigned int columna);
void registrar_error(TipoDeError tipo_error, const char *mensaje_error, int linea, int columna);
Lista *registrar_parametros_funcion(const char *str_parametros);

// ====== RECONOCEDORES ======
void encolar_parametros(Lista *lista, const char *str_parametros);
Variable *reconocer_definicion_variable(const char *str_definicion, unsigned int scope_actual, unsigned int linea_actual, unsigned int columna_actual);