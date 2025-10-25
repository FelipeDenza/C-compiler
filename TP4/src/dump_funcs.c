/* 
La idea de este .c es guardar funciones que estan obsoletas 
pero quizas nos sirve tener la logica para revisar algo a mano
*/

/*
#include <headers_esenciales.h>
#include <gestion_memoria.h>

Lista *registrar_parametros_funcion(const char *str_parametros);
// ====== RECONOCEDORES ======
void encolar_parametros(Lista *lista, const char *str_parametros);
Info_General *reconocer_definicion_variable(const char *str_definicion, unsigned int scope_actual, unsigned int linea_actual, unsigned int columna_actual);



Lista *registrar_parametros_funcion(const char *str_parametros) {
    Lista *lista_parametros = crear_lista(NULL); //TODO Ver que destructor usa
    
    if (strcmp(str_parametros, "void") != 0 && strlen(str_parametros) != 0)
        encolar_parametros(lista_parametros, str_parametros);
        
    return lista_parametros;
}

// ====== RECONOCEDORES ======
void encolar_parametros(Lista *lista, const char *str_parametros){
    char *aux = strdup(str_parametros);
    char *token = strtok(aux, ",");
    unsigned int    scope_actual    = 1, 
                    linea_actual    = 1, 
                    columna_actual  = 1;

    while (token != NULL) {
        Info_General *var = reconocer_definicion_variable(token, scope_actual, linea_actual, columna_actual);
        agregar_a_lista(lista, var);
        token = strtok(NULL, ",");
    }
}

Info_General *reconocer_definicion_variable(const char *str_definicion, unsigned int scope_actual, unsigned int linea_actual, unsigned int columna_actual) {
    TipoDeDato tipo = generar_tipo_de_dato(TIPO_NO_CORRESPONDE, 0, 0, 0, 0, 0, 0, 0);
    char *identificador_variable = NULL;

    // Avanzo el puntero hasta el primer carácter no blanco
    while (isspace((unsigned char)*str_definicion))
        str_definicion++;

    char *aux = strdup(str_definicion);
    char *token = strtok(aux, " ");

    while (token != NULL) {
        BOOLEANO bandera_reconocio_algo = FALSE;
        // === Buscar en modificadores ===
        for (int i = 0; i < CANT_MODIFICADORES_DE_TIPO; i++) {
            if (strcmp(token, g_ModificadoresDeTipoStrings[i]) == 0) {
                switch (i) {
                    case MOD_UNSIGNED: tipo.esUnsigned = TRUE; break;
                    case MOD_CONST:    tipo.esConst = TRUE; break;
                    case MOD_PUNTERO:  tipo.esPuntero = TRUE; break;
                    case MOD_SHORT:    tipo.esShort = TRUE; break;
                    case MOD_LONG:
                        tipo.esLong = (tipo.esLong == 1) ? 2 : 1;
                        break;
                }
                bandera_reconocio_algo = TRUE;
            }
        }

        // === Buscar en tipos base ===
        for (int j = 0; j < CANT_TIPO_DE_DATO; j++) {
            if (strcmp(token, g_TipoDeDatoSimpleStrings[j]) == 0) {
                tipo.tipo = j;
                bandera_reconocio_algo = TRUE;
                break;
            }
        }
        
        // === Verificar si es un puntero
        if(token[0] == '*')
            tipo.esPuntero = TRUE;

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
    
    Info_General *variable_reconocida = generar_info_general(
        identificador_variable ? identificador_variable : "anonimo",
        tipo,
        scope_actual,
        NULL,
        //tipo.esPuntero || tipo.esArray ? POR_REFERENCIA : POR_VALOR, TODO QUE ES ESTO?
        linea_actual,
        columna_actual
    );

    free(aux);
    if (identificador_variable) 
        free(identificador_variable);
    
    return variable_reconocida;
}

*/