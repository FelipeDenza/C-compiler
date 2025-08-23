#include <stdlib.h>
#include <string.h>
#include "estructuras.h"
#include "funcionalidades.h"

void insertarInicio(NodoGenerico **lista, void *elemento, size_t tamElemento) {
    NodoGenerico *nuevo_nodo;

    nuevo_nodo = crearNodo(elemento, tamElemento);
    nuevo_nodo->sgte = *lista;
    *lista = nuevo_nodo;
}

void insertarFinal(NodoGenerico **lista, void *elemento, size_t tamElemento) {
    NodoGenerico *nuevo_nodo = crearNodo(elemento, tamElemento);

    if (*lista == NULL) {
        *lista = nuevo_nodo;
    } else {
        NodoGenerico *actual = *lista;
        while (actual->sgte != NULL) {
            actual = actual->sgte;
        }
        actual->sgte = nuevo_nodo;
    }
}

void insertarOrdenado(NodoGenerico **lista, void *nuevo_elemento, size_t tamElemento, int (*cmp)(const void *, const void *)) { //lo importante esta en int (*cmp)(const void *, const void *) , es un puntero a una función
    NodoGenerico *nuevo_nodo = crearNodo(nuevo_elemento, tamElemento);                                                          // esta función va a decir que comparo; int, char, etc.  
    if (!nuevo_nodo) return;

    NodoGenerico *aux1 = *lista;
    NodoGenerico *aux2 = NULL;

    while (aux1 != NULL && cmp(aux1->elemento, nuevo_elemento)<= 0) {
        aux2 = aux1;
        aux1 = aux1->sgte;
    }

    if (aux2 == NULL) {
        // insertar al principio
        nuevo_nodo->sgte = *lista;
        *lista = nuevo_nodo;
    } else {
        // insertar en el medio o al final
        aux2->sgte = nuevo_nodo;
        nuevo_nodo->sgte = aux1;
    }
}

void insertarOperador(NodoGenerico **lista, void *nuevo_elemento, size_t tamElemento) {
    NodoGenerico *actual = *lista;
    while (actual) {
        DatoOperador *op = (DatoOperador*)actual->elemento;
        if (strcmp(op->operador, (char*)nuevo_elemento) == 0) {
            op->cantidad++;
            return;
        }
        actual = actual->sgte;
    }
    // Si no está, lo agrego al final
    DatoOperador nuevoOp;
    strncpy(nuevoOp.operador, (char*)nuevo_elemento, sizeof(nuevoOp.operador) - 1);
    nuevoOp.operador[sizeof(nuevoOp.operador) - 1] = '\0';
    nuevoOp.cantidad = 1;
    insertarFinal(lista, &nuevoOp, sizeof(nuevoOp));
}

void insertarPR(NodoGenerico **lista, const char *palabra, int linea_actual, int *columna_actual, int longitud) {
    DatoCargado dato;
    cargarDato(&dato, palabra, linea_actual, *columna_actual);
    insertarFinal(lista, &dato, sizeof(dato));
    *columna_actual += longitud;
}   