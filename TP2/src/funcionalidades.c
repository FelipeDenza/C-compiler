#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "estructuras.h"
#include "stddef.h"
#include "listas.h"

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

int compararChar(const void* a, const void* b) {
    return strcmp(a,b);
}

int compararInt(const void *a, const void *b) {
    int ia = *(const int *)a;
    int ib = *(const int *)b;
    return (ia > ib) - (ia < ib);
}

int compararHexa(const void *a, const void *b) {
    int ia = (int)strtol((const char *)a, NULL, 16);
    int ib = (int)strtol((const char *)b, NULL, 16);
    return (ia > ib) - (ia < ib);
}

int compararOctal(const void *a, const void *b) {
    int ia = (int)strtol((const char *)a, NULL, 8);
    int ib = (int)strtol((const char *)b, NULL, 8);
    return (ia > ib) - (ia < ib);
}

int compararCadenaLongitud(const void *a, const void *b) {
    const char *sa = (const char *)a;
    const char *sb = (const char *)b;
    int la = strlen(sa);
    int lb = strlen(sb);

    if (la != lb)
        return la - lb;
    return strcmp(sa, sb);
}

void cargarDato(DatoCargado *dato, const char *palabra, int linea, int columna) {
    strncpy(dato->palabra, palabra, sizeof(dato->palabra) - 1);
    dato->palabra[sizeof(dato->palabra) - 1] = '\0';
    dato->linea = linea;
    dato->columna = columna;
}

void imprimirIdentificadores(NodoGenerico *lista, FILE *output) {
    NodoGenerico *actual = lista;
    while (actual != NULL) {
        int contador = 1;
        NodoGenerico *siguiente = actual->sgte;
        while (siguiente != NULL && strcmp((char*)actual->elemento, (char*)siguiente->elemento) == 0) {
            contador++;
            siguiente = siguiente->sgte;
        }
        fprintf(output, "%s: aparece %d %s\n", (char*)actual->elemento, contador, contador == 1 ? "vez" : "veces");
        actual = siguiente;
    }
    fprintf(output, "\n");
}

void imprimirPR(NodoGenerico *lista, FILE *output) {
    NodoGenerico *actual = lista;
    if (actual == NULL)
    {
        fprintf(output, "-");
        fprintf(output, "\n");
    }
    
    while (actual) {
        DatoCargado *dato = (DatoCargado*)actual->elemento;
        fprintf(output, "%s: linea %d, columna %d\n", dato->palabra, dato->linea, dato->columna);
        actual = actual->sgte;
    }

    fprintf(output, "\n");
}

void imprimirEnteros(NodoGenerico *lista, int base, FILE *output){
    NodoGenerico *actual;

    if(base == 10) {
        int sumaTotal= 0;

        for(actual = lista; actual != NULL; actual = actual->sgte) {
            int valorEnInt = (int)strtol((const char*)actual->elemento, NULL, base);
            fprintf(output, "%d: valor entero decimal %d\n", valorEnInt,valorEnInt);
            sumaTotal += valorEnInt;
        }
        if (sumaTotal > 0)
        {
            fprintf(output, "Total acumulado de sumar todas las constantes decimales: %d",sumaTotal);
        }
        
        fprintf(output, "\n");
    } else if(base == 16) {
        for(actual = lista; actual != NULL; actual = actual->sgte) {
            int valorEnInt = (int)strtol((const char*)actual->elemento, NULL, base);
            fprintf(output, "%s: valor entero decimal %d\n", actual->elemento, valorEnInt);
        }
    } else {
        for(actual = lista; actual != NULL; actual = actual->sgte) {
            int valorEnInt = (int)strtol((const char*)actual->elemento, NULL, base);
            fprintf(output, "%s: valor entero decimal %d\n", actual->elemento, valorEnInt);
        }
    }

    fprintf(output, "\n");
}

void imprimirReales(NodoGenerico *lista, FILE *output) {
    NodoGenerico *actual;

    for(actual = lista; actual != NULL; actual = actual->sgte) {
        double valor = strtod((const char*)actual->elemento, NULL);
        int parteEntera = (int) valor;
        double mantisa = valor - parteEntera;

        if (valor == (double)parteEntera) {
            fprintf(output, "%.1f: parte entera %.6f, mantisa %.6f\n", valor, (double)parteEntera, mantisa);
        } else {
            fprintf(output, "%g: parte entera %.6f, mantisa %.6f\n", valor, (double)parteEntera, mantisa);
        }
    }

    fprintf(output, "\n");
}

void imprimirCaracteres(NodoGenerico *lista, FILE *output) {
    NodoGenerico *actual;
    int contador = 1;

    for(actual = lista; actual != NULL; actual = actual->sgte) {
        char *caracter = (const char *)actual->elemento;
        if (caracter[1] == '\\') {
            // Es un caracter de escape, imprimir ambos caracteres
            fprintf(output, "%d) '\\%c'\n", contador, caracter[2]);
        } else {
            // Es un caracter normal
            fprintf(output, "%d) '%c'\n", contador, caracter[1]);
        }
        contador++;
    }

    fprintf(output, "\n");
}

void imprimirLiteralCadena(NodoGenerico *lista, FILE *output) {
    NodoGenerico *actual;

    for(actual = lista; actual != NULL; actual = actual->sgte) {
        int longitud = strlen((const char*)actual->elemento) -2; //-2 para restar la longitud de las comillas
        fprintf(output, "%s: longitud %d \n", (char *)actual->elemento,longitud);
    }

    fprintf(output, "\n");
}

void imprimirOperadorPuntuacion(NodoGenerico *lista, FILE *output) {
    NodoGenerico *actual = lista;
    while (actual) {
        DatoOperador *op = (DatoOperador*)actual->elemento;
        fprintf(output, "%s: aparece %d %s\n", op->operador, op->cantidad, op->cantidad == 1 ? "vez" : "veces");
        actual = actual->sgte;
    }
    fprintf(output, "\n");
}

void imprimirNoReconocidas(NodoGenerico *lista, FILE *output) {
    NodoGenerico *actual = NULL;

    for(actual = lista; actual != NULL; actual = actual->sgte) {
        fprintf(output, "%s\n", (char *)actual->elemento);
    }
}

void imprimirResultados(FILE *output) {
    fprintf(output, "* Listado de identificadores encontrados:\n");
    imprimirIdentificadores(listaIdentificadores, output);
    fprintf(output, "* Listado de literales cadena encontrados:\n");
    imprimirLiteralCadena(listaLiteralCadena, output);
    fprintf(output, "* Listado de palabras reservadas (clase de almacenamiento):\n");
    imprimirPR(listaPRAlmacenamiento, output);
    fprintf(output, "* Listado de palabras reservadas (especificadores de tipo):\n");
    imprimirPR(listaPREspecificadorTipo, output);
    fprintf(output, "* Listado de palabras reservadas (calificadores de tipo):\n");
    imprimirPR(listaPRClasificacionTipo, output);
    fprintf(output, "* Listado de palabras reservadas (struct o union):\n");
    imprimirPR(listaPRStructUnion, output);
    fprintf(output, "* Listado de palabras reservadas (enumeracion):\n");
    imprimirPR(listaPREnumeracion, output);
    fprintf(output, "* Listado de palabras reservadas (etiqueta):\n");
    imprimirPR(listaPREtiqueta, output);
    fprintf(output, "* Listado de palabras reservadas (seleccion):\n");
    imprimirPR(listaPRSeleccion, output);
    fprintf(output, "* Listado de palabras reservadas (iteracion):\n");
    imprimirPR(listaPRIteracion, output);
    fprintf(output, "* Listado de palabras reservadas (salto):\n");
    imprimirPR(listaPRSalto, output);
    fprintf(output, "* Listado de palabras reservadas (unario):\n");
    imprimirPR(listaPRUnario, output);
    fprintf(output, "* Listado de constantes enteras decimales:\n");
    imprimirEnteros(listaDecimales, 10, output);
    fprintf(output, "* Listado de constantes enteras hexadecimales:\n");
    imprimirEnteros(listaHexadecimales, 16, output);
    fprintf(output, "* Listado de constantes enteras octales:\n");
    imprimirEnteros(listaOctales, 8, output);
    fprintf(output, "* Listado de constantes reales:\n");
    imprimirReales(listaReales, output);
    fprintf(output, "* Listado de constantes caracter enumerados:\n");
    imprimirCaracteres(listaCaracteres, output);
    fprintf(output, "* Listado de operadores/caracteres de puntuacion:\n");
    imprimirOperadorPuntuacion(listaOperadorPuntuacion, output);
    fprintf(output, "* Listado de cadenas no reconocidas:\n");
    imprimirPR(listaNoReconocidas, output);
};

