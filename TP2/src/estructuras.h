#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H
typedef struct Generico {
    void *elemento; // generico para cualquier tipo, y no crear un nodo para cada 
    struct Generico *sgte;
}NodoGenerico;

typedef struct DatoCargado {
    char palabra[32];
    int linea;
    int columna;
} DatoCargado;

typedef struct DatoOperador {
    char operador[4];
    int cantidad;
} DatoOperador;

#endif // ESTRUCTURAS_H