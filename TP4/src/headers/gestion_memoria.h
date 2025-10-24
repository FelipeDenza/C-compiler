#pragma once

#include "struct.h"

// Declaraciones forward de destructores
void destruir_generico(void *dato);
void destruir_variable(void *dato);
void destruir_funcion(void *dato);

// Inicializadores
void inicializar_listas_globales(void);
void destruir_listas_globales(void);

// Generadores
Nodo* crear_nodo(void *dato);
Info_General *generar_info_general(const char *nombre, TipoDeDato tipo, int linea, int columna);
TipoDeDato generar_tipo_de_dato(TipoDeDatoSimple tipo_base, int esUnsigned, int esConst, int esPuntero, int esShort, int esLong);

// Agregadores
void agregar_a_lista(Lista *lista, void *dato);
void registrar_variable(TipoDeDato tipo, const char *nombre, unsigned int scope, TipoDeParametro por_referencia, unsigned int linea, unsigned int columna);
void registrar_funcion(TipoDeDato tipo_retorno, const char *nombre, Lista *parametros, unsigned int linea, unsigned int columna);
void registrar_error(TipoDeError tipo_error, const char *mensaje_error, int linea, int columna);
Lista *registrar_parametros_funcion(Info_General **parametros_info, unsigned int cantidad_parametros);

// Destructores
void destruir_lista(Lista *lista);