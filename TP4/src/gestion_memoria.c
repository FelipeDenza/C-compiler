#include <gestion_memoria.h>

// ====== DESTRUCTORES (primero para que estén disponibles) ======

void destruir_generico(void *dato) {
    if (!dato) return;
    
    Info_General *info = (Info_General *)dato;
    /* Liberar nombre solo si fue asignado en heap (strdup en generar_info_general) */
    if (info->nombre) {
        free(info->nombre);
        info->nombre = NULL;
    }
    /* Si tiene lista de parámetros asociada, destruirla (evita fugas) */
    if (info->lista_parametros) {
        destruir_lista(info->lista_parametros);
        info->lista_parametros = NULL;
    }
    free(info);
}
void destruir_lista(Lista *lista) {
    if (!lista) return;
    
    Nodo *actual = lista->inicio;
    while (actual != NULL) {
        Nodo *siguiente = actual->siguiente;
        
        if (lista->destructor) {
            lista->destructor(actual->dato);
        }
        
        free(actual);
        actual = siguiente;
    }
    free(lista);
}
void destruir_listas_globales() {
    
    // Los destructores ya verifican si el dato es NULL

    for (int i = 0; i < CANT_TABLA_SIMBOLOS; i++) {
        destruir_lista(g_TablaDeSimbolos[i]);
        g_TablaDeSimbolos[i] = NULL;
    }
    
    for (int i = 0; i < CANT_LISTADOS_ERRORES; i++) {
        destruir_lista(g_ListadosDeErrores[i]);
        g_ListadosDeErrores[i] = NULL;
    }
}

// ====== INICIALIZADORES y GENERADORES ======
void inicializar_listas_globales() {
    // Inicializar listas en la tabla de simbolos
    
    for (int i = 0; i < CANT_TABLA_SIMBOLOS; i++) {
        g_TablaDeSimbolos[i] = crear_lista(destruir_generico);
    }

    // Inicializar listas en los listados de errores
    for (int i = 0; i < CANT_LISTADOS_ERRORES; i++) {
        g_ListadosDeErrores[i] = crear_lista(destruir_generico);
    }
}

Lista *crear_lista(void (*destructor)(void *)) {
    Lista *nueva_lista = (Lista *)malloc(sizeof(Lista));
    if (!nueva_lista) return NULL;
    nueva_lista->inicio = NULL;
    nueva_lista->fin = NULL;
    nueva_lista->cantidad = 0;
    nueva_lista->destructor = destructor;
    return nueva_lista;
}
Nodo* crear_nodo(void *dato) {
    Nodo *nuevo_nodo = (Nodo *)malloc(sizeof(Nodo));
    if (!nuevo_nodo) return NULL;
    nuevo_nodo->dato = dato;
    nuevo_nodo->siguiente = NULL;
    return nuevo_nodo;
}
Info_General *generar_info_general(const char *nombre, TipoDeDato tipo, BOOLEANO esDefinicion, Lista *lista_parametros, int linea, int columna) {
    Info_General *info = (Info_General *)malloc(sizeof(Info_General));
    if (!info) return NULL;
    /* Siempre asignar una copia en heap (incluso cadena vacía) para que el destructor
       pueda liberar de forma segura con free(). */
    info->nombre = strdup(nombre ? nombre : "");
    if (!info->nombre) {
        free(info);
        return NULL;
    }
    info->tipo = tipo;

    info->esDefinicion = esDefinicion;
    info->lista_parametros = lista_parametros;

    info->linea = linea;
    info->columna = columna;

    /* Información de creación disponible para depuración localizada. */

    return info;
}
Info_General *duplicar_info_general(Info_General *info){
    if (!info) return NULL;
    /* Copia profunda de la lista de parámetros (si existe) para evitar
       ownership compartido que puede llevar a double-free. */
    Lista *lista_dup = NULL;
    if (info->lista_parametros) {
        lista_dup = crear_lista(destruir_generico);
        if (!lista_dup) return NULL;
        for (Nodo *n = info->lista_parametros->inicio; n; n = n->siguiente) {
            Info_General *p = (Info_General*)n->dato;
            /* duplicar cada parámetro (normalmente sus lista_parametros == NULL) */
            Info_General *pdup = generar_info_general(p->nombre, p->tipo, p->esDefinicion, NULL, p->linea, p->columna);
            if (!pdup) {
                destruir_lista(lista_dup);
                return NULL;
            }
            agregar_a_lista(lista_dup, pdup);
        }
    }
    return generar_info_general(info->nombre, info->tipo, info->esDefinicion, lista_dup, info->linea, info->columna);
}
TipoDeDato generar_tipo_de_dato(TipoDeDatoSimple tipo_base, BOOLEANO esUnsigned, BOOLEANO esConst, BOOLEANO esPuntero, BOOLEANO esShort, unsigned int esLong, BOOLEANO esArray, unsigned int tamanioArray) {
    TipoDeDato tipo;
    tipo.tipo = tipo_base;
    tipo.esUnsigned = esUnsigned;
    tipo.esConst = esConst;
    tipo.esPuntero = esPuntero;
    tipo.esShort = esShort;
    tipo.esLong = esLong;
    tipo.esArray = esArray;
    tipo.tamanioArray = tamanioArray;
    return tipo;
}


// ====== AGREGADORES ======

void agregar_a_lista(Lista *lista, void *dato) {
    if (!lista) return;
    Nodo *n = crear_nodo(dato);
    if (!lista->inicio) {
        lista->inicio = lista->fin = n;
    } else {
        lista->fin->siguiente = n;
        lista->fin = n;
    }
    lista->cantidad++;

    /* Agregado: lista actualizada. (sin trazas de depuración por defecto) */
}

