#ifndef REPORTE_H
#define REPORTE_H

#include "structs.h"

typedef void (*ImprimirItemFunc)(FILE *salida, void *item);

//void imprimir_reporte(char* destino);
void imprimir_reporte(FILE *destino);
void imprimir_lista(FILE *salida, const char *titulo, Nodo *lista, ImprimirItemFunc imprimirItem);
void imprimir_variable_item(FILE *salida, void *item);
void imprimir_funcion_item(FILE *salida, void *item);
void imprimir_sentencia_item(FILE *salida, void *item);
void imprimir_sintactica_no_reconocida_item(FILE *salida, void *item);
void imprimir_cadena_no_reconocida_item(FILE *salida, void *item);

#endif