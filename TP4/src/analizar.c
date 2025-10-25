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
    if (error_detectado != 0) {
        agregar_a_lista(g_TablaDeSimbolos[VARIABLES_DECLARADAS], var);
    }
    
}

void registrar_funcion(Info_General *func) {

    int error_detectado = validar_declaracion_funcion(func->nombre, func->tipo, func->lista_parametros, func->esDefinicion, func->linea, func->columna);
    agregar_a_lista(g_TablaDeSimbolos[FUNCIONES_DECLARADAS], func);
}




void registrar_error(TipoDeError tipo_error, const char *mensaje_error, int linea, int columna) {
    TipoDeDato tipo_vacio = {TIPO_NO_CORRESPONDE, 0, 0, 0, 0, 0};
    Info_General *error = generar_info_general(mensaje_error, tipo_vacio, 0, NULL, linea, columna);
    
    agregar_a_lista(g_ListadosDeErrores[tipo_error], error);
}
