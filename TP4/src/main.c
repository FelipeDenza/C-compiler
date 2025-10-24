#include <struct.h>

// ====== VARIABLES GLOBALES ======

Lista g_TablaDeSimbolos[CANTIDAD_LISTAS]; // contiene listas de variables y funciones (semanticas)

const char *g_TipoDeDatoStrings[CANTIDAD_TIPO_DE_DATO] = {
    "void", "char", "unsigned char", "short", "unsigned short", "int",
    "unsigned int", "long",
    "unsigned long", "float", "double", "long double", "struct", "union", "enum"
};


// ====== Funcion Principal ======
int main(int argc, char *argv[]) {

    return 0;
}