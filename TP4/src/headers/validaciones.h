#pragma once

#include <headers_esenciales.h>

// Validaciones
int validar_redeclaracion_variable(const char *nombre);
int validar_redeclaracion_funcion(const char *nombre);
int validar_nombre_en_uso(const char *nombre);

// Búsqueda
Variable* buscar_variable(const char *nombre);
Funcion* buscar_funcion(const char *nombre);

// Reportar errores
void validar_y_reportar_redeclaracion_variable(const char *nombre, unsigned int linea, unsigned int columna);
void validar_y_reportar_conflicto_simbolo(const char *nombre, unsigned int linea, unsigned int columna, int es_funcion_nueva);