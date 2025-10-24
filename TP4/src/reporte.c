#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "headers/struct.h"

// ====== FUNCIONES AUXILIARES ======

char *print_tipo_de_dato(TipoDeDato tipo) {
    int len = 256; // Buffer suficientemente grande
    char *buffer = (char *)calloc(len, sizeof(char));
    
    if (tipo.esConst) {
        strcat(buffer, g_ModificadoresDeTipoStrings[MOD_CONST]);
        strcat(buffer, " ");
    }
    if (tipo.esUnsigned) {
        strcat(buffer, g_ModificadoresDeTipoStrings[MOD_UNSIGNED]);
        strcat(buffer, " ");
    }
    if (tipo.esShort) {
        strcat(buffer, g_ModificadoresDeTipoStrings[MOD_SHORT]);
        strcat(buffer, " ");
    }
    if (tipo.esLong == 1) {
        strcat(buffer, g_ModificadoresDeTipoStrings[MOD_LONG]);
        strcat(buffer, " ");
    } else if (tipo.esLong == 2) {
        strcat(buffer, g_ModificadoresDeTipoStrings[MOD_LONG_LONG]);
        strcat(buffer, " ");
    }
    
    // Tipo base
    strcat(buffer, g_TipoDeDatoSimpleStrings[tipo.tipo]);
    
    if (tipo.esPuntero) {
        strcat(buffer, " ");
        strcat(buffer, g_ModificadoresDeTipoStrings[MOD_PUNTERO]);
    }
    
    char *result = strdup(buffer);
    free(buffer);
    
    return result;
}

void print_lista_parametros(Lista *parametros) {
    if (!parametros || parametros->cantidad == 0) {
        printf("void");
        return;
    }
    
    Nodo *actual = parametros->inicio;
    int primero = 1;
    
    while (actual != NULL) {
        Variable *param = (Variable *)actual->dato;
        
        if (!primero) {
            printf(", ");
        }
        
        char *tipo_str = print_tipo_de_dato(param->info->tipo);
        printf("%s", tipo_str);
        
        if (param->info->nombre && strlen(param->info->nombre) > 0) {
            printf(" %s", param->info->nombre);
        }
        
        free(tipo_str);
        primero = 0;
        actual = actual->siguiente;
    }
}

// ====== FUNCIONES DE REPORTE ======

void generar_reporte_variables(void) {
    printf("* Listado de variables declaradas (tipo de dato y numero de linea):\n");
    
    Lista *variables = g_TablaDeSimbolos[VARIABLES_DECLARADAS];
    
    if (!variables || variables->cantidad == 0) {
        printf("(ninguna)\n\n");
        return;
    }
    
    Nodo *actual = variables->inicio;
    while (actual != NULL) {
        Variable *var = (Variable *)actual->dato;
        char *tipo_str = print_tipo_de_dato(var->info->tipo);
        
        printf("%s: %s, linea %u, columna %u\n", 
               var->info->nombre, 
               tipo_str, 
               var->info->linea,
               var->info->columna);
        
        free(tipo_str);
        actual = actual->siguiente;
    }
    
    printf("\n");
}

void generar_reporte_funciones(void) {
    printf("* Listado de funciones declaradas y definidas:\n");
    
    Lista *funciones = g_TablaDeSimbolos[FUNCIONES_DECLARADAS];
    
    if (!funciones || funciones->cantidad == 0) {
        printf("(ninguna)\n\n");
        return;
    }
    
    Nodo *actual = funciones->inicio;
    while (actual != NULL) {
        Funcion *func = (Funcion *)actual->dato;
        char *tipo_retorno_str = print_tipo_de_dato(func->info->tipo);
        
        // Determinar si es declaración o definición (simplificado por ahora)
        // TODO: agregar campo 'es_definicion' en la estructura Funcion
        printf("%s: definicion, input: ", func->info->nombre);
        print_lista_parametros(func->parametros);
        printf(", retorna: %s, linea %u\n", 
               tipo_retorno_str,
               func->info->linea);
        
        free(tipo_retorno_str);
        actual = actual->siguiente;
    }
    
    printf("\n");
}

void generar_reporte_errores_semanticos(void) {
    printf("* Listado de errores semanticos:\n");
    
    Lista *errores = g_ListadosDeErrores[ERROR_SEMANTICO];
    
    if (!errores || errores->cantidad == 0) {
        printf("(ninguno)\n\n");
        return;
    }
    
    Nodo *actual = errores->inicio;
    while (actual != NULL) {
        Info_General *error = (Info_General *)actual->dato;
        printf("%u:%u: %s\n", error->linea, error->columna, error->nombre);
        actual = actual->siguiente;
    }
    
    printf("\n");
}

void generar_reporte_errores_sintacticos(void) {
    printf("* Listado de errores sintacticos:\n");
    
    Lista *errores = g_ListadosDeErrores[ERROR_SINTACTICO];
    
    if (!errores || errores->cantidad == 0) {
        printf("(ninguno)\n\n");
        return;
    }
    
    Nodo *actual = errores->inicio;
    while (actual != NULL) {
        Info_General *error = (Info_General *)actual->dato;
        printf("\"%s\": linea %u\n", error->nombre, error->linea);
        actual = actual->siguiente;
    }
    
    printf("\n");
}

void generar_reporte_errores_lexicos(void) {
    printf("* Listado de errores lexicos:\n");
    
    Lista *errores = g_ListadosDeErrores[ERROR_LEXICO];
    
    if (!errores || errores->cantidad == 0) {
        printf("(ninguno)\n\n");
        return;
    }
    
    Nodo *actual = errores->inicio;
    while (actual != NULL) {
        Info_General *error = (Info_General *)actual->dato;
        printf("%s: linea %u, columna %u\n", error->nombre, error->linea, error->columna);
        actual = actual->siguiente;
    }
    
    printf("\n");
}

void generar_reporte(void) {
    generar_reporte_variables();
    generar_reporte_funciones();
    generar_reporte_errores_semanticos();
    generar_reporte_errores_sintacticos();
    generar_reporte_errores_lexicos();
}