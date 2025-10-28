#pragma once

#include <headers_esenciales.h>


// ====== DESTRUCTORES (primero para que estén disponibles) ======
void destruir_generico(void *dato);
void destruir_lista(Lista *lista);
void destruir_listas_globales();

// ====== INICIALIZADORES y GENERADORES ======
void inicializar_listas_globales();
Lista *crear_lista(void (*destructor)(void *));
Nodo* crear_nodo(void *dato);
Info_General *generar_info_general(const char *nombre, TipoDeDato tipo, BOOLEANO esDefinicion, Lista *lista_parametros, int linea, int columna);
Info_General *duplicar_info_general(Info_General *info);
TipoDeDato generar_tipo_de_dato(TipoDeDatoSimple tipo_base, BOOLEANO esUnsigned, BOOLEANO esConst, BOOLEANO esPuntero, BOOLEANO esShort, unsigned int esLong, BOOLEANO esArray, unsigned int tamanioArray);

// ====== AGREGADORES ======
void agregar_a_lista(Lista *lista, void *dato);