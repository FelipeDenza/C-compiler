#pragma once

#include <headers_esenciales.h>
#include <gestion_memoria.h>

// ====== REGISTRAR SIMBOLOS Y ERRORES ======

void registrar_variable(Info_General *var);
void registrar_funcion(Info_General *func);
void registrar_error(TipoDeError tipo_error, const char *mensaje_error, int linea, int columna);
void registrar_lista_variables(TipoDeDato tipo_gral, Lista *lista_variables);