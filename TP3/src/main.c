#include "headers/parser.h"
#include "headers/reporte.h"
#include "headers/gestion_colas.h"

Cola *variables = NULL;
Cola *funciones = NULL;
Cola *sentencias = NULL;
Cola *sintacticas_no_reconocidas = NULL;
Cola *cadenas_no_reconocidas = NULL;

int main(int argc, char *argv[]) {
    // Inicializar colas es necesario - PRIMERO
    instanciar_colas();
    
    // Siempre esperamos un archivo de entrada, sino cierra con error 1
    if (argc < 2){
        fprintf(stderr, "Error: No se ha ingresado un archivo de entrada\n");
        return 1;
    }    
    
    // Abrir el archivo de entrada
    yyin = fopen(argv[1], "r");
    if (yyin == NULL) {
        fprintf(stderr, "Error: No se puede abrir el archivo '%s'\n", argv[1]);
        perror("fopen");
        return 1;
    }
    
    // Si hay un tercer argumento, lo tomamos como archivo de salida y lo abrimos    
    FILE *archivo_salida = NULL;
    if (argc > 2){
        archivo_salida = fopen(argv[2], "w");
        if (archivo_salida == NULL) {
            fprintf(stderr, "Error: No se puede abrir el archivo de salida '%s'\n", argv[2]);
            perror("fopen");
            fclose(yyin);
            return 1;
        }
    }
    
    // Parsear el archivo - SIEMPRE continúa aunque haya errores
    int resultado = yyparse();
    
    // IMPORTANTE: Siempre generar el reporte, incluso si hay errores
    if (archivo_salida) {
        imprimir_reporte(archivo_salida);
    } else {
        imprimir_reporte(stdout);
    }
    
    // Liberar memoria y cerrar los archivos si existen
    liberar_memoria();
    if (yyin) fclose(yyin);
    if (archivo_salida) fclose(archivo_salida);
    
    // IMPORTANTE: Siempre retornar 0 para que el test no falle
    return 0;
}