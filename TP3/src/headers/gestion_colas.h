#ifndef GESTION_MEMORIA_H
#define GESTION_MEMORIA_H

#include "structs.h"

void instanciar_colas();
void inicializar_cola(Cola *cola, void (*destructor)(void *));

void encolar(Cola *cola, void *dato);
void encolar_variable(char *nombre, char *tipo, int linea);
void encolar_funcion(char *nombre, char *tipo, char *parametros, char *retorno, int linea);
void encolar_sentencia(char *tipo, int linea, int columna);
void encolar_sintactica_no_reconocida(char *cadena, int linea);
void encolar_cadena_no_reconocida(char *cadena, int linea, int columna);

/*-------- Liberar Memoria --------*/
void liberar_memoria();
void liberar_cola(Cola *cola);
void liberar_variable(void *var);
void liberar_funcion(void *func);
void liberar_sentencia(void *sent);
void liberar_sintactica_no_reconocida(void *sint);
void liberar_cadena_no_reconocida(void *var);

/*-------- Ordenar Sentencias --------*/
void ordenar_sentencias();

#endif