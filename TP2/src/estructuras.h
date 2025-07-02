typedef struct Generico {
    void *elemento; // generico para cualquier tipo, y no crear un nodo para cada 
    struct Generico *sgte;
}NodoGenerico;