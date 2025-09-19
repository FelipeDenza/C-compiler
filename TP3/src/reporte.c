#include "./headers/reporte.h"

// imprimir_reporte(NULL) para salida en consola
// imprimir_reporte("./archivo.txt") para salida en archivo


/*  Aca esperaba un path en vez de un FILE*.
void imprimir_reporte(char* destino){
    FILE *salida;
    if (destino == NULL) {
        salida = stdout;
    } else {
        salida = fopen(destino, "a");
        if (salida == NULL) {
            perror("Error al abrir el archivo de destino");
            return;
        }
    }

    imprimir_lista(salida, "Listado de variables declaradas (tipo de dato y numero de linea):", variables->primero, imprimir_variable_item);
    imprimir_lista(salida, "Listado de funciones declaradas o definidas:", funciones->primero, imprimir_funcion_item);
    imprimir_lista(salida, "Listado de sentencias indicando tipo, numero de linea y de columna:", sentencias->primero, imprimir_sentencia_item);
    imprimir_lista(salida, "Listado de estructuras sintacticas no reconocidas:", sintacticas_no_reconocidas->primero, imprimir_sintactica_no_reconocida_item);
    imprimir_lista(salida, "Listado de cadenas no reconocidas:", cadenas_no_reconocidas->primero, imprimir_cadena_no_reconocida_item);

    if (destino != NULL) {
        fclose(salida);
    }
}
*/

void imprimir_reporte(FILE *destino){
    FILE *salida;
    salida = destino ? destino : stdout;

    imprimir_lista(salida, "Listado de variables declaradas (tipo de dato y numero de linea):", variables->primero, imprimir_variable_item);
    imprimir_lista(salida, "Listado de funciones declaradas o definidas:", funciones->primero, imprimir_funcion_item);
    ordenar_sentencias(); // Ordena las sentencias antes de imprimir
    imprimir_lista(salida, "Listado de sentencias indicando tipo, numero de linea y de columna:", sentencias->primero, imprimir_sentencia_item);
    imprimir_lista(salida, "Listado de estructuras sintacticas no reconocidas:", sintacticas_no_reconocidas->primero, imprimir_sintactica_no_reconocida_item);
    imprimir_lista(salida, "Listado de cadenas no reconocidas:", cadenas_no_reconocidas->primero, imprimir_cadena_no_reconocida_item);

    if (destino != NULL) {
        fclose(salida);
    }
}

void imprimir_lista(FILE *salida, const char *titulo, Nodo *primer_nodo, ImprimirItemFunc imprimirItem) {
    fprintf(salida, "* %s\n", titulo);
    if (primer_nodo == NULL) {
        fprintf(salida, "-\n");
        return;
    }
    Nodo *actual = primer_nodo;
    while (actual != NULL) {
        imprimirItem(salida, actual->dato);
        actual = actual->sig;
    }
    fprintf(salida, "\n");
}

void imprimir_variable_item(FILE *salida, void *item) {
    Variable *v = (Variable*)item;
    fprintf(salida, "%s: %s, linea %d\n", v->nombre, v->tipo, v->linea);
}

void imprimir_funcion_item(FILE *salida, void *item) {
    Funcion *f = (Funcion*)item;
    fprintf(salida, "%s: %s, input: %s, retorna: %s, linea %d\n",
            f->nombre, f->tipo, f->parametros, f->retorno, f->linea);
}

void imprimir_sentencia_item(FILE *salida, void *item) {
    Sentencia *s = (Sentencia*)item;
    fprintf(salida, "%s: linea %d, columna %d\n", s->tipo, s->linea, s->columna);
}

void imprimir_sintactica_no_reconocida_item(FILE *salida, void *item) {
    SintacticaNoReconocida *s = (SintacticaNoReconocida*)item;
    fprintf(salida, "\"%s\": linea %d\n", s->cadena, s->linea);
}

void imprimir_cadena_no_reconocida_item(FILE *salida, void *item) {
    CadenaNoReconocida *c = (CadenaNoReconocida*)item;
    fprintf(salida, "%s: linea %d, columna %d\n", c->cadena, c->linea, c->columna);
}