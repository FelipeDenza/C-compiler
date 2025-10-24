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
TipoDeDato generar_tipo_de_dato(TipoDeDatoSimple tipo_base, int esUnsigned, int esConst, int esPuntero, int esShort, int esLong, int esArray, unsigned int tamanioArray);

// ====== AGREGADORES ======
void agregar_a_lista(Lista *lista, void *dato);