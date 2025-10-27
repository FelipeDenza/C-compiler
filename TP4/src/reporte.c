#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "headers/struct.h"
#include <gestion_memoria.h> 


// ====== FUNCIONES AUXILIARES ======

char *print_tipo_de_dato(TipoDeDato tipo) {
    
    int len = 256;
    char *buffer = (char *)calloc(len, sizeof(char));

    if (tipo.esConst) {
        strcat(buffer, "const ");
    }
    if (tipo.esUnsigned) {
        strcat(buffer, "unsigned ");
    }
    if (tipo.esShort) {
        strcat(buffer, "short ");
    }
    if (tipo.esLong == 1) {
        strcat(buffer, "long ");
    } else if (tipo.esLong == 2) {
        strcat(buffer, "long long ");
    }

    /* Si el tipo base es int y ya tenemos short/long, no añadir "int".
       Para otros tipos siempre concatenar el tipo base. */
    if (!(tipo.tipo == TIPO_INT && (tipo.esShort || tipo.esLong > 0)) && tipo.tipo != TIPO_NO_CORRESPONDE) {
        strcat(buffer, g_TipoDeDatoSimpleStrings[tipo.tipo]);
    }

    if (tipo.esPuntero) {
        char * str_puntero = tipo.tipo == TIPO_VOID 
            ? " (*)(void)"
            : " *";
        strcat(buffer, str_puntero);
        // free(str_puntero);
    }

    /* eliminar espacios en blanco finales */
    size_t bl = strlen(buffer);
    while (bl > 0 && buffer[bl - 1] == ' ') {
        buffer[--bl] = '\0';
    }

    char *result = strdup(buffer);
    free(buffer);

    return result;
}

static char *join_param_types(const Lista *parametros) {
    // Devuelve "void" o "T1, T2, ..." en un malloc'd buffer
    if (!parametros || parametros->cantidad == 0) {
        return strdup("void");
    }
    // caso especial: único parámetro void
    const Info_General *p0 = (const Info_General *)parametros->inicio->dato;
    if (parametros->cantidad == 1 && p0->tipo.tipo == TIPO_VOID && !p0->tipo.esPuntero) {
        return strdup("void");
    }

    size_t cap = 256, len = 0;
    char *buf = (char*)malloc(cap); buf[0] = '\0';

    for (Nodo *n = parametros->inicio; n; n = n->siguiente) {
        const Info_General *par = (const Info_General*)n->dato;
        char *ts = print_tipo_de_dato(par->tipo);
        size_t need = strlen(ts) + 2; // ", " o fin de cadena
        if (len + need + 1 > cap) { cap = (cap + need + 256); buf = (char*)realloc(buf, cap); }
        if (len) { strcat(buf, ", "); len += 2; }
        strcat(buf, ts); len += strlen(ts);
        free(ts);
    }
    return buf;
}

char *print_firma_funcion(const Info_General *func, int como_puntero) {
    // "retorno(params)"  o  "retorno (*)(params)"
    char *ret = print_tipo_de_dato(func->tipo);
    char *params = join_param_types(func->lista_parametros);

    size_t need = strlen(ret) + strlen(params) + 8 + 6; // holgura
    char *buf = (char*)malloc(need);

    if (como_puntero) {
        // ej: "void (*)(void)"  o  "int (*)(float, unsigned long)"
        snprintf(buf, need, "%s (*)(%s)", ret, params);
    } else {
        // ej: "void(void)"  o  "float(float, unsigned long)"
        snprintf(buf, need, "%s(%s)", ret, params);
    }

    free(ret);
    free(params);
    return buf;
}

char *print_tipo_info(Info_General *info) {
    /* Si no es puntero a función, imprimimos el tipo "normal" */
    if (!info || !info->lista_parametros || !info->tipo.esPuntero) {
        TipoDeDato t = info
            ? info->tipo
            : generar_tipo_de_dato(TIPO_NO_CORRESPONDE, 0,0,0,0,0,0,0);
        return print_tipo_de_dato(t);
    }

    /* Es puntero a función: imprimimos "RET (*)(param1, param2)" */
    /* El tipo de retorno no debe incluir el puntero que indica que es puntero a función */
    TipoDeDato tipo_retorno = info->tipo;
    tipo_retorno.esPuntero = 0;  /* Remover el puntero que indica "puntero a función" */
    char *ret = print_tipo_de_dato(tipo_retorno);

    /* Construir lista de tipos de parámetros (solo tipos, sin nombres) */
    char params_buf[512]; params_buf[0] = '\0';
    if (!info->lista_parametros || info->lista_parametros->cantidad == 0) {
        /* por seguridad, aunque no debería entrar aquí si es puntero a func */
        strcpy(params_buf, "void");
    } else {
        int first = 1;
        Nodo *n = info->lista_parametros->inicio;
        while (n) {
            Info_General *p = (Info_General*)n->dato;
            char *tp = print_tipo_de_dato(p->tipo);
            if (!first) strcat(params_buf, ", ");
            strcat(params_buf, tp ? tp : "");
            free(tp);
            first = 0;
            n = n->siguiente;
        }
        if (info->lista_parametros->cantidad == 1) {
            /* Caso prototipo (void): dejar tal cual si el único tipo es void */
            Info_General *p0 = (Info_General*)info->lista_parametros->inicio->dato;
            if (p0->tipo.tipo == TIPO_VOID && !p0->tipo.esPuntero) {
                strcpy(params_buf, "void");
            }
        }
    }

    /* Armar "RET (*)(params)" */
    size_t need = strlen(ret) + 4 + strlen(params_buf) + 4; /* margen */
    char *buf = (char*)malloc(need);
    snprintf(buf, need, "%s (*)(%s)", ret, params_buf);
    free(ret);
    return buf; /* el llamador hace free */
}

void print_lista_parametros(Lista *parametros) {
    if (!parametros || parametros->cantidad == 0) {
        printf("void");
        return;
    }
    
    Nodo *actual = parametros->inicio;
    int primero = 1;
    
    while (actual != NULL) {
        Info_General *param = (Info_General *)actual->dato;
        
        if (!primero) {
            printf(", ");
        }
        
        char *tipo_str = print_tipo_de_dato(param->tipo);
        printf("%s", tipo_str);
        
        if (param->nombre && strlen(param->nombre) > 0) {
            printf(" %s", param->nombre);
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
        Info_General *var = (Info_General *)actual->dato;
        char *tipo_str = print_tipo_de_dato(var->tipo);
        
        printf("%s: %s, linea %u, columna %u\n", 
               var->nombre, 
               tipo_str, 
               var->linea,
               var->columna);
        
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
        Info_General *func = (Info_General *)actual->dato;
        char *tipo_retorno_str = print_tipo_de_dato(func->tipo);
        
        // Determinar si es declaración o definición (simplificado por ahora)
        // TODO: agregar campo 'es_definicion' en la estructura Funcion
        char *esDef = func->esDefinicion ? "definicion" : "declaracion";
        printf("%s: %s, input: ", func->nombre, esDef);
        print_lista_parametros(func->lista_parametros);
        printf(", retorna: %s, linea %u\n", 
               tipo_retorno_str,
               func->linea);
        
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