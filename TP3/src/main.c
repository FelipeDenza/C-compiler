//#include "headers/main.h"

#include "headers/parser.h"
#include "headers/reporte.h"
#include "headers/gestion_colas.h"

FILE *yyin = NULL;

Cola *variables = NULL;
Cola *funciones = NULL;
Cola *sentencias = NULL;
Cola *sintacticas_no_reconocidas = NULL;
Cola *cadenas_no_reconocidas = NULL;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <archivo_fuente>\n", argv[0]);
        fprintf(stderr, "Ejemplo: %s programa.c\n", argv[0]);
        return 1;
    }
    
    // Abrir el archivo de entrada
    yyin = fopen(argv[1], "r");
    if (yyin == NULL) {
        fprintf(stderr, "Error: No se puede abrir el archivo '%s'\n", argv[1]);
        perror("fopen");
        return 1;
    }

    FILE *archivo_salida = NULL;
    if (argc > 2){
        fopen_s( &archivo_salida, argv[2], "w+");
        if (archivo_salida == NULL) {
            fprintf(stderr, "Error: No se puede abrir el archivo de salida '%s'\n", argv[2]);
            perror("fopen");
            return 1;
        }
    }
    
    printf("Analizando archivo: %s\n", argv[1]);
    printf("=================================\n");
    
    // Inicializar colas es necesario
    instanciar_colas();
    
    // Parsear el archivo
    int resultado = yyparse();
    
    if (resultado == 0) {
        printf("=================================\n");
        printf("Análisis completado exitosamente.\n");
        //printf("Variables declaradas: %d\n", num_variables);
        
        imprimir_reporte(NULL); // Imprime el reporte en consola
        if(archivo_salida)
        imprimir_reporte(archivo_salida); // Imprime el reporte en el archivo de salida
    
    
    } else {
        printf("=================================\n");
        printf("Se encontraron errores en el análisis.\n");
    }

    
    // Liberar memoria
    liberar_memoria();
    fclose(yyin);
    if(archivo_salida) fclose(archivo_salida);
    
    return resultado;
}
