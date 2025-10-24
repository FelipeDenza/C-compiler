#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "headers/struct.h"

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
    if (var->info) {
        if (var->info->nombre) {
            free(var->info->nombre);
        }
        free(var->info);
    }
    free(var);
}

void destruir_funcion(void *dato) {
    if (!dato) return;
    
    Funcion *func = (Funcion *)dato;
    
    if (func->info) {
        if (func->info->nombre) {
            free(func->info->nombre);
        }
        free(func->info);
    }
    
    if (func->parametros) {
        destruir_lista(func->parametros);
        free(func->parametros);
    }
    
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
    
    lista->inicio = NULL;
    lista->fin = NULL;
    lista->cantidad = 0;
}

// ====== INICIALIZADORES ======

void inicializar_listas_globales() {
    // Inicializar listas en la tabla de simbolos
    for (int i = 0; i < CANT_TABLA_SIMBOLOS; i++) {
        g_TablaDeSimbolos[i] = (Lista *)malloc(sizeof(Lista));
        g_TablaDeSimbolos[i]->inicio = NULL;
        g_TablaDeSimbolos[i]->fin = NULL;
        g_TablaDeSimbolos[i]->cantidad = 0;
    }
    
    g_TablaDeSimbolos[VARIABLES_DECLARADAS]->destructor = destruir_variable;
    g_TablaDeSimbolos[FUNCIONES_DECLARADAS]->destructor = destruir_funcion;

    // Inicializar listas en los listados de errores
    for (int i = 0; i < CANT_LISTADOS_ERRORES; i++) {
        g_ListadosDeErrores[i] = (Lista *)malloc(sizeof(Lista));
        g_ListadosDeErrores[i]->inicio = NULL;
        g_ListadosDeErrores[i]->fin = NULL;
        g_ListadosDeErrores[i]->cantidad = 0;
        g_ListadosDeErrores[i]->destructor = destruir_generico;
    }
}

void destruir_listas_globales() {
    for (int i = 0; i < CANT_TABLA_SIMBOLOS; i++) {
        if (g_TablaDeSimbolos[i]) {
            destruir_lista(g_TablaDeSimbolos[i]);
            free(g_TablaDeSimbolos[i]);
            g_TablaDeSimbolos[i] = NULL;
        }
    }
    
    for (int i = 0; i < CANT_LISTADOS_ERRORES; i++) {
        if (g_ListadosDeErrores[i]) {
            destruir_lista(g_ListadosDeErrores[i]);
            free(g_ListadosDeErrores[i]);
            g_ListadosDeErrores[i] = NULL;
        }
    }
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

void registrar_variable(TipoDeDato tipo, const char *nombre, unsigned int scope, TipoDeParametro por_referencia, unsigned int linea, unsigned int columna) {
    Variable *var = (Variable *)malloc(sizeof(Variable));
    var->info = generar_info_general(nombre, tipo, linea, columna);
    var->scope = scope;
    var->por_referencia = por_referencia;
    
    agregar_a_lista(g_TablaDeSimbolos[VARIABLES_DECLARADAS], var);
}

void registrar_funcion(TipoDeDato tipo_retorno, const char *nombre, Lista *parametros, unsigned int linea, unsigned int columna) {
    Funcion *func = (Funcion *)malloc(sizeof(Funcion));
    func->info = generar_info_general(nombre, tipo_retorno, linea, columna);
    func->parametros = parametros;
    func->es_definicion = 1; // Por ahora asumimos que todas son definiciones
    
    agregar_a_lista(g_TablaDeSimbolos[FUNCIONES_DECLARADAS], func);
}

void registrar_error(TipoDeError tipo_error, const char *mensaje_error, int linea, int columna) {
    TipoDeDato tipo_vacio = {TIPO_NO_CORRESPONDE, 0, 0, 0, 0, 0};
    Info_General *error = generar_info_general(mensaje_error, tipo_vacio, linea, columna);
    
    agregar_a_lista(g_ListadosDeErrores[tipo_error], error);
}

Lista *registrar_parametros_funcion(Info_General **parametros_info, unsigned int cantidad_parametros) {
    Lista *lista_parametros = (Lista *)malloc(sizeof(Lista));
    lista_parametros->inicio = NULL;
    lista_parametros->fin = NULL;
    lista_parametros->cantidad = 0;
    lista_parametros->destructor = destruir_variable;
    
    for (unsigned int i = 0; i < cantidad_parametros; i++) {
        Variable *param = (Variable *)malloc(sizeof(Variable));
        param->info = parametros_info[i];
        param->scope = SCOPE_FUNCION;
        param->por_referencia = parametros_info[i]->tipo.esPuntero ? POR_REFERENCIA : POR_VALOR;
        
        agregar_a_lista(lista_parametros, param);
    }
    
    return lista_parametros;
}