#include <gestion_memoria.h>

// ====== DESTRUCTORES (primero para que estén disponibles) ======

void destruir_generico(void *dato) {
    if (!dato) return;
    
    Info_General *info = (Info_General *)dato;
    if (info->nombre) {
        free(info->nombre);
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
    nueva_lista->inicio = NULL;
    nueva_lista->fin = NULL;
    nueva_lista->cantidad = 0;
    nueva_lista->destructor = destructor;
    return nueva_lista;
}
Nodo* crear_nodo(void *dato) {
    Nodo *nuevo_nodo = (Nodo *)malloc(sizeof(Nodo));
    nuevo_nodo->dato = dato;
    nuevo_nodo->siguiente = NULL;
    return nuevo_nodo;
}
Info_General *generar_info_general(const char *nombre, TipoDeDato tipo, BOOLEANO esDefinicion, Lista *lista_parametros, int linea, int columna) {
    Info_General *info = (Info_General *)malloc(sizeof(Info_General));
    info->nombre = nombre == NULL ? "": strdup(nombre);
    info->tipo = tipo;

    info->esDefinicion = esDefinicion;
    info->lista_parametros = lista_parametros;

    info->linea = linea;
    info->columna = columna;

    /* Debug siempre activo: informar creación de Info_General */
    fprintf(stderr, "DEBUG mem: generar_info_general -> nombre='%s' tipo=%d esDef=%d linea=%d col=%d\n",
            info->nombre ? info->nombre : "(null)",
            info->tipo.tipo,
            info->esDefinicion,
            info->linea,
            info->columna);

    return info;
}
Info_General *duplicar_info_general(Info_General *info){
    return generar_info_general(
        info->nombre,
        info->tipo,
        info->esDefinicion,
        info->lista_parametros,
        info->linea,
        info->columna
    );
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

    /* Debug siempre activo: informar agregado a lista */
    if (dato) {
        Info_General *ig = (Info_General *)dato;
        if (ig->nombre)
            fprintf(stderr, "DEBUG mem: agregar_a_lista -> agregado nombre='%s' (line=%d)\n", ig->nombre, ig->linea);
        else
            fprintf(stderr, "DEBUG mem: agregar_a_lista -> agregado elemento anon (ptr=%p)\n", dato);
    } else {
        fprintf(stderr, "DEBUG mem: agregar_a_lista -> agregado NULL\n");
    }
}

