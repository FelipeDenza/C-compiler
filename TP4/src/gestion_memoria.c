#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <struct.h>

// ====== INICIALIZADORES ======

void inicializar_listas_globales() {
    // Inicializar listas en la tabla de simbolos
    inicializar_lista(g_TablaDeSimbolos[VARIABLES_DECLARADAS], destruir_variable);
    inicializar_lista(g_TablaDeSimbolos[FUNCIONES_DECLARADAS], destruir_funcion);

    // Inicializar listas en los listados de errores
    for (int i = 0; i < CANT_LISTADOS_ERRORES; i++) {
        inicializar_lista(g_ListadosDeErrores[i], destruir_generico);
    }
}

void inicializar_lista(Lista *lista, void (*destructor)(void *)) {
    lista = (Lista *)malloc(sizeof(Lista));
    lista->inicio = NULL;
    lista->fin = NULL;
    lista->cantidad = 0;
    lista->destructor = destructor;
}

// ====== GENERADORES ======

Nodo* crear_nodo(void *dato) {
    Nodo *nuevo_nodo = (Nodo *)malloc(sizeof(Nodo));
    nuevo_nodo->dato = dato;
    nuevo_nodo->siguiente = NULL;
    return nuevo_nodo;
}
Info_General *generar_info_general(const char *nombre, TipoDeDato tipo, int linea, int columna) {
    Info_General *info = (Info_General *)malloc(sizeof(Info_General));
    info->nombre = strdup(nombre);
    info->tipo = tipo;
    info->linea = linea;
    info->columna = columna;
    return info;
}
TipoDeDato generar_tipo_de_dato(TipoDeDatoSimple tipo_base, int esUnsigned, int esConst, int esPuntero, int esShort, int esLong) {
    TipoDeDato tipo;
    tipo.tipo = tipo_base;
    tipo.esUnsigned = esUnsigned;
    tipo.esConst = esConst;
    tipo.esPuntero = esPuntero;
    tipo.esShort = esShort;
    tipo.esLong = esLong;
    return tipo;
}

// ====== AGREGADORES ======

void agregar_a_lista(Lista *lista, void *dato) {
    Nodo *nuevo_nodo = crear_nodo(dato);
    if (lista->cantidad == 0) {
        lista->inicio = nuevo_nodo;
        lista->fin = nuevo_nodo;
    } else {
        lista->fin->siguiente = nuevo_nodo;
        lista->fin = nuevo_nodo;
    }
    lista->cantidad++;
}
void registrar_variable(TipoDeDato tipo, const char *nombre, unsigned int scope, TipoDeParametro por_referencia, unsigned int linea, unsigned int columna) {
    Variable *var = (Variable *)malloc(sizeof(Variable));
    var->scope = scope;
    var->por_referencia = por_referencia;
    var->info = generar_info_general(nombre, tipo, linea, columna);

    agregar_a_lista(g_TablaDeSimbolos[VARIABLES_DECLARADAS], var);
}
void registrar_funcion(TipoDeDato tipo_retorno, const char *nombre, Lista *parametros, unsigned int linea, unsigned int columna) {
    Funcion *func = (Funcion *)malloc(sizeof(Funcion));
    func->parametros = parametros;
    func->info = generar_info_general(nombre, tipo_retorno, linea, columna);

    agregar_a_lista(g_TablaDeSimbolos[FUNCIONES_DECLARADAS], func);
}
void registrar_error(TipoDeError tipo_error, const char *mensaje_error, int linea, int columna) {
    TipoDeDato tipo = generar_tipo_de_dato(TIPO_NO_CORRESPONDE, 0, 0, 0, 0, 0);
    Info_General *info_error = generar_info_general(mensaje_error, tipo, linea, columna);
    agregar_a_lista(g_ListadosDeErrores[tipo_error], info_error);
}
Lista *registrar_parametros_funcion(Info_General **parametros_info, unsigned int cantidad_parametros) {
    Lista *parametros = (Lista *)malloc(sizeof(Lista));
    inicializar_lista(parametros, destruir_variable);

    for (unsigned int i = 0; i < cantidad_parametros; i++) {
        Variable *param = (Variable *)malloc(sizeof(Variable));
        param->info = parametros_info[i];
        param->scope = SCOPE_FUNCION; // Scope de funcion
        param->por_referencia = POR_VALOR; // Por defecto por valor

        agregar_a_lista(parametros, param);
    }

    return parametros;
}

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