#include <analizar.h>
#include <validaciones.h>
#include <gestion_memoria.h>
#include <reporte.h>

// ====== FUNCIONES ORQUESTADORAS DE VALIDACIÓN ======
// Estas funciones coordinan validaciones atómicas y generan mensajes de error apropiados

// 1. Control de tipos en operador de multiplicación
int validar_operacion_multiplicacion(Info_General *exp_izq, Info_General *exp_der, unsigned int linea_op, unsigned int columna_op) {
    // Verificar que ambos operandos sean tipos aritméticos
    if (!tipo_es_aritmetico(exp_izq) || !tipo_es_aritmetico(exp_der)) {
        char error_msg[512];
        char *tipo_izq_str = print_tipo_de_dato(exp_izq->tipo);
        char *tipo_der_str = print_tipo_de_dato(exp_der->tipo);
        
        snprintf(error_msg, sizeof(error_msg),
                "Operandos invalidos del operador binario * (tienen '%s' y '%s')",
                tipo_izq_str, tipo_der_str);
        
        free(tipo_izq_str);
        free(tipo_der_str);

        /* Usar la posición del operador pasada desde el parser */
        registrar_error(ERROR_SEMANTICO, error_msg,
                        linea_op, columna_op);
        return TIPOS_DE_DATOS_INVALIDOS;
    }
    return OK;
}

// 2. Control de declaración de símbolos (variables)
int validar_declaracion_variable(Info_General *var) {
    
    // Caso 2.2: Redeclaración con tipo diferente de símbolo (ya existe función)
    if (es_conflicto_variable_con_funcion(var)) {
        Info_General *func_existente = buscar_funcion(var);
        char error_msg[512];

        char *firma_prev = func_existente
            ? print_firma_funcion(func_existente, 0)
            : strdup("funcion");

        snprintf(error_msg, sizeof(error_msg),
                "'%s' redeclarado como un tipo diferente de simbolo\n"
                "Nota: la declaracion previa de '%s' es de tipo '%s': %u:%u",
                var->nombre, var->nombre, firma_prev,
                func_existente ? func_existente->linea : var->linea,
                func_existente ? func_existente->columna : var->columna);

        free(firma_prev);
        registrar_error(ERROR_SEMANTICO, error_msg, var->linea, var->columna);
        return REDECLARACION_IDENTIFICADOR_TIPO_DIFERENTE;
    }
    
    // Caso 2.3: Conflicto de tipos (variable ya existe con tipo diferente)
    if (es_redeclaracion_variable_distinto_tipo(var)) {
        Info_General *var_existente = buscar_variable(var);
        char error_msg[512];
        char *tipo_nuevo_str = print_tipo_de_dato(var->tipo);
        char *tipo_viejo_str = print_tipo_de_dato(var_existente->tipo);
        
        snprintf(error_msg, sizeof(error_msg),
                "conflicto de tipos para '%s'; la ultima es de tipo '%s'\n"
                "Nota: la declaracion previa de '%s' es de tipo '%s': %u:%u",
                var->nombre, tipo_nuevo_str, var->nombre, tipo_viejo_str,
                var_existente->linea, var_existente->columna);
        
        free(tipo_nuevo_str);
        free(tipo_viejo_str);
        registrar_error(ERROR_SEMANTICO, error_msg, var->linea, var->columna);
        return REDECLARACION_IDENTIFICADOR_TIPO_DIFERENTE;
    }
    
    // Caso 2.4: Redeclaración con tipos idénticos
    if (es_redeclaracion_variable_mismo_tipo(var)) {
        Info_General *var_existente = buscar_variable(var);
        char error_msg[512];
        char *tipo_str = print_tipo_de_dato(var_existente->tipo);
        
        snprintf(error_msg, sizeof(error_msg),
                "Redeclaracion de '%s'\n"
                "Nota: la declaracion previa de '%s' es de tipo '%s': %u:%u",
                var->nombre, var->nombre, tipo_str,
                var_existente->linea, var_existente->columna);
        
        free(tipo_str);
        registrar_error(ERROR_SEMANTICO, error_msg, var->linea, var->columna);
        return REDECLARACION_IDENTIFICADOR_MISMO_TIPO_MISMOS_DATOS;
    }
    
    return OK;
}

// 3. Control de declaración de símbolos (funciones)
int validar_declaracion_funcion(Info_General *func) {
    
    // Caso 2.2: Redeclaración con tipo diferente de símbolo (ya existe variable)
    if (es_conflicto_funcion_con_variable(func)) {
        Info_General *var_existente = buscar_variable(func);
        char error_msg[512];
        char *tipo_str = print_tipo_de_dato(var_existente->tipo);
        
        snprintf(error_msg, sizeof(error_msg),
                "'%s' redeclarado como un tipo diferente de simbolo\n"
                "Nota: la declaracion previa de '%s' es de tipo '%s': %u:%u",
                func->nombre, func->nombre, tipo_str,
                var_existente->linea, var_existente->columna);
        
        free(tipo_str);
        registrar_error(ERROR_SEMANTICO, error_msg, func->linea, func->columna);
        return REDECLARACION_IDENTIFICADOR_TIPO_DIFERENTE;
    }
    
    // Caso 2.3: Conflicto de tipos (función ya existe con tipo de retorno diferente)
    if (es_redeclaracion_funcion_distinto_tipo(func)) {
        Info_General *func_existente = buscar_funcion(func);
        char error_msg[512];

        char *firma_nueva = print_firma_funcion(func, 0);
        char *firma_prev  = print_firma_funcion(func_existente, 0);

        snprintf(error_msg, sizeof(error_msg),
                "conflicto de tipos para '%s'; la ultima es de tipo '%s'\n"
                "Nota: la declaracion previa de '%s' es de tipo '%s': %u:%u",
                func->nombre, firma_nueva, func->nombre, firma_prev,
                func_existente->linea, func_existente->columna);

        free(firma_nueva);
        free(firma_prev);
        registrar_error(ERROR_SEMANTICO, error_msg, func->linea, func->columna);
        return REDECLARACION_IDENTIFICADOR_TIPO_DIFERENTE;
    }
    
    // Caso 2.5: Redefinición de función
    if (es_redefinicion_funcion(func)) {
        Info_General *func_existente = buscar_funcion(func);
        char error_msg[512];

        char *firma_prev = print_firma_funcion(func_existente, 0);

        snprintf(error_msg, sizeof(error_msg),
                "Redefinicion de '%s'\n"
                "Nota: la definicion previa de '%s' es de tipo '%s': %u:%u",
                func->nombre, func->nombre, firma_prev,
                func_existente->linea, func_existente->columna);

        free(firma_prev);
        registrar_error(ERROR_SEMANTICO, error_msg, func->linea, func->columna);
        return REDEFINICION_FUNCION;
    }
    
    return OK;
}

// 4. Validación de invocación de funciones
int validar_invocacion_funcion(Info_General *func_invocada) {
    Info_General *func = buscar_funcion(func_invocada);
    Info_General *var = buscar_variable(func_invocada);
    
    // Caso 3.1: Función sin declarar
    if (!func && !var) {
        char error_msg[256];
        snprintf(error_msg, sizeof(error_msg), "Funcion '%s' sin declarar", func_invocada->nombre);
        registrar_error(ERROR_SEMANTICO, error_msg, func_invocada->linea, func_invocada->columna);
        return IDENTIFICADOR_SIN_DECLARAR;
    }
    
    // Caso 3.2: El objeto invocado no es una función
    if (var && !es_funcion_invocable(var)) {
        char error_msg[512];
        snprintf(error_msg, sizeof(error_msg),
                "El objeto invocado '%s' no es una funcion o un puntero a una funcion\n"
                "Nota: declarado aqui: %u:%u",
                func_invocada->nombre, var->linea, var->columna);
        registrar_error(ERROR_SEMANTICO, error_msg, func_invocada->linea, func_invocada->columna);
        return INVOCACION_INCORRECTA;
    }
    
    if (func) {
        // Verificar cantidad de argumentos usando función atómica
        int resultado = tiene_cantidad_correcta_argumentos(func_invocada);
        
        // Caso 3.3: Menos argumentos
        if (resultado == INVOCACION_FUNCION_MENOS_ARGUMENTOS) {
            char error_msg[512];
            snprintf(error_msg, sizeof(error_msg),
                    "Insuficientes argumentos para la funcion '%s'\n"
                    "Nota: declarado aqui: %u:%u",
                    func_invocada->nombre, func->linea, func->columna);
            registrar_error(ERROR_SEMANTICO, error_msg, func_invocada->linea, func_invocada->columna);
            return INVOCACION_FUNCION_MENOS_ARGUMENTOS;
        }
        
        // Caso 3.4: Más argumentos
        if (resultado == INVOCACION_FUNCION_MAS_ARGUMENTOS) {
            char error_msg[512];
            snprintf(error_msg, sizeof(error_msg),
                    "Demasiados argumentos para la funcion '%s'\n"
                    "Nota: declarado aqui: %u:%u",
                    func_invocada->nombre, func->linea, func->columna);
            registrar_error(ERROR_SEMANTICO, error_msg, func_invocada->linea, func_invocada->columna);
            return INVOCACION_FUNCION_MAS_ARGUMENTOS;
        }

        if (resultado == OK) {
            Nodo *arg = func_invocada->lista_parametros ? func_invocada->lista_parametros->inicio : NULL;
            Nodo *par = func->lista_parametros ? func->lista_parametros->inicio : NULL;
            int idx = 1;
            while (arg && par) {
                Info_General *arg_i = (Info_General*)arg->dato;   /* argumento real */
                Info_General *par_i = (Info_General*)par->dato;   /* parámetro formal */

                if (!tipos_son_compatibles(par_i, arg_i)) {
                    char error_msg[512];
                    char *t_par = print_tipo_info(par_i);
                    char *t_arg = print_tipo_info(arg_i);

                    snprintf(error_msg, sizeof(error_msg),
                             "Incompatibilidad de tipos para el argumento %d de '%s'\n"
                             "Nota: se esperaba '%s' pero el argumento es de tipo '%s': %u:%u",
                             idx, func_invocada->nombre, t_par, t_arg,
                             par_i->linea, par_i->columna);
                    registrar_error(ERROR_SEMANTICO, error_msg, arg_i->linea, arg_i->columna);

                    free(t_par);
                    free(t_arg);
                }

                arg = arg->siguiente;
                par = par->siguiente;
                idx++;
            }
        }
    }
    
    return OK;
}

// 5. Validación de uso de identificadores
int validar_uso_identificador(Info_General *exp) {
    // Caso 2.1: Identificador sin declarar
    int resultado = existe_simbolo(exp);
    if (resultado == IDENTIFICADOR_SIN_DECLARAR) {
        char error_msg[256];
        snprintf(error_msg, sizeof(error_msg), "'%s' sin declarar", exp->nombre);
        registrar_error(ERROR_SEMANTICO, error_msg, exp->linea, exp->columna);
        return IDENTIFICADOR_SIN_DECLARAR;
    }
    return OK;
}

// 6. Validación de asignación
int validar_asignacion(Info_General *var_izq, Info_General *exp_der, int es_inicializacion) {
    if (!var_izq) return OK;
    
    // Caso 4.2: Asignación a variable const (no en inicialización)
    if (!es_inicializacion && es_asignacion_a_const(var_izq)) {
        char error_msg[256];
        snprintf(error_msg, sizeof(error_msg),
                "Asignacion de la variable de solo lectura '%s'",
                var_izq->nombre);
        registrar_error(ERROR_SEMANTICO, error_msg, var_izq->linea, var_izq->columna);
        return REASIGNACION_A_CONSTANTE;
    }
    
    // Caso 4.1: Tipos incompatibles en inicialización
    if (es_inicializacion && !son_tipos_compatibles_para_asignacion(var_izq, exp_der)) {
        char error_msg[512];
        char *tipo_izq_str = print_tipo_de_dato(var_izq->tipo);
        char *tipo_der_str = print_tipo_info(exp_der);

        snprintf(error_msg, sizeof(error_msg),
                "Incompatibilidad de tipos al inicializar el tipo '%s' usando el tipo '%s'",
                tipo_izq_str, tipo_der_str);

        free(tipo_izq_str);
        free(tipo_der_str);
          /* Para inicializaciones, reportar la incompatibilidad sobre la expresión
              que inicia la variable cuando esté disponible. */
          registrar_error(ERROR_SEMANTICO, error_msg,
                                exp_der ? exp_der->linea : var_izq->linea,
                                exp_der ? exp_der->columna : var_izq->columna);
        return INICIALIZACION_VARIABLE_NO_COMPATIBLE;
    }
    
    return OK;
}

// 7. Validación de lvalue
int validar_lvalue(Info_General *var) {
    // Caso 4.3: Valor-L no modificable
    if (!es_lvalue_modificable(var)) {
        char error_msg[256];
        snprintf(error_msg, sizeof(error_msg),
                "Se requiere un valor-L modificable como operando izquierdo de la asignacion");
        registrar_error(ERROR_SEMANTICO, error_msg, var->linea , var->columna);
        return ASIGNACION_L_VALUE_NO_MODIFICABLE;
    }
    return OK;
}

// 8. Validación de sentencias return
int validar_sentencia_return(Info_General *exp_return, int tiene_valor) {
    if (!funcion_actual) return OK;
    
    // Caso 5.1: Return sin valor en función no void
    if (!tiene_valor && !tipo_es_void(funcion_actual)) {
        char error_msg[512];
        snprintf(error_msg, sizeof(error_msg),
                "'return' sin valor en una funcion que no retorna void\n"
                "Nota: declarado aqui: %u:%u",
                funcion_actual->linea, funcion_actual->columna);
        registrar_error(ERROR_SEMANTICO, error_msg, exp_return->linea, exp_return->columna);
        return RETURN_SIN_VALOR;
    }
    
    // Caso 5.2: Tipos incompatibles en return
    if (tiene_valor && !tipos_son_compatibles(funcion_actual, exp_return)) {
        char error_msg[512];
        char *tipo_expr_str = print_tipo_info(exp_return);
        char *tipo_func_str = print_tipo_de_dato(funcion_actual->tipo);

        snprintf(error_msg, sizeof(error_msg),
                "Incompatibilidad de tipos al retornar el tipo '%s' pero se esperaba '%s'",
                tipo_expr_str, tipo_func_str);

        free(tipo_expr_str);
        free(tipo_func_str);
        registrar_error(ERROR_SEMANTICO, error_msg, exp_return->linea, exp_return->columna);
        return RETURN_TIPO_INCORRECTO;
    }
    
    // Caso 3.6: Operando con valor de retorno void
    if (tiene_valor && tipo_es_void(exp_return)) {
        char error_msg[256];
        snprintf(error_msg, sizeof(error_msg),
                "No se ignora el valor de retorno void como deberia ser");
        registrar_error(ERROR_SEMANTICO, error_msg, exp_return->linea, exp_return->columna);
    }
    
    return OK;
}

// 9. Validación de uso de valor void
int validar_uso_valor_void(Info_General *exp, unsigned int linea, unsigned int columna) {
    // Caso 3.6: Uso de valor de retorno void
    if (tipo_es_void(exp)) {
        char error_msg[256];
        snprintf(error_msg, sizeof(error_msg),
                "No se ignora el valor de retorno void como deberia ser");
        registrar_error(ERROR_SEMANTICO, error_msg, linea, columna);
        return USO_VALOR_VOID;
    }
    return OK;
}

// ====== REGISTRAR SÍMBOLOS Y ERRORES ======

void registrar_variable(Info_General *var) {
    int error_detectado = validar_declaracion_variable(var);
    if (error_detectado == OK) {
        // No había error: agregar la variable a la tabla de símbolos
        agregar_a_lista(g_TablaDeSimbolos[VARIABLES_DECLARADAS], var);
    } else {
        // La validación ya registró el error semántico; liberar la estructura.
        destruir_generico(var);
    }
}

void registrar_funcion(Info_General *func) {
    // Si ya existe una definición previa y esta es solo una declaración,
    // ignorar la nueva declaración (no registrar, no crear error).
    if (func && func->nombre) {
        Info_General *existente = buscar_funcion(func);
        if (existente) {
            // ya existe una definicion previa -> si la nueva es solo declaracion, ignorar
            if (existente->esDefinicion && !func->esDefinicion) {
                destruir_generico(func);
                return;
            }
            // si ya existe la misma declaracion (ambas no-definicion), evitar duplicado silencioso
            if (!existente->esDefinicion && !func->esDefinicion) {
                destruir_generico(func);
                return;
            }
        }
    }

    int error_detectado = validar_declaracion_funcion(func);
    if (error_detectado == OK) {
        agregar_a_lista(g_TablaDeSimbolos[FUNCIONES_DECLARADAS], func);

        // Agregar parámetros a la tabla si no son void
        if (func->lista_parametros && func->lista_parametros->cantidad > 0) {
            Info_General *primer_param = (Info_General*)func->lista_parametros->inicio->dato;
            if (primer_param->tipo.tipo != TIPO_VOID) {
                Nodo *actual = func->lista_parametros->inicio;
                while (actual) {
                    Info_General *var = (Info_General*)actual->dato;
                    /* Duplicar cada parámetro antes de añadirlo a la tabla de
                       símbolos para evitar ownership compartido (double-free) */
                    Info_General *var_dup = duplicar_info_general(var);
                    agregar_a_lista(g_TablaDeSimbolos[VARIABLES_PARAMETROS], var_dup);
                    actual = actual->siguiente;
                }
            }
        }
    } else {
        // La validación ya registró el mensaje semántico específico; solo liberar la estructura.
        destruir_generico(func);
    }
}

void registrar_error(TipoDeError tipo_error, const char *mensaje_error, int linea, int columna) {
    TipoDeDato tipo_vacio = {TIPO_NO_CORRESPONDE, 0, 0, 0, 0, 0, 0, 0};
    Info_General *error = generar_info_general(mensaje_error, tipo_vacio, 0, NULL, linea, columna);
    
    agregar_a_lista(g_ListadosDeErrores[tipo_error], error);
}

void registrar_lista_variables(TipoDeDato tipo_gral, Lista *lista_variables){
    if (!lista_variables) return;
    
    Nodo *actual = lista_variables->inicio;
    while (actual) {
        Info_General *var = (Info_General*)actual->dato;
        
        /* Aplicar el tipo general a esta variable */
        TipoDeDato tipo_temp = tipo_gral;
        tipo_temp.esPuntero = var->tipo.esPuntero;
        var->tipo = tipo_temp;

        /* Duplicar la variable para registrar (evita problemas si hay error) */
        Info_General *var_copia = duplicar_info_general(var);
        
        /* Validar y registrar individualmente */
        int error = validar_declaracion_variable(var_copia);
        
        if (error == OK) {
            /* Sin error: agregar a la tabla */
            agregar_a_lista(g_TablaDeSimbolos[VARIABLES_DECLARADAS], var_copia);
        } else {
            /* Con error: ya se registró el error, solo liberar */
            destruir_generico(var_copia);
        }
        
        actual = actual->siguiente;
    }
    
    /* Limpiar la lista original (ya procesamos todo) */
    destruir_lista(lista_variables);
}
