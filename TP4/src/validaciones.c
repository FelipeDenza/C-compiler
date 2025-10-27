#include <general.h>
#include <analizar.h>
#include <gestion_memoria.h>
#include <validaciones.h>
#include <reporte.h>

// Variables globales para el contexto
Info_General *funcion_actual = NULL;
int dentro_de_funcion = 0;

// ====== FUNCIONES DE BUSQUEDA ======

Info_General *buscar_en_TS(TipoDeTablaSimbolos indice_lista, Info_General *buscado){
    if(!buscado->nombre)
        return NULL;
    Nodo *actual = g_TablaDeSimbolos[indice_lista]->inicio;
    Info_General *primer_match = NULL;
    while (actual){
        Info_General *info_gral_actual = (Info_General *)actual->dato;
        if( ! strcmp( buscado->nombre, info_gral_actual->nombre )){ // strcmp da 0 cuando son iguales
            if(indice_lista != FUNCIONES_DECLARADAS || info_gral_actual->esDefinicion)
                return info_gral_actual; // devuelve inmediatamente si no es funcion o si es definicion
            if (!primer_match)
                primer_match = info_gral_actual; // guarda la primera declaracion encontrada
        }
        actual = actual->siguiente;
    }
    return primer_match;
}

Info_General* buscar_variable(Info_General* exp) {
    Info_General* var = buscar_en_TS(VARIABLES_DECLARADAS, exp);
    if(!var)
        var = buscar_en_TS(VARIABLES_PARAMETROS, exp);
    return var;
}

Info_General* buscar_funcion(Info_General* exp) {
    return buscar_en_TS(FUNCIONES_DECLARADAS, exp);
}

// ====== FUNCIONES DE VALIDACION ATOMICAS ======

// Validaciones de existencia

TErrorSemantico existe_variable(Info_General *exp) {
    return !buscar_variable(exp) ? IDENTIFICADOR_SIN_DECLARAR : OK;
}

TErrorSemantico existe_funcion(Info_General *exp) {
    return buscar_funcion(exp) == NULL ? IDENTIFICADOR_SIN_DECLARAR : OK;
}

TErrorSemantico existe_simbolo(Info_General *exp) {
    TErrorSemantico result = existe_variable(exp);
    if (result != OK)
        result = existe_funcion(exp);
    return result;
}

// Comparacion de tipos

BOOLEANO tipo_es_aritmetico(Info_General* exp) {
    TipoDeDato tipo = exp->tipo;
    return tipo.tipo == TIPO_INT || tipo.tipo == TIPO_FLOAT || 
           tipo.tipo == TIPO_DOUBLE || tipo.tipo == TIPO_CHAR ||
           tipo.tipo == TIPO_SHORT;
}

BOOLEANO tipo_es_void(Info_General* exp) {
    TipoDeDato tipo = exp->tipo;
    return tipo.tipo == TIPO_VOID && !tipo.esPuntero;
}

BOOLEANO tipos_son_identicos(Info_General* exp1, Info_General* exp2) {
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

BOOLEANO tipos_son_compatibles(Info_General* exp1, Info_General* exp2) {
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
        Info_General* temp = duplicar_info_general(tipo1);
        temp->tipo.esArray = 0;
        temp->tipo.esPuntero = 1;
        int result = tipos_son_compatibles(temp, tipo2);
        destruir_generico(temp);
        return result;
    }
    
    return FALSE;
}

BOOLEANO es_lvalue_modificable(Info_General* exp) {
    TipoDeDato tipo = exp->tipo;
    return !tipo.esConst && !tipo.esPuntero && !tipo.esArray;
}

// Verificaciones especi­ficas para variables

BOOLEANO es_redeclaracion_variable_mismo_tipo(Info_General* exp) {
    Info_General *var_existente = buscar_variable(exp);
    if (!var_existente) return FALSE;
    return tipos_son_identicos(var_existente, exp);
}

BOOLEANO es_redeclaracion_variable_distinto_tipo(Info_General* exp) {
    Info_General *var_existente = buscar_variable(exp);
    if (!var_existente) return FALSE;
    return !tipos_son_identicos(var_existente, exp);
}

BOOLEANO es_conflicto_variable_con_funcion(Info_General *exp) {
    return existe_funcion(exp) == OK; // Si existe una funcion da error
}

// Verificaciones especi­ficas para funciones

BOOLEANO es_redeclaracion_funcion_mismo_tipo(Info_General *exp) {
    Info_General *func_existente = buscar_funcion(exp);
    if (!func_existente) return FALSE;
    return tipos_son_identicos(func_existente, exp);
}

BOOLEANO es_redeclaracion_funcion_distinto_tipo(Info_General *exp) {
    Info_General *func_existente = buscar_funcion(exp);
    if (!func_existente) return FALSE;
    return !tipos_son_identicos(func_existente,exp);
}

BOOLEANO es_redefinicion_funcion(Info_General *exp) {
    if (!exp->esDefinicion) 
        return FALSE;
    Info_General *func_existente = buscar_funcion(exp);
    if (!func_existente) 
        return FALSE;
    return func_existente->esDefinicion;
}

BOOLEANO es_conflicto_funcion_con_variable(Info_General *exp) {
    return existe_variable(exp) == OK; // Si existe una variable da error
}

// Verificaciones de invocacion

TErrorSemantico tiene_cantidad_correcta_argumentos(Info_General *func) {
    Info_General *func_existente = buscar_funcion(func);
    if (!func_existente)
        return IDENTIFICADOR_SIN_DECLARAR;
    
    /* Contar argumentos pasados */
    unsigned int num_args = func->lista_parametros ? func->lista_parametros->cantidad : 0;
    
    /* Contar parámetros esperados, considerando el caso especial de void */
    unsigned int num_parametros = 0;
    if (func_existente->lista_parametros && func_existente->lista_parametros->cantidad > 0) {
        /* Verificar si es un único parámetro void (significa 0 parámetros) */
        Info_General *primer_param = (Info_General*)func_existente->lista_parametros->inicio->dato;
        if (func_existente->lista_parametros->cantidad == 1 && 
            primer_param->tipo.tipo == TIPO_VOID && 
            !primer_param->tipo.esPuntero) {
            num_parametros = 0;  /* void significa "sin parámetros" */
        } else {
            num_parametros = func_existente->lista_parametros->cantidad;
        }
    }
    
    if (num_args < num_parametros) 
        return INVOCACION_FUNCION_MENOS_ARGUMENTOS;
    if (num_args > num_parametros) 
        return INVOCACION_FUNCION_MAS_ARGUMENTOS;
    
    return OK;
}

BOOLEANO es_funcion_invocable(Info_General *func) {
    if (!func) return FALSE;
    // Es invocable si tiene lista de parametros (incluso vaci­a) != NULL
    return func->lista_parametros != NULL;
}

// Verificaciones de asignacion

BOOLEANO es_asignacion_a_const(Info_General *var) {
    if (!var) return FALSE;
    return var->tipo.esConst;
}

BOOLEANO son_tipos_compatibles_para_asignacion(Info_General* tipo_izq, Info_General* tipo_der) {
    return tipos_son_compatibles(tipo_izq, tipo_der);
}

// Verificaciones de return

/* Comprueba que el return tenga el valor correcto según el tipo de la función */
BOOLEANO return_tiene_valor_correcto(Info_General* tipo_func, Info_General* tipo_expr, int tiene_valor) {
    // Si la funcion retorna void, el return no debe tener valor
    if (tipo_es_void(tipo_func)) {
        return !tiene_valor;
    }
    
    // Si la funcion no retorna void, el return debe tener valor
    if (!tiene_valor) {
        return FALSE;
    }
    
    // El tipo del valor retornado debe ser compatible
    return tipos_son_compatibles(tipo_func, tipo_expr);
}
