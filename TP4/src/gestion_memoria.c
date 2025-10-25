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
void destruir_variable(void *dato) {
    if (!dato) return;
    
    Variable *var = (Variable *)dato;

    // Cada destruir, libera la estructura que pasamos de parametro en si, asi que no es necesario free(var->info) al final
    destruir_generico(var->info);
    free(var);
}
void destruir_funcion(void *dato) {
    if (!dato) return;
    
    Funcion *func = (Funcion *)dato;
    
    // Cada destruir, libera la estructura que pasamos de parametro en si, asi que no es necesario free(func->info) al final
    destruir_generico(func->info);
    destruir_lista(func->parametros);
    
    free(func);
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
    
    g_TablaDeSimbolos[VARIABLES_DECLARADAS] = crear_lista(destruir_variable);
    g_TablaDeSimbolos[FUNCIONES_DECLARADAS] = crear_lista(destruir_funcion);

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
Info_General *generar_info_general(const char *nombre, TipoDeDato tipo, int linea, int columna) {
    if (nombre == NULL) {
    fprintf(stderr, "Error: intentar generar_info_general con nombre NULL (linea %d, columna %d)\n", linea, columna);
    return;}
    Info_General *info = (Info_General *)malloc(sizeof(Info_General));
    info->nombre = strdup(nombre);
    info->tipo = tipo;
    info->linea = linea;
    info->columna = columna;
    return info;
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
Variable *generar_variable(const char *nombre, TipoDeDato tipo, Scopes scope, BOOLEANO por_referencia, unsigned int linea, unsigned int columna) {
    if (nombre == NULL) {
    fprintf(stderr, "Error: intentar generar_info_general con nombre NULL (linea %d, columna %d)\n", linea, columna);
    return;
}
    Variable *var = (Variable *)malloc(sizeof(Variable));
    var->info = generar_info_general(nombre, tipo, linea, columna);
    var->scope = scope;
    var->por_referencia = por_referencia;
    return var;
}


// ====== AGREGADORES ======

void agregar_a_lista(Lista *lista, void *dato) {
    if (!lista) return;
    
    Nodo *nuevo_nodo = crear_nodo(dato);
    
    if (lista->inicio == NULL) {
        lista->inicio = nuevo_nodo;
        lista->fin = nuevo_nodo;
    } else {
        lista->fin->siguiente = nuevo_nodo;
        lista->fin = nuevo_nodo;
    }
    
    lista->cantidad++;
}

