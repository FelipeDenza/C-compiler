#include <main.h>

#include <general.h>
#include <gestion_memoria.h>
#include <reporte.h>

// ====== VARIABLES GLOBALES ======

const char* g_TipoDeDatoSimpleStrings[CANT_TIPO_DE_DATO] = {
    "void", "char", "short", "int", "float", 
    "double", "struct", "union", "enum"
};

const char* g_ModificadoresDeTipoStrings[CANT_MODIFICADORES_DE_TIPO] = {
    "unsigned", "const", "*", "short", "long", "long long"
};

Lista *g_TablaDeSimbolos[CANT_TABLA_SIMBOLOS];
Lista *g_ListadosDeErrores[CANT_LISTADOS_ERRORES];

// Variables externas
/*  
Las declaraciones con extern van en los .h
Lo dejo xq no se si esto iria en el main o si va en el parser o flex
    extern int yyparse(void);
    extern FILE *yyin;
    extern void inicializarUbicacion(void);
*/

// ====== Funcion Principal ======
int main(int argc, char *argv[]) {
    // Inicializar estructuras globales
    inicializar_listas_globales();
    inicializarUbicacion();
    
    // Abrir archivo de entrada
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) {
            fprintf(stderr, "Error: No se pudo abrir el archivo %s\n", argv[1]);
            destruir_listas_globales();
            return 1;
        }
    } else {
        fprintf(stderr, "Uso: %s <archivo.i>\n", argv[0]);
        destruir_listas_globales();
        return 1;
    }
    
    // Ejecutar el parser
    yyparse();
    
    // Generar reporte
    generar_reporte();
    
    // Limpiar memoria
    //destruir_listas_globales();
    
    if (argc > 1) {
        fclose(yyin);
    }
    
    return 0;
}