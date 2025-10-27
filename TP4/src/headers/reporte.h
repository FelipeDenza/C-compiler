#pragma once

#include <headers_esenciales.h>

// Funciones de reporte
void generar_reporte(void);
void generar_reporte_variables(void);
void generar_reporte_funciones(void);
void generar_reporte_errores_semanticos(void);
void generar_reporte_errores_sintacticos(void);
void generar_reporte_errores_lexicos(void);

// Funciones auxiliares
char *print_tipo_de_dato(TipoDeDato tipo);
void print_lista_parametros(Lista *parametros);
char *crear_cadena_firma_funcion(const Info_General *func, int como_puntero);
char *print_tipo_info(const Info_General *info);