#include <stdio.h>
#include <string.h>
#include "estructuras.h"
#include "stddef.h"

NodoConstante *crearNodo(void *nuevo_elemento, size_t tamElemento){ // recibe el elemento generico y el tamanio en bytes del tipo de ese elemento
    NodoConstante *nuevo_nodo = malloc(sizeof(NodoConstante));      // ejemplo de como debe llegar: int numero= 4,  (&numero , sizeof(int))
    if (!nuevo_nodo) return NULL;

    nuevo_nodo->elemento = malloc(tamElemento);
     if (!nuevo_nodo->elemento) {
        free(nuevo_nodo);
        return NULL;
    }

    memcpy(nuevo_nodo->elemento, nuevo_elemento, tamElemento);
    nuevo_nodo->sgte = NULL;

    return nuevo_nodo;
}

void insertarInicio(NodoConstante **lista, void *elemento, size_t tamElemento) {
    NodoConstante *nuevo_nodo;

    nuevo_nodo = crearNodo(elemento, tamElemento);
    nuevo_nodo->sgte = *lista;
    *lista = nuevo_nodo;

}

void imprimirEnteros(NodoConstante *lista, int base){
    NodoConstante *actual;
    int sumaTotal= 0;

    for(actual = lista; actual != NULL; actual = actual->sgte) {
        int valorEnInt = (int)strtol(actual->elemento, NULL, base);
        printf("%s: valor entero decimal %d\n", actual->elemento,valorEnInt);

        sumaTotal += valorEnInt;
    }
    if(base == 10) {
      printf("Total acumulado de sumar todas las constantes decimales: %d",sumaTotal);  
    }

    printf("\n");
}

void imprimirReales(NodoConstante *lista) {
    NodoConstante *actual;

    for(actual = lista; actual != NULL; actual = actual->sgte) {
        double valor = *(double*) actual->elemento;
        int parteEntera = (int) valor;
        double mantisa = valor - parteEntera;

        printf("%f: parte entera %d, mantisa %f\n",valor,parteEntera,mantisa);
    }

    printf("\n");
}

void imprimirConstCaracter(NodoConstante *lista){
    //implementar
}