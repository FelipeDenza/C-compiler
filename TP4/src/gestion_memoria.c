#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <struct.h>

// ====== INICIALIZADORES ======

void inicializar_listas_globales() {
    // Inicializar listas en la tabla de simbolos
    inicializar_lista(&g_TablaDeSimbolos[VARIABLES_DECLARADAS], destruir_variable);
    inicializar_lista(&g_TablaDeSimbolos[FUNCIONES_DECLARADAS], destruir_funcion);

    // Inicializar listas en los listados de errores
    for (int i = 0; i < CANT_LISTADOS_ERRORES; i++) {
        inicializar_lista(&g_ListadosDeErrores[i], destruir_generico);
    }
}

void inicializar_lista(Lista *lista, void (*destructor)(void *)) {
    lista->inicio = NULL;
    lista->fin = NULL;
    lista->cantidad = 0;
    lista->destructor = destructor;
}

// ====== GESTION NODOS ======

// ====== DESTRUCTORES ======

void destruir_lista(Lista *lista) {
    Nodo *actual = lista->inicio;
    while (actual != NULL) {
        Nodo *siguiente = actual->siguiente;
        lista->destructor(actual->dato);
        free(actual);
        actual = siguiente;
    }
}

void destruir_generico(void *dato) {
    Info_General *info = (Info_General *)dato;
    free(info->nombre);
    free(info);
}
void destruir_variable(void *dato) {
    Variable *var = (Variable *)dato;
    destruir_generico(&var->info);
    free(var);
}
void destruir_funcion(void *dato) {
    Funcion *func = (Funcion *)dato;
    destruir_generico(&func->info);
    destruir_lista(func->parametros);
    free(func->parametros);
    free(func);
}