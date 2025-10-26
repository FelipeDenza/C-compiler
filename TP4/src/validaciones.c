#include <general.h>
#include <analizar.h>
#include <gestion_memoria.h>
#include <validaciones.h>
#include <reporte.h>

// Variables globales para el contexto
Info_General *funcion_actual = NULL;
int dentro_de_funcion = 0;
TErrorSemantico error_Semantico;

// ====== FUNCIONES DE BÚSQUEDA ======

Info_General* buscar_variable(const char *nombre) {
    if (!nombre) return NULL;
    Nodo *actual = g_TablaDeSimbolos[VARIABLES_DECLARADAS]->inicio;
    while (actual != NULL) {
        Info_General *var = (Info_General *)actual->dato;
        if (strcmp(var->nombre, nombre) == 0) {
            return var;
        }
        actual = actual->siguiente;
    }
    return NULL;
}

/* buscar_funcion: busca por nombre pero PRIORIZA una entrada que sea DEFINICIÓN.
   Esto evita que una declaración previa "oculte" una definición posterior al
   decidir si una nueva definición es una redefinición. */
Info_General* buscar_funcion(const char *nombre) {
    if (!nombre) return NULL;
    Nodo *actual = g_TablaDeSimbolos[FUNCIONES_DECLARADAS]->inicio;
    Info_General *first_match = NULL;
    while (actual != NULL) {
        Info_General *func = (Info_General *)actual->dato;
        if (strcmp(func->nombre, nombre) == 0) {
            if (func->esDefinicion) {
                return func; /* preferir definiciones */
            }
            if (!first_match) first_match = func; /* registrar primera declaración encontrada */
        }
        actual = actual->siguiente;
    }
    return first_match;
}

// ====== FUNCIONES DE VALIDACIÓN BÁSICAS ======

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

// ====== FUNCIONES DE COMPARACIÓN DE TIPOS ======

int tipo_es_aritmetico(TipoDeDato tipo) {
    return tipo.tipo == TIPO_INT || tipo.tipo == TIPO_FLOAT || 
           tipo.tipo == TIPO_DOUBLE || tipo.tipo == TIPO_CHAR ||
           tipo.tipo == TIPO_SHORT;
}

int tipo_es_void(TipoDeDato tipo) {
    return tipo.tipo == TIPO_VOID && !tipo.esPuntero;
}

int tipos_son_identicos(TipoDeDato tipo1, TipoDeDato tipo2) {
    // Comparar tipo base
    if (tipo1.tipo != tipo2.tipo) return FALSE;
    
    // Comparar modificadores
    if (tipo1.esUnsigned != tipo2.esUnsigned) return FALSE;
    if (tipo1.esConst != tipo2.esConst) return FALSE;
    if (tipo1.esPuntero != tipo2.esPuntero) return FALSE;
    if (tipo1.esShort != tipo2.esShort) return FALSE;
    if (tipo1.esLong != tipo2.esLong) return FALSE;
    if (tipo1.esArray != tipo2.esArray) return FALSE;
    
    // Si son arrays, comparar tamaños
    if (tipo1.esArray && tipo1.tamanioArray != tipo2.tamanioArray) return FALSE;
    
    return TRUE;
}

int tipos_son_compatibles(TipoDeDato tipo1, TipoDeDato tipo2) {
    // Si son idénticos, son compatibles
    if (tipos_son_identicos(tipo1, tipo2)) return TRUE;
    
    // Si ambos son punteros
    if (tipo1.esPuntero && tipo2.esPuntero) {
        // void* es compatible con cualquier puntero
        if (tipo1.tipo == TIPO_VOID || tipo2.tipo == TIPO_VOID) return TRUE;
    }
    
    // Si ambos son tipos aritméticos (conversión implícita)
    if (!tipo1.esPuntero && !tipo2.esPuntero && 
        tipo_es_aritmetico(tipo1) && tipo_es_aritmetico(tipo2)) {
        return TRUE;
    }
    
    // Arrays son compatibles con punteros del mismo tipo base
    if (tipo1.esArray && tipo2.esPuntero) {
        TipoDeDato temp = tipo1;
        temp.esArray = 0;
        temp.esPuntero = 1;
        return tipos_son_compatibles(temp, tipo2);
    }
    
    return FALSE;
}

int es_lvalue(TipoDeDato tipo) {
    // Un lvalue no puede ser const, ni un literal (no es puntero ni array)
    return !tipo.esConst && !tipo.esPuntero && !tipo.esArray;
}

// ====== VALIDACIÓN 1: OPERADOR DE MULTIPLICACIÓN ======

int validar_operacion_multiplicacion(TipoDeDato tipo_izq, TipoDeDato tipo_der, 
                                      unsigned int linea, unsigned int columna) {
    // Verificar que ambos operandos sean tipos aritméticos
    if (!tipo_es_aritmetico(tipo_izq) || !tipo_es_aritmetico(tipo_der)) {
        char error_msg[512];
        char *tipo_izq_str = print_tipo_de_dato(tipo_izq);
        char *tipo_der_str = print_tipo_de_dato(tipo_der);
        
        snprintf(error_msg, sizeof(error_msg),
                "Operandos invalidos del operador binario * (tienen '%s' y '%s')",
                tipo_izq_str, tipo_der_str);
        
        free(tipo_izq_str);
        free(tipo_der_str);
        registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
        return TIPOS_DE_DATOS_INVALIDOS;
    }
    return 0;
}

// ====== VALIDACIÓN 2: CONTROL DE DECLARACIÓN DE SÍMBOLOS ======

int validar_declaracion_variable(const char *nombre, TipoDeDato tipo,
                                  unsigned int linea, unsigned int columna) {
    Info_General *var_existente = buscar_variable(nombre);
    Info_General *func_existente = buscar_funcion(nombre);
    
    // Caso 2.2: Redeclaración con tipo diferente de símbolo (ya existe función)
    if (func_existente) {
        char error_msg[512];
        snprintf(error_msg, sizeof(error_msg),
                "'%s' redeclarado como un tipo diferente de simbolo\n"
                "Nota: la declaracion previa de '%s' es de tipo 'funcion': %u:%u",
                nombre, nombre, func_existente->linea, func_existente->columna);
        registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
        return REDECLARACION_IDENTIFICADOR_MISMO_TIPO_MISMOS_DATOS ;
    }
    
    if (var_existente) {
        // Caso 2.3: Conflicto de tipos
        if (!tipos_son_identicos(var_existente->tipo, tipo)) {
            char error_msg[512];
            char *tipo_nuevo_str = print_tipo_de_dato(tipo);
            char *tipo_viejo_str = print_tipo_de_dato(var_existente->tipo);
            
            snprintf(error_msg, sizeof(error_msg),
                    "conflicto de tipos para '%s'; la ultima es de tipo '%s'\n"
                    "Nota: la declaracion previa de '%s' es de tipo '%s': %u:%u",
                    nombre, tipo_nuevo_str, nombre, tipo_viejo_str,
                    var_existente->linea, var_existente->columna);
            
            free(tipo_nuevo_str);
            free(tipo_viejo_str);
            registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
            return REDECLARACION_IDENTIFICADOR_TIPO_DIFERENTE;
        } 
        // Caso 2.4: Redeclaración con tipos idénticos
        else {
            char error_msg[512];
            char *tipo_str = print_tipo_de_dato(var_existente->tipo);
            
            snprintf(error_msg, sizeof(error_msg),
                    "Redeclaracion de '%s'\n"
                    "Nota: la declaracion previa de '%s' es de tipo '%s': %u:%u",
                    nombre, nombre, tipo_str,
                    var_existente->linea, var_existente->columna);
            
            free(tipo_str);
            registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
            return REDECLARACION_IDENTIFICADOR_MISMO_TIPO_MISMOS_DATOS;
        }
    }
    return 0;
}

int validar_declaracion_funcion(const char *nombre, TipoDeDato tipo_retorno,
                                 Lista *parametros, int es_definicion,
                                 unsigned int linea, unsigned int columna) {
    Info_General *var_existente = buscar_variable(nombre);
    Info_General *func_existente = buscar_funcion(nombre);
    
    // Caso 2.2: Redeclaración con tipo diferente de símbolo (ya existe variable)
    if (var_existente) {
        char error_msg[512];
        char *tipo_str = print_tipo_de_dato(var_existente->tipo);
        
        snprintf(error_msg, sizeof(error_msg),
                "'%s' redeclarado como un tipo diferente de simbolo\n"
                "Nota: la declaracion previa de '%s' es de tipo '%s': %u:%u",
                nombre, nombre, tipo_str,
                var_existente->linea, var_existente->columna);
        
        free(tipo_str);
        registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
        return REDECLARACION_IDENTIFICADOR_TIPO_DIFERENTE;
    }
    
    if (func_existente) {
        // Verificar si los tipos de retorno coinciden
        if (!tipos_son_identicos(func_existente->tipo, tipo_retorno)) {
            // Caso 2.3: Conflicto de tipos
            char error_msg[512];
            char *tipo_nuevo_str = print_tipo_de_dato(tipo_retorno);
            char *tipo_viejo_str = print_tipo_de_dato(func_existente->tipo);
            
            snprintf(error_msg, sizeof(error_msg),
                    "conflicto de tipos para '%s'; la ultima es de tipo '%s'\n"
                    "Nota: la declaracion previa de '%s' es de tipo '%s': %u:%u",
                    nombre, tipo_nuevo_str, nombre, tipo_viejo_str,
                    func_existente->linea, func_existente->columna);
            
            free(tipo_nuevo_str);
            free(tipo_viejo_str);
            registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
            return REDECLARACION_IDENTIFICADOR_TIPO_DIFERENTE;
        }
        // Caso 2.5: Redefinición de función (si es definición y ya existe una definición)
        else if (es_definicion) {
            /* Si existe YA una definición para este nombre, es redefinición.
               buscar_funcion prioriza definiciones, por lo que func_existente->esDefinicion
               será true en ese caso y detectaremos la redefinición aquí. */
            if (func_existente->esDefinicion) {
                char error_msg[512];
                char *tipo_str = print_tipo_de_dato(func_existente->tipo);
                
                snprintf(error_msg, sizeof(error_msg),
                        "Redefinicion de '%s'\n"
                        "Nota: la definicion previa de '%s' es de tipo '%s': %u:%u",
                        nombre, nombre, tipo_str,
                        func_existente->linea, func_existente->columna);
                
                free(tipo_str);
                registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
                return REDEFINICION_FUNCION;
            }
        }
    }
    return 0;
}

// ====== VALIDACIÓN 3: INVOCACIÓN DE FUNCIONES ======

int validar_uso_identificador(const char *nombre, unsigned int linea, unsigned int columna) {
    // Caso 2.1: Identificador sin declarar
    if (!buscar_variable(nombre) && !buscar_funcion(nombre)) {
        char error_msg[256];
        snprintf(error_msg, sizeof(error_msg), "'%s' sin declarar", nombre);
        registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
        return IDENTIFICADOR_SIN_DECLARAR;
    }
    return 0;
}

int validar_invocacion_funcion(const char *nombre, Lista *argumentos,
                                unsigned int linea, unsigned int columna) {
    Info_General *func = buscar_funcion(nombre);
    Info_General *var = buscar_variable(nombre);
    
    // Caso 3.1: Función sin declarar
    if (!func && !var) {
        char error_msg[256];
        snprintf(error_msg, sizeof(error_msg), "Funcion '%s' sin declarar", nombre);
        registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
        return IDENTIFICADOR_SIN_DECLARAR;
    }
    
    // Caso 3.2: El objeto invocado no es una función
    if (!func && var) {
        char error_msg[512];
        snprintf(error_msg, sizeof(error_msg),
                "El objeto invocado '%s' no es una funcion o un puntero a una funcion\n"
                "Nota: declarado aqui: %u:%u",
                nombre, var->linea, var->columna);
        registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
        return INVOCACION_INCORRECTA;
    }
    
    if (func) {
        // Contar argumentos y parámetros
        unsigned int num_argumentos = argumentos ? argumentos->cantidad : 0;
        unsigned int num_parametros = (func->lista_parametros && func->lista_parametros->cantidad) ? func->lista_parametros->cantidad : 0;
        
        // Caso 3.3: Menos argumentos
        if (num_argumentos < num_parametros) {
            char error_msg[512];
            snprintf(error_msg, sizeof(error_msg),
                    "Insuficientes argumentos para la funcion '%s'\n"
                    "Nota: declarado aqui: %u:%u",
                    nombre, func->linea, func->columna);
            registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
            return INVOCACION_FUNCION_MENOS_ARGUMENTOS;
        }
        // Caso 3.4: Más argumentos
        else if (num_argumentos > num_parametros) {
            char error_msg[512];
            snprintf(error_msg, sizeof(error_msg),
                    "Demasiados argumentos para la funcion '%s'\n"
                    "Nota: declarado aqui: %u:%u",
                    nombre, func->linea, func->columna);
            registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
            return INVOCACION_FUNCION_MAS_ARGUMENTOS;
        }
        
        // Caso 3.5: Validar tipos de argumentos (implementación simplificada)
        // FALTA CONSTRUIR
    }
    return 0;
}

// ====== VALIDACIÓN 4: ASIGNACIÓN ======

int validar_lvalue(Info_General* var, int linea, unsigned int columna) {

    // Caso 4.3: Valor-L no modificable
    if (!es_lvalue(var->tipo)) {
        char error_msg[256];
        snprintf(error_msg, sizeof(error_msg),
                "Se requiere un valor-L modificable como operando izquierdo de la asignacion");
        registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
        return ASIGNACION_L_VALUE_NO_MODIFICABLE;
    }
    return 0;
}

int validar_asignacion(Info_General *var_izq, TipoDeDato tipo_der, int es_inicializacion,
                       unsigned int linea, unsigned int columna) {
    if (!var_izq) return 0;
    
    // Caso 4.2: Asignación a variable const (no en inicialización)
    if (!es_inicializacion && var_izq->tipo.esConst) {
        char error_msg[256];
        snprintf(error_msg, sizeof(error_msg),
                "Asignacion de la variable de solo lectura '%s'",
                var_izq->nombre);
        registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
        return REASIGNACION_A_CONSTANTE;
    }
    
    // Caso 4.1: Tipos incompatibles en inicialización
    if (es_inicializacion && !tipos_son_compatibles(var_izq->tipo, tipo_der)) {
        char error_msg[512];
        char *tipo_izq_str = print_tipo_de_dato(var_izq->tipo);
        char *tipo_der_str = print_tipo_de_dato(tipo_der);
        
        snprintf(error_msg, sizeof(error_msg),
                "Incompatibilidad de tipos al inicializar el tipo '%s' usando el tipo '%s'",
                tipo_izq_str, tipo_der_str);
        
        free(tipo_izq_str);
        free(tipo_der_str);
        registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
        return INICIALIZACION_VARIABLE_NO_COMPATIBLE;
    }
    return 0;
}

// ====== VALIDACIÓN 5: SENTENCIAS RETURN ======

int validar_sentencia_return(TipoDeDato tipo_retorno_funcion, TipoDeDato tipo_expresion,
                              int tiene_valor, unsigned int linea, unsigned int columna) {
    // Caso 5.1: Return sin valor en función no void
    if (!tiene_valor && !tipo_es_void(tipo_retorno_funcion)) {
        char error_msg[512];
        snprintf(error_msg, sizeof(error_msg),
                "'return' sin valor en una funcion que no retorna void\n"
                "Nota: declarado aqui: %u:%u",
                funcion_actual ? funcion_actual->linea : 0,
                funcion_actual ? funcion_actual->columna : 0);
        registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
        return RETURN_SIN_VALOR;
    }
    
    // Caso 5.2: Tipos incompatibles en return
    if (tiene_valor && !tipos_son_compatibles(tipo_retorno_funcion, tipo_expresion)) {
        char error_msg[512];
        char *tipo_expr_str = print_tipo_de_dato(tipo_expresion);
        char *tipo_func_str = print_tipo_de_dato(tipo_retorno_funcion);
        
        snprintf(error_msg, sizeof(error_msg),
                "Incompatibilidad de tipos al retornar el tipo '%s' pero se esperaba '%s'",
                tipo_expr_str, tipo_func_str);
        
        free(tipo_expr_str);
        free(tipo_func_str);
        registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
        return RETURN_TIPO_INCORRECTO;
    }
    
    // Caso 3.6: Operando con valor de retorno void
    if (tiene_valor && tipo_es_void(tipo_expresion)) {
        char error_msg[256];
        snprintf(error_msg, sizeof(error_msg),
                "No se ignora el valor de retorno void como deberia ser");
        registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
    }
    return 0;
}

// ====== FUNCIONES AUXILIARES (compatibilidad con código existente) ======

void validar_y_reportar_redeclaracion_variable(const char *nombre, 
                                               unsigned int linea, unsigned int columna) {
    validar_declaracion_variable(nombre, 
                                 generar_tipo_de_dato(TIPO_INT, 0, 0, 0, 0, 0, 0, 0),
                                 linea, columna);
}

void validar_y_reportar_conflicto_simbolo(const char *nombre, 
                                          unsigned int linea, unsigned int columna, 
                                          int es_funcion_nueva) {
    if (es_funcion_nueva) {
        Info_General *var_existente = buscar_variable(nombre);
        if (var_existente) {
            char error_msg[512];
            char *tipo_str = print_tipo_de_dato(var_existente->tipo);
            snprintf(error_msg, sizeof(error_msg),
                    "'%s' redeclarado como un tipo diferente de simbolo\n"
                    "Nota: la declaracion previa de '%s' es de tipo '%s': %u:%u",
                    nombre, nombre, tipo_str, 
                    var_existente->linea, var_existente->columna);
            free(tipo_str);
            registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
        }
    } else {
        Info_General *func_existente = buscar_funcion(nombre);
        if (func_existente) {
            char error_msg[512];
            snprintf(error_msg, sizeof(error_msg),
                    "'%s' redeclarado como un tipo diferente de simbolo\n"
                    "Nota: la declaracion previa de '%s' es de tipo 'funcion': %u:%u",
                    nombre, nombre, 
                    func_existente->linea, func_existente->columna);
            registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
        }
    }
}