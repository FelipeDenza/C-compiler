#include <struct.h>

// ====== VARIABLES GLOBALES ======

const char* g_TipoDeDatoSimpleStrings[CANT_TIPO_DE_DATO] = {   // [] Nombres de los tipos de datos simples
    "void", "char", "int", "float", "double", 
    "struct", "union", "enum"
};
const char* g_ModificadoresDeTipoStrings[CANT_MODIFICADORES_DE_TIPO] = { // [] Nombres de los modificadores de tipo
    "unsigned", "const", "*", "short", "long", "long long"
};

Lista *g_TablaDeSimbolos[CANT_TABLA_SIMBOLOS];               // [Variables Declaradas, Funciones Declaradas y Definidas]
Lista *g_ListadosDeErrores[CANT_LISTADOS_ERRORES];           // [Errores semánticos, Errores sintácticos, Errores léxicos]


// ====== Funcion Principal ======
int main(int argc, char *argv[]) {

    return 0;
}