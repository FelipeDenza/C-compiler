#include <general.h>
#include <analizar.h>
#include <gestion_memoria.h>
#include <validaciones.h>
#include <reporte.h>

// Variables globales para el contexto
Info_General *funcion_actual = NULL;
int dentro_de_funcion = 0;

// ====== FUNCIONES DE BÚSQUEDA ======

Info_General* buscar_variable(Info_General* exp) {
    char *nombre = strdup(exp->nombre);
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

Info_General* buscar_funcion(Info_General* exp) {
    char *nombre = strdup(exp->nombre);
    if (!nombre) return NULL;
    Nodo *actual = g_TablaDeSimbolos[FUNCIONES_DECLARADAS]->inicio;
    Info_General *first_match = NULL;
    while (actual != NULL) {
        Info_General *func = (Info_General *)actual->dato;
        if (strcmp(func->nombre, nombre) == 0) {
            if (func->esDefinicion) {
                return func; /* preferir definiciones */
            }
            if (!first_match) first_match = func;
        }
        actual = actual->siguiente;
    }
    return first_match;
}

// ====== FUNCIONES DE VALIDACIÓN ATÓMICAS ======

// Validaciones de existencia

int existe_variable(Info_General *exp) {
    char *nombre = strdup(exp->nombre);
    //if (buscar_variable(!exp) ) return IDENTIFICADOR_SIN_DECLARAR;
    return buscar_variable(exp) != NULL;
    return OK;
}

int existe_funcion(Info_General *exp) {
    char *nombre = strdup(exp->nombre);
    //if (buscar_funcion(!nombre)) return IDENTIFICADOR_SIN_DECLARAR;
    if (!buscar_funcion(exp)) return IDENTIFICADOR_SIN_DECLARAR;
    return OK;
}

int existe_simbolo(Info_General *exp) {
    char *nombre = strdup(exp->nombre);
    return existe_variable(exp) || existe_funcion(exp);
}

// Comparación de tipos

int tipo_es_aritmetico(Info_General* exp) {
    TipoDeDato tipo = exp->tipo;
    return tipo.tipo == TIPO_INT || tipo.tipo == TIPO_FLOAT || 
           tipo.tipo == TIPO_DOUBLE || tipo.tipo == TIPO_CHAR ||
           tipo.tipo == TIPO_SHORT;
}

int tipo_es_void(Info_General* exp) {
    TipoDeDato tipo = exp->tipo;
    return tipo.tipo == TIPO_VOID && !tipo.esPuntero;
}

int tipos_son_identicos(Info_General* exp1, Info_General* exp2) {
    TipoDeDato tipo1 = exp1->tipo;
    TipoDeDato tipo2 = exp2->tipo;
    if (tipo1.tipo != tipo2.tipo) return FALSE;
    if (tipo1.esUnsigned != tipo2.esUnsigned) return FALSE;
    if (tipo1.esConst != tipo2.esConst) return FALSE;
    if (tipo1.esPuntero != tipo2.esPuntero) return FALSE;
    if (tipo1.esShort != tipo2.esShort) return FALSE;
    if (tipo1.esLong != tipo2.esLong) return FALSE;
    if (tipo1.esArray != tipo2.esArray) return FALSE;
    if (tipo1.esArray && tipo1.tamanioArray != tipo2.tamanioArray) return FALSE;
    return TRUE;
}

int tipos_son_compatibles(Info_General* exp1, Info_General* exp2) {
    Info_General* tipo1 = exp1;
    Info_General* tipo2 = exp2;
    if (tipos_son_identicos(tipo1, tipo2)) return TRUE;
    
    if (tipo1->tipo.esPuntero && tipo2->tipo.esPuntero) {
        if (tipo1->tipo.tipo == TIPO_VOID || tipo2->tipo.tipo == TIPO_VOID) return TRUE;
    }
    
    if (!tipo1->tipo.esPuntero && !tipo2->tipo.esPuntero && 
        tipo_es_aritmetico(tipo1) && tipo_es_aritmetico(tipo2)) {
        return TRUE;
    }
    
    if (tipo1->tipo.esArray && tipo2->tipo.esPuntero) {
        Info_General* temp = tipo1;
        temp->tipo.esArray = 0;
        temp->tipo.esPuntero = 1;
        return tipos_son_compatibles(temp, tipo2);
    }
    
    return FALSE;
}

int es_lvalue_modificable(Info_General* exp) {
    TipoDeDato tipo = exp->tipo;
    return !tipo.esConst && !tipo.esPuntero && !tipo.esArray;
}

// Verificaciones específicas para variables

int es_redeclaracion_variable_mismo_tipo(Info_General* exp) {
    char *nombre = strdup(exp->nombre);
    TipoDeDato tipo = exp->tipo;
    Info_General *var_existente = buscar_variable(exp);
    if (!var_existente) return FALSE;
    return tipos_son_identicos(var_existente, exp);
}

int es_redeclaracion_variable_distinto_tipo(Info_General* exp) {
    char *nombre = strdup(exp->nombre);
    TipoDeDato tipo = exp->tipo;
    Info_General *var_existente = buscar_variable(exp);
    if (!var_existente) return FALSE;
    return !tipos_son_identicos(var_existente, exp);
}

int es_conflicto_variable_con_funcion(Info_General *exp) {
    char *nombre = strdup(exp->nombre);
    return existe_funcion(exp);
}

// Verificaciones específicas para funciones

int es_redeclaracion_funcion_mismo_tipo(Info_General *exp) {
    char *nombre = strdup(exp->nombre);
    TipoDeDato tipo = exp->tipo;
    Info_General *func_existente = buscar_funcion(exp);
    if (!func_existente) return FALSE;
    return tipos_son_identicos(func_existente, exp);
}

int es_redeclaracion_funcion_distinto_tipo(Info_General *exp) {
    char *nombre = strdup(exp->nombre);
    TipoDeDato tipo = exp->tipo;
    Info_General *func_existente = buscar_funcion(exp);
    if (!func_existente) return FALSE;
    return !tipos_son_identicos(func_existente,exp);
}

int es_redefinicion_funcion(Info_General *exp) {
    char *nombre = strdup(exp->nombre);
    int es_definicion = exp->esDefinicion;
    if (!es_definicion) return FALSE;
    Info_General *func_existente = buscar_funcion(exp);
    if (!func_existente) return FALSE;
    return func_existente->esDefinicion;
}

int es_conflicto_funcion_con_variable(Info_General *exp) {
    //char *nombre = strdup(exp->nombre);
    return existe_variable(exp);
}

// Verificaciones de invocación

int tiene_cantidad_correcta_argumentos(Info_General *func) {
    const char *nombre = func->nombre;
    Info_General *existe_funcion = buscar_funcion(func);
    if (!existe_funcion)
    {
        return IDENTIFICADOR_SIN_DECLARAR;
    }
    if (!func || !func->lista_parametros) return INVOCACION_INCORRECTA;
    unsigned int num_args = func->lista_parametros->cantidad;
    unsigned int num_parametros = func->lista_parametros->cantidad;
    if (num_args < num_parametros) return INVOCACION_FUNCION_MENOS_ARGUMENTOS;
    if (num_args > num_parametros) return INVOCACION_FUNCION_MAS_ARGUMENTOS;
    return num_args == num_parametros;
}

int es_funcion_invocable(Info_General *info) {
    if (!info) return FALSE;
    // Es invocable si tiene lista de parámetros (incluso vacía) != NULL
    return info->lista_parametros != NULL;
}

// Verificaciones de asignación

int es_asignacion_a_const(Info_General *var) {
    if (!var) return FALSE;
    return var->tipo.esConst;
}

int son_tipos_compatibles_para_asignacion(Info_General* tipo_izq, Info_General* tipo_der) {
    return tipos_son_compatibles(tipo_izq, tipo_der);
}

// Verificaciones de return

//CHECK ESTA ULTIMA FUNCION, TENEMOS QUE VER LA FORMA DE TENER EL VALOR DEL RETURN
int return_tiene_valor_correcto(Info_General* tipo_func, Info_General* tipo_expr, int tiene_valor) {
    // Si la función retorna void, el return no debe tener valor
    if (tipo_es_void(tipo_func)) {
        return !tiene_valor;
    }
    
    // Si la función no retorna void, el return debe tener valor
    if (!tiene_valor) {
        return FALSE;
    }
    
    // El tipo del valor retornado debe ser compatible
    return tipos_son_compatibles(tipo_func, tipo_expr);
}
