#include <general.h>
#include <analizar.h>
#include <gestion_memoria.h>
#include <validaciones.h>
#include <reporte.h>

TErrorSemantico errores_semanticos;


// Buscar variable por nombre
Variable* buscar_variable(const char *nombre) {
    Nodo *actual = g_TablaDeSimbolos[VARIABLES_DECLARADAS]->inicio;
    while (actual != NULL) {
        Variable *var = (Variable *)actual->dato;
        if (strcmp(var->info->nombre, nombre) == 0) {
            return var;
        }
        actual = actual->siguiente;
    }
    return NULL;
}


// Buscar función por nombre
Funcion* buscar_funcion(const char *nombre) {
    Nodo *actual = g_TablaDeSimbolos[FUNCIONES_DECLARADAS]->inicio;
    while (actual != NULL) {
        Funcion *func = (Funcion *)actual->dato;
        if (strcmp(func->info->nombre, nombre) == 0) {
            return func;
        }
        actual = actual->siguiente;
    }
    return NULL;
}

// Validar y registrar redeclaración de variable
void validar_y_reportar_redeclaracion_variable(const char *nombre, unsigned int linea, unsigned int columna) {
    Variable *var_existente = buscar_variable(nombre);
    if (var_existente) {
        char error_msg[512];
        char *tipo_str = print_tipo_de_dato(var_existente->info->tipo);
        snprintf(error_msg, sizeof(error_msg), 
                "Redeclaracion de '%s'\nNota: la declaracion previa de '%s' es de tipo '%s': %u:%u",
                nombre, nombre, tipo_str,
                var_existente->info->linea, var_existente->info->columna);
        free(tipo_str);
        registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
    }
}

// Validar conflicto de tipo de símbolo
void validar_y_reportar_conflicto_simbolo(const char *nombre, unsigned int linea, unsigned int columna, int es_funcion_nueva) {
    if (es_funcion_nueva) {
        Variable *var_existente = buscar_variable(nombre);
        if (var_existente) {
            char error_msg[512];
            char *tipo_str = print_tipo_de_dato(var_existente->info->tipo);
            snprintf(error_msg, sizeof(error_msg),
                    "'%s' redeclarado como un tipo diferente de simbolo\nNota: la declaracion previa de '%s' es de tipo '%s': %u:%u",
                    nombre, nombre, tipo_str, var_existente->info->linea, var_existente->info->columna);
            free(tipo_str);
            registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
        }
    } else {
        Funcion *func_existente = buscar_funcion(nombre);
        if (func_existente) {
            char error_msg[512];
            snprintf(error_msg, sizeof(error_msg),
                    "'%s' redeclarado como un tipo diferente de simbolo\nNota: la declaracion previa de '%s' es de tipo 'funcion': %u:%u",
                    nombre, nombre, func_existente->info->linea, func_existente->info->columna);
            registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
        }
    }
}





int validar_redeclaracion_variable(const char *nombre) {
    return buscar_variable(nombre) != NULL;
}

int validar_redeclaracion_funcion(const char *nombre) {
    return buscar_funcion(nombre) != NULL;
}

int validar_nombre_en_uso(const char *nombre) {
    return validar_redeclaracion_variable(nombre) || validar_redeclaracion_funcion(nombre);
}

int validar_variable_no_declarada(const char *nombre) {
    return buscar_variable(nombre) == NULL;
}

int validar_funcion_no_declarada(const char *nombre) {
    return buscar_funcion(nombre) == NULL;
}
