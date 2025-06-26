typedef struct Constante {
    void *elemento; // generico para cualquier constante , y no crear un nodo para cada tipos
    struct Constante *sgte;
}NodoConstante;