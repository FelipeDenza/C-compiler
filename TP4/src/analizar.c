#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "headers/struct.h"
#include "headers/gestion_memoria.h"

// ====== REGISTRAR SIMBOLOS Y ERRORES ======

void registrar_variable(TipoDeDato tipo, const char *nombre, unsigned int scope, TipoDeParametro por_referencia, unsigned int linea, unsigned int columna) {
    Variable *var = (Variable *)malloc(sizeof(Variable));
    var->info = generar_info_general(nombre, tipo, linea, columna);
    var->scope = scope;
    var->por_referencia = por_referencia;
    
    agregar_a_lista(g_TablaDeSimbolos[VARIABLES_DECLARADAS], var);
}

void registrar_funcion(TipoDeDato tipo_retorno, const char *nombre, const char *str_parametros, unsigned int linea, unsigned int columna) {
    Funcion *func = (Funcion *)malloc(sizeof(Funcion));
    func->info = generar_info_general(nombre, tipo_retorno, linea, columna);
    func->parametros = registrar_parametros_funcion(str_parametros);
    func->es_definicion = 1; // Por ahora asumimos que todas son definiciones
    
    agregar_a_lista(g_TablaDeSimbolos[FUNCIONES_DECLARADAS], func);
}

void registrar_error(TipoDeError tipo_error, const char *mensaje_error, int linea, int columna) {
    TipoDeDato tipo_vacio = {TIPO_NO_CORRESPONDE, 0, 0, 0, 0, 0};
    Info_General *error = generar_info_general(mensaje_error, tipo_vacio, linea, columna);
    
    agregar_a_lista(g_ListadosDeErrores[tipo_error], error);
}

Lista *registrar_parametros_funcion(const char *str_parametros) {
    Lista *lista_parametros = crear_lista(destruir_variable);
    if (strcmp(str_parametros, "void") == 0 || strlen(str_parametros) == 0) {
        return lista_parametros; // No hay parámetros
    }
    
    return lista_parametros;
}

// ====== RECONOCEDORES ======

void reconocer_definicion_variable(const char *str_definicion, unsigned int scope_actual, unsigned int linea_actual, unsigned int columna_actual) {
    TipoDeDato tipo = generar_tipo_de_dato(TIPO_NO_CORRESPONDE, 0, 0, 0, 0, 0, 0, 0);
    char *identificador_variable = NULL;

    char *aux = strdup(str_definicion);
    char *token = strtok(aux, " ");

    while (token != NULL) {
        int bandera_reconocio_algo = 0;
        // === Buscar en modificadores ===
        for (int i = 0; i < CANT_MODIFICADORES_DE_TIPO; i++) {
            if (strcmp(token, g_ModificadoresDeTipoStrings[i]) == 0) {
                switch (i) {
                    case MOD_UNSIGNED: tipo.esUnsigned = 1; break;
                    case MOD_CONST:    tipo.esConst = 1; break;
                    case MOD_PUNTERO:  tipo.esPuntero = 1; break;
                    case MOD_SHORT:    tipo.esShort = 1; break;
                    case MOD_LONG:
                        tipo.esLong = (tipo.esLong == 1) ? 2 : 1;
                        break;
                }
                bandera_reconocio_algo = 1;
            }
        }

        // === Buscar en tipos base ===
        for (int j = 0; j < CANT_TIPO_DE_DATO; j++) {
            if (strcmp(token, g_TipoDeDatoSimpleStrings[j]) == 0) {
                tipo.tipo = j;
                bandera_reconocio_algo = 1;
                break;
            }
        }
        
        // === Verificar si es un puntero
        if(token[0] == '*')
            tipo.esPuntero = 1;

        // === Verificar si es un array ===
        int desde_array = -1, hasta_array = -1;
        if(strstr(token, "[") != NULL) {
            tipo.esArray = 1;
            for(int j = 0; token[j] != '\0'; j++) {
                if(token[j] == '[')
                    desde_array = j + 1;
                if(token[j] == ']')
                    hasta_array = j;
            }
            if(desde_array >= 0 && hasta_array > desde_array) {
                char *numero = (char *)malloc(hasta_array - desde_array + 1);
                strncpy(numero, &token[desde_array], hasta_array - desde_array);
                numero[hasta_array - desde_array] = '\0';  // Aseguramos que la cadena esté terminada en \0
                tipo.tamanioArray = atoi(numero);
                free(numero);
            }
        }

        // === Si no reconoció ningun modificador o tipo de dato, es el identificador de la variable ===
        if(!bandera_reconocio_algo) {
            int desde = tipo.esPuntero ? 1 : 0;
            int hasta = tipo.esArray ? desde_array - 1 : strlen(token);
            identificador_variable = (char *)malloc(hasta - desde + 1);
            strncpy(identificador_variable, &token[desde], hasta - desde);
            identificador_variable[hasta - desde] = '\0';  // Aseguramos que la cadena esté terminada en \0
            break;
        }

        token = strtok(NULL, " ");
    }

    registrar_variable(
        tipo,
        identificador_variable ? identificador_variable : "anonimo",
        scope_actual,
        tipo.esPuntero || tipo.esArray ? POR_REFERENCIA : POR_VALOR,
        linea_actual,
        columna_actual
    );
    free(aux);
    if (identificador_variable) 
        free(identificador_variable);
}