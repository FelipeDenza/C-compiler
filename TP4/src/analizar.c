#include <analizar.h>
#include <gestion_memoria.h>

// ====== REGISTRAR SIMBOLOS Y ERRORES ======

void registrar_variable(TipoDeDato tipo, const char *nombre, unsigned int scope, TipoDeParametro por_referencia, unsigned int linea, unsigned int columna) {
    Variable *var = generar_variable(nombre, tipo, scope, por_referencia, linea, columna);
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
        Variable *var = reconocer_definicion_variable(token, scope_actual, linea_actual, columna_actual);
        agregar_a_lista(lista, var);
        token = strtok(NULL, ",");
    }
}

Variable *reconocer_definicion_variable(const char *str_definicion, unsigned int scope_actual, unsigned int linea_actual, unsigned int columna_actual) {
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
    
    Variable *variable_reconocida = generar_variable(
        identificador_variable ? identificador_variable : "anonimo",
        tipo,
        scope_actual,
        tipo.esPuntero || tipo.esArray ? POR_REFERENCIA : POR_VALOR,
        linea_actual,
        columna_actual
    );

    free(aux);
    if (identificador_variable) 
        free(identificador_variable);
    
    return variable_reconocida;
}