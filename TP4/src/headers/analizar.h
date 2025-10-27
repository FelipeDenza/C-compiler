#pragma once

#include <headers_esenciales.h>
#include <gestion_memoria.h>

// ====== REGISTRAR SÍMBOLOS Y ERRORES ======

void registrar_variable(Info_General *var);
void registrar_funcion(Info_General *func);
void registrar_error(TipoDeError tipo_error, const char *mensaje_error, int linea, int columna);
void registrar_lista_variables(TipoDeDato tipo_gral, Lista *lista_variables);

// ====== FUNCIONES ORQUESTADORAS DE VALIDACIÓN ======

// 1. Control de tipos en operador de multiplicación
int validar_operacion_multiplicacion(Info_General *exp_izq, Info_General *exp_der, unsigned int linea_op, unsigned int columna_op);

// 2. Control de declaración de símbolos (variables)
int validar_declaracion_variable(Info_General *var);

// 3. Control de declaración de símbolos (funciones)
int validar_declaracion_funcion(Info_General *func);

// 4. Validación de invocación de funciones
int validar_invocacion_funcion(Info_General *func_invocada);

// 5. Validación de uso de identificadores
int validar_uso_identificador(Info_General *exp);

// 6. Validación de asignación
int validar_asignacion(Info_General *var_izq, Info_General *exp_der, int es_inicializacion);

// 7. Validación de lvalue
int validar_lvalue(Info_General *var);

// 8. Validación de sentencias return
int validar_sentencia_return(Info_General *exp_return, int tiene_valor);

// 9. Validación de uso de valor void
int validar_uso_valor_void(Info_General *exp, unsigned int linea, unsigned int columna);