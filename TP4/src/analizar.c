#include <analizar.h>
#include <validaciones.h>
#include <gestion_memoria.h>

// ====== REGISTRAR SIMBOLOS Y ERRORES ======
void validar_variable(Info_General *var){
    validar_declaracion_variable(var->nombre, var->tipo, var->linea, var->columna);
}

void validar_funcion(Info_General *func){
    validar_declaracion_funcion(func->nombre, func->tipo, func->lista_parametros, func->esDefinicion, func->linea, func->columna);
}

void registrar_variable(Info_General *var) {
    
    int error_detectado = validar_declaracion_variable(var->nombre, var->tipo, var->linea, var->columna);
    if (error_detectado == 0) {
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
        Info_General *existente = buscar_funcion(func->nombre);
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

    int error_detectado = validar_declaracion_funcion(func->nombre, func->tipo, func->lista_parametros, func->esDefinicion, func->linea, func->columna);
    if (error_detectado == 0) {
        agregar_a_lista(g_TablaDeSimbolos[FUNCIONES_DECLARADAS], func);

        Info_General *primer_param = (Info_General*)func->lista_parametros->inicio->dato;
        if(primer_param->tipo.tipo != TIPO_VOID){
            Nodo *actual = func->lista_parametros->inicio;
            while (actual){
                Info_General *var = (Info_General*)actual->dato;
                agregar_a_lista(g_TablaDeSimbolos[VARIABLES_PARAMETROS], var);
                actual = actual->siguiente;
            }
        }
    } else {
        // La validación ya registró el mensaje semántico específico; solo liberar la estructura.
        destruir_generico(func);
    }
}

void registrar_error(TipoDeError tipo_error, const char *mensaje_error, int linea, int columna) {
    TipoDeDato tipo_vacio = {TIPO_NO_CORRESPONDE, 0, 0, 0, 0, 0};
    Info_General *error = generar_info_general(mensaje_error, tipo_vacio, 0, NULL, linea, columna);
    
    agregar_a_lista(g_ListadosDeErrores[tipo_error], error);
}

void registrar_lista_variables(TipoDeDato tipo_gral, Lista *lista_variables){
    Nodo *actual = lista_variables->inicio;
    while (actual){
        Info_General *var = (Info_General*)actual->dato;
        TipoDeDato tipo_temp = tipo_gral;
        tipo_temp.esPuntero = var->tipo.esPuntero;

        var->tipo = tipo_temp;
        //printf("linea: %d, columna: %d ==== ",var->linea, var->columna );
        //printf("var nombre '%s', tipo '%d', tipo_gral '%d'\n", var->nombre, var->tipo.tipo, tipo_gral.tipo);

        registrar_variable(var);

        actual = actual->siguiente;
    }
}