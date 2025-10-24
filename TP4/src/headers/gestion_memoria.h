#pragma once

#include <headers_esenciales.h>


// ====== DESTRUCTORES (primero para que estén disponibles) ======
void destruir_generico(void *dato);
void destruir_variable(void *dato);
void destruir_funcion(void *dato);
void destruir_lista(Lista *lista);
void destruir_listas_globales();

// ====== INICIALIZADORES y GENERADORES ======
void inicializar_listas_globales();
Lista *crear_lista(void (*destructor)(void *));
Nodo* crear_nodo(void *dato);
Info_General *generar_info_general(const char *nombre, TipoDeDato tipo, int linea, int columna);
TipoDeDato generar_tipo_de_dato(TipoDeDatoSimple tipo_base, BOOLEANO esUnsigned, BOOLEANO esConst, BOOLEANO esPuntero, BOOLEANO esShort, unsigned int esLong, BOOLEANO esArray, unsigned int tamanioArray);
Variable *generar_variable(const char *nombre, TipoDeDato tipo, Scopes scope, BOOLEANO por_referencia, unsigned int linea, unsigned int columna);

// ====== AGREGADORES ======
void agregar_a_lista(Lista *lista, void *dato);