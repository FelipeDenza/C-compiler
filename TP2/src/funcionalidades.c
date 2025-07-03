#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "estructuras.h"
#include "stddef.h"

NodoGenerico *crearNodo(void *nuevo_elemento, size_t tamElemento){ // recibe el elemento generico y el tamanio en bytes del tipo de ese elemento
    NodoGenerico *nuevo_nodo = malloc(sizeof(NodoGenerico));      // ejemplo de como debe llegar: int numero= 4,  (&numero , sizeof(int))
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

int compararChar(const void* a, const void* b) {
    return strcmp(a,b);
}

int compararCadena(const void* a, const void* b) {
    return strcmp(b,a);
}

void imprimirIdentificadores(NodoGenerico *lista) {
    NodoGenerico *actual = lista;
    while (actual != NULL) {
        int contador = 1;
        NodoGenerico *siguiente = actual->sgte;
        while (siguiente != NULL && strcmp((char*)actual->elemento, (char*)siguiente->elemento) == 0) {
            contador++;
            siguiente = siguiente->sgte;
        }
        printf("%s: aparece %d %s\n", (char*)actual->elemento, contador, contador == 1 ? "vez" : "veces");
        actual = siguiente;
    }
    printf("\n");
}

void imprimirPRAlmacenamiento(NodoGenerico *lista) {
    NodoGenerico *actual = lista;
    while (actual) {
        DatoCargado *dato = (DatoCargado*)actual->elemento;
        printf("%s: linea %d, columna %d\n", dato->palabra, dato->linea, dato->columna);
        actual = actual->sgte;
    }
}

void imprimirPREspecificadorTipo(NodoGenerico *lista) {
    NodoGenerico *actual = lista;
    while (actual) {
        DatoCargado *dato = (DatoCargado*)actual->elemento;
        printf("%s: linea %d, columna %d\n", dato->palabra, dato->linea, dato->columna);
        actual = actual->sgte;
    }
}

void imprimirEnteros(NodoGenerico *lista, int base){
    NodoGenerico *actual;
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

void imprimirReales(NodoGenerico *lista) {
    NodoGenerico *actual;

    for(actual = lista; actual != NULL; actual = actual->sgte) {
        double valor = *(double*) actual->elemento;
        int parteEntera = (int) valor;
        double mantisa = valor - parteEntera;

        printf("%f: parte entera %d, mantisa %f\n",valor,parteEntera,mantisa);
    }

    printf("\n");
}

void imprimirConstCaracter(NodoGenerico *lista) {
    //implementar
}

void imprimirLiteralCadena(NodoGenerico *lista) {
    NodoGenerico *actual;

    for(actual = lista; actual != NULL; actual = actual->sgte) {
        int longitud = strlen((const char*)actual->elemento) -2; //-2 para restar la longitud de las comillas
        printf("%s: longitud %d \n", (char *)actual->elemento,longitud);
    }

    printf("\n");
}

void imprimirOperadorPuntuacion(NodoGenerico *lista) {
    NodoGenerico *actual = lista;
    while (actual != NULL) {
        int contador = 1;
        NodoGenerico *siguiente = actual->sgte;
        while (siguiente != NULL && strcmp((char*)actual->elemento, (char*)siguiente->elemento) == 0) {
            contador++;
            siguiente = siguiente->sgte;
        }
        printf("%s: aparece %d %s\n", (char*)actual->elemento, contador, contador == 1 ? "vez" : "veces");
        actual = siguiente;
    }
    printf("\n");
}

void imprimirNoReconocidas(NodoGenerico *lista) {
    NodoGenerico *actual = NULL;

    for(actual = lista; actual != NULL; actual = actual->sgte) {
        printf("%s\n", (char *)actual->elemento);
    }
}



