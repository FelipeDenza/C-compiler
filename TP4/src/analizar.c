#include <analizar.h>
#include <gestion_memoria.h>

// ====== REGISTRAR SIMBOLOS Y ERRORES ======

void registrar_variable(TipoDeDato tipo, const char *nombre, unsigned int scope, TipoDeParametro por_referencia, unsigned int linea, unsigned int columna) {
    Variable *var = generar_variable(nombre, tipo, scope, por_referencia, linea, columna);
    agregar_a_lista(g_TablaDeSimbolos[VARIABLES_DECLARADAS], var);
}

void registrar_funcion(TipoDeDato tipo_retorno, const char *nombre, Lista *lista_parametros, unsigned int linea, unsigned int columna) {
    Funcion *func = (Funcion *)malloc(sizeof(Funcion));
    func->info = generar_info_general(nombre, tipo_retorno, linea, columna);
    func->parametros = lista_parametros;
    func->es_definicion = 1; // Por ahora asumimos que todas son definiciones
    
    agregar_a_lista(g_TablaDeSimbolos[FUNCIONES_DECLARADAS], func);
}

void registrar_error(TipoDeError tipo_error, const char *mensaje_error, int linea, int columna) {
    TipoDeDato tipo_vacio = {TIPO_NO_CORRESPONDE, 0, 0, 0, 0, 0};
    Info_General *error = generar_info_general(mensaje_error, tipo_vacio, linea, columna);
    
    agregar_a_lista(g_ListadosDeErrores[tipo_error], error);
}
