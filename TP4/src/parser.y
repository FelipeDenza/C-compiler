%{
#include <headers_esenciales.h>
#include <general.h>
#include <gestion_memoria.h>
#include <analizar.h>
#include <validaciones.h>
#define SCOPE_GLOBAL 0
extern int yylex(void);
void yyerror(const char*);

// Variables para tracking de contexto
static unsigned int scope_actual = SCOPE_GLOBAL;
static TipoDeDato tipo_actual;
%}

%error-verbose
%locations

%union {
    char *cadena;
    int entero;
    double real;
    TipoDeDato tipo_dato;
    Info_General *info_gral;
    Lista *lista;
}

/* Tokens - Literales y constantes */
%token <entero> CTE_ENTERA
%token <real> CTE_REAL
%token <cadena> CTE_CARACTER LITERAL_CADENA IDENTIFICADOR

/* Tokens - Palabras reservadas (tipos) */
%token INT DOUBLE CHAR FLOAT VOID
%token SIGNED UNSIGNED SHORT LONG
%token CONST VOLATILE
%token STRUCT UNION ENUM TYPEDEF
%token AUTO REGISTER STATIC EXTERN

/* Tokens - Palabras reservadas (control) */
%token IF ELSE SWITCH CASE DEFAULT
%token WHILE DO FOR
%token GOTO CONTINUE BREAK RETURN
%token SIZEOF

/* Tokens - Operadores */
%token INC DEC EQ NE LE GE AND OR
%token ADD_ASSIGN SUB_ASSIGN MUL_ASSIGN DIV_ASSIGN MOD_ASSIGN

/* Tipos no terminales */
%type <tipo_dato> especificador_tipo tipo_base modificadores_tipo
//%type <info_gral> declarador declarador_directo 
%type <info_gral> declarador_variable declarador_funcion declaracion_funcion parametro
%type <lista> lista_declaradores lista_parametros 
%type <info_gral> declarador_variable_init
%type <lista> lista_argumentos_opt lista_argumentos
//%type <cadena> identificador_opt

%start programa

%%

programa
    : lista_declaraciones_externas
    | /* vacío */
    ;

lista_declaraciones_externas
    : declaracion_externa
    | lista_declaraciones_externas declaracion_externa
    ;

declaracion_externa
    : definicion_funcion
    | declaracion_funcion
    | declaracion
    | error ';' { yyerrok; }
    ;

/* ===== DEFINICIONES DE FUNCIONES ===== */

definicion_funcion
    : especificador_tipo declarador_funcion {
        tipo_actual = $1;
        $2->tipo = $1;
        $2->esDefinicion = 1;
        Info_General *func = duplicar_info_general($2);
        registrar_funcion(func);
        destruir_generico($2);
      } cuerpo_funcion
    ;
declaracion_funcion
    : especificador_tipo declarador_funcion ';'{
        tipo_actual = $1;
        $2->tipo = $1;
        $2->esDefinicion = 0;
        Info_General *func = duplicar_info_general($2);
        registrar_funcion(func);
        destruir_generico($2);
    }
    ;


cuerpo_funcion
    : '{' { scope_actual++; } lista_sentencias_opt '}' { scope_actual--; }
    ;

lista_sentencias_opt
    : lista_sentencias
    | /* vacío */
    ;

lista_sentencias
    : sentencia
    | lista_sentencias sentencia
    ;

/* ===== DECLARACIONES ===== */

declaracion
    : especificador_tipo lista_declaradores ';' {
        registrar_lista_variables($1, $2);
      }
    | especificador_tipo ';'
    ;

lista_declaradores
    : declarador_variable_init {
        /* trazado: primera alternativa */
        fprintf(stderr, "DBG: lista_declaradores -> single at %d:%d name='%s'\n",
                @1.first_line, @1.first_column, ($1 && $1->nombre) ? $1->nombre : "(null)");
        $$ = crear_lista(destruir_generico);
        agregar_a_lista($$, $1);
      }
    | lista_declaradores ',' declarador_variable_init {
        /* trazado: alternativa recursiva */
        fprintf(stderr, "DBG: lista_declaradores -> recur at %d:%d name='%s'\n",
                @3.first_line, @3.first_column, ($3 && $3->nombre) ? $3->nombre : "(null)");
        $$ = $1;
        agregar_a_lista($$, $3);
      }
    ;

declarador_variable_init
    : declarador_variable {
        $$ = $1;
      }
    /* usar expresion_asignacion (assignment-expression) para que la coma
       fuera del paréntesis actúe como separador de declaradores */
    | declarador_variable '=' expresion_asignacion {
        $$ = $1;
        /* la expresion_asignacion se procesa semánticamente en acciones posteriores */
      }
    ;

/* ===== ESPECIFICADORES DE TIPO ===== */

especificador_tipo
    : tipo_base
    | modificadores_tipo tipo_base {
        $$ = $2;
        $$.esUnsigned = $1.esUnsigned;
        $$.esConst = $1.esConst;
        $$.esShort = $1.esShort;
        $$.esLong = $1.esLong;
      }
    | tipo_base modificadores_tipo {
        $$ = $1;
        $$.esUnsigned = $2.esUnsigned;
        $$.esConst = $2.esConst;
        $$.esShort = $2.esShort;
        $$.esLong = $2.esLong;
      }
    | modificadores_tipo {   /* <- nueva alternativa: p.e. 'unsigned long' */
        $$ = $1;
      }
    ;

tipo_base
    : VOID   { $$ = generar_tipo_de_dato(TIPO_VOID, 0, 0, 0, 0, 0, 0, 0); }
    | CHAR   { $$ = generar_tipo_de_dato(TIPO_CHAR, 0, 0, 0, 0, 0, 0, 0); }
    | INT    { $$ = generar_tipo_de_dato(TIPO_INT, 0, 0, 0, 0, 0, 0, 0); }
    | FLOAT  { $$ = generar_tipo_de_dato(TIPO_FLOAT, 0, 0, 0, 0, 0, 0, 0); }
    | DOUBLE { $$ = generar_tipo_de_dato(TIPO_DOUBLE, 0, 0, 0, 0, 0, 0, 0); }
    | SHORT  { $$ = generar_tipo_de_dato(TIPO_SHORT, 0, 0, 0, 0, 0, 0, 0); }
    | STRUCT IDENTIFICADOR { $$ = generar_tipo_de_dato(TIPO_STRUCT, 0, 0, 0, 0, 0, 0, 0); free($2); }
    | UNION IDENTIFICADOR  { $$ = generar_tipo_de_dato(TIPO_UNION, 0, 0, 0, 0, 0, 0, 0); free($2); }
    | ENUM IDENTIFICADOR   { $$ = generar_tipo_de_dato(TIPO_ENUM, 0, 0, 0, 0, 0, 0, 0); free($2); }
    ;

modificadores_tipo
    : UNSIGNED { $$ = generar_tipo_de_dato(TIPO_INT, 1, 0, 0, 0, 0, 0, 0); }
    | CONST    { $$ = generar_tipo_de_dato(TIPO_INT, 0, 1, 0, 0, 0, 0, 0); }
    | SHORT    { $$ = generar_tipo_de_dato(TIPO_INT, 0, 0, 0, 1, 0, 0, 0); }
    | LONG     { $$ = generar_tipo_de_dato(TIPO_INT, 0, 0, 0, 0, 1, 0, 0); }
    | LONG LONG { $$ = generar_tipo_de_dato(TIPO_INT, 0, 0, 0, 0, 2, 0, 0); }
    | modificadores_tipo UNSIGNED { $$ = $1; $$.esUnsigned = 1; }
    | modificadores_tipo CONST    { $$ = $1; $$.esConst = 1; }
    | modificadores_tipo SHORT    { $$ = $1; $$.esShort = 1; }
    | modificadores_tipo LONG     { $$ = $1; $$.esLong++; }
    ;

/* ===== DECLARADORES ===== */

/*
declarador
    : '*' declarador_directo {
        $$ = $2;
        $$->tipo.esPuntero = 1;
    }
    | declarador_directo {
        $$ = $1;
        $$->tipo.esPuntero = 0;
    }
    ;

declarador_directo
    : IDENTIFICADOR {
        $$ = generar_info_general($1, tipo_actual, scope_actual, NULL, @1.first_line, @1.first_column); //TODO
        $$->nombre = strdup($1);
        $$->tipo = tipo_actual;
        //$$->es_funcion = 0;  // Marca: aún no sabemos si es función
        free($1);
    }
    | declarador_directo '(' lista_parametros ')' {
        $$ = $1;
        //$$->es_funcion = 1;  // AHORA sabemos que ES función
        Info_General *func = duplicar_info_general($1);
        func->lista_parametros = $3;
        registrar_funcion(func);
    }
    | declarador_directo '(' ')' {
        $$ = $1;
        //$$->es_funcion = 1;  // AHORA sabemos que ES función
        //Lista *params_vacios = crear_lista(destruir_variable);//TODO
        Info_General *func = duplicar_info_general($1);
        registrar_funcion(func);
    }
    ;
*/

declarador_variable
    : IDENTIFICADOR {
        /* Debug: mostrar el identificador crudo antes de crear la estructura */
        #ifdef DEBUG_PRINT
        fprintf(stderr, "DEBUG parser: declarador_variable token='%s' at %d:%d\n", $1, @1.first_line, @1.first_column);
        #endif

        $$ = generar_info_general(
            $1,
            generar_tipo_de_dato(TIPO_INT, 0, 0, 0, 0, 0, 0, 0), /* placeholder */
            0,
            NULL,
            @1.first_line,
            @1.first_column
        );

        #ifdef DEBUG_PRINT
        if ($$ && $$->nombre) fprintf(stderr, "DEBUG parser: generar_info_general created name='%s' (line=%d)\n", $$->nombre, $$->linea);
        #endif

        free($1);
      }
    | '*' declarador_variable {
        /* convertir en puntero: incrementar contador de niveles de puntero */
        if ($2) {
            $2->tipo.esPuntero = 1;
        }
        $$ = $2;
      }
    ;

declarador_funcion
    : '*' IDENTIFICADOR {
        tipo_actual.esPuntero = 1;
        $$ = generar_info_general(
            $2, 
            tipo_actual, 
            0, 
            crear_lista(destruir_generico), 
            @1.first_line, @1.first_column);
        free($2);
    }
    | IDENTIFICADOR {
        tipo_actual.esPuntero = 0;
        $$ = generar_info_general(
            $1, 
            tipo_actual, 
            0, 
            crear_lista(destruir_generico), 
            @1.first_line, @1.first_column);
        free($1);
    }
    | declarador_funcion '(' lista_parametros ')' {
        $$ = $1;
        destruir_lista($$->lista_parametros);
        $$->lista_parametros = $3;
    }
    | declarador_funcion '(' ')' {
        $$ = $1;
    }
    ;

/* ===== PARÁMETROS ===== */

lista_parametros
    : parametro {
        $$ = crear_lista(destruir_generico);
        agregar_a_lista($$, $1);
    }
    | lista_parametros ',' parametro {
        $$ = $1;
        agregar_a_lista($$, $3);
    }
    ;
    

parametro
    : especificador_tipo declarador_variable {
        $$ = generar_info_general(
            $2->nombre, // nombre
            $1, // tipo
            0,
            NULL,
            @1.first_line, 
            @1.first_column
        );
        free($2);
    }
    | especificador_tipo {
        $$ = generar_info_general(
            NULL, // nombre vacio
            $1, // tipo
            0,
            NULL,
            @1.first_line, 
            @1.first_column
        );
    }
    ;


/* ===== SENTENCIAS ===== */

sentencia
    : sentencia_expresion
    | sentencia_compuesta
    | sentencia_seleccion
    | sentencia_iteracion
    | sentencia_salto
    | sentencia_etiquetada
    | declaracion
    ;

sentencia_expresion
    : expresion_opt ';'
    | error ';' { yyerrok; }
    ;

sentencia_compuesta
    : '{' { scope_actual++; } lista_elementos_compuesto '}' { scope_actual--; }
    ;

lista_elementos_compuesto
    : /* vacío */
    | lista_elementos_compuesto elemento_compuesto
    ;

elemento_compuesto
    : declaracion
    | sentencia
    ;

sentencia_seleccion
    : IF '(' expresion ')' sentencia
    | IF '(' expresion ')' sentencia ELSE sentencia
    | SWITCH '(' expresion ')' sentencia_compuesta
    ;

sentencia_iteracion
    : WHILE '(' expresion ')' sentencia
    | DO sentencia WHILE '(' expresion ')' ';'
    | FOR '(' expresion_opt ';' expresion_opt ';' expresion_opt ')' sentencia
    ;

sentencia_etiquetada
    : IDENTIFICADOR ':' sentencia
    /* permitir varias sentencias bajo un case/default y añadir recuperacion local */
    | CASE expresion ':' lista_sentencias_opt
    | DEFAULT ':' lista_sentencias_opt
    /* recovery dentro de etiquetas para sincronizar en next-label o '}' */
    | CASE error ':' { registrar_error(ERROR_SINTACTICO, "error en case", @2.first_line, @2.first_column); yyerrok; }
    | DEFAULT error ':' { registrar_error(ERROR_SINTACTICO, "error en default", @2.first_line, @2.first_column); yyerrok; }
    ;

sentencia_salto
    : GOTO IDENTIFICADOR ';' { free($2); }
    | CONTINUE ';'
    | BREAK ';'
    | RETURN expresion_opt ';'
    ;

/* ===== LLAMADAS DE FUNCIÓN (atajo simple) ===== */
llamada_funcion
    : IDENTIFICADOR '(' lista_argumentos_opt ')' {
        // Construyo un Info_General mínimo con el nombre y la lista de args
        TipoDeDato tVoid = generar_tipo_de_dato(TIPO_NO_CORRESPONDE,0,0,0,0,0,0,0);
        Lista *args = $3 ? $3 : crear_lista(destruir_generico);

        Info_General *call = generar_info_general($1, tVoid, 0, args, @1.first_line, @1.first_column);

        validar_invocacion_funcion(call);   
        destruir_generico(call);            
        free($1);
    }
    ;

/* ===== EXPRESIONES ===== */

expresion_opt
    : expresion
    | /* vacío */
    ;

expresion
    : expresion_asignacion
    | expresion ',' expresion_asignacion
    ;

expresion_asignacion
    : expresion_condicional
    | expresion_unaria '=' expresion_asignacion
    | expresion_unaria ADD_ASSIGN expresion_asignacion
    | expresion_unaria SUB_ASSIGN expresion_asignacion
    | expresion_unaria MUL_ASSIGN expresion_asignacion
    | expresion_unaria DIV_ASSIGN expresion_asignacion
    | expresion_unaria MOD_ASSIGN expresion_asignacion
    ;

expresion_condicional
    : expresion_or_logico
    | expresion_or_logico '?' expresion ':' expresion_condicional
    ;

expresion_or_logico
    : expresion_and_logico
    | expresion_or_logico OR expresion_and_logico
    ;

expresion_and_logico
    : expresion_igualdad
    | expresion_and_logico AND expresion_igualdad
    ;

expresion_igualdad
    : expresion_relacional
    | expresion_igualdad EQ expresion_relacional
    | expresion_igualdad NE expresion_relacional
    ;

expresion_relacional
    : expresion_aditiva
    | expresion_relacional '<' expresion_aditiva
    | expresion_relacional '>' expresion_aditiva
    | expresion_relacional LE expresion_aditiva
    | expresion_relacional GE expresion_aditiva
    ;

expresion_aditiva
    : expresion_multiplicativa
    | expresion_aditiva '+' expresion_multiplicativa
    | expresion_aditiva '-' expresion_multiplicativa
    ;

expresion_multiplicativa
    : expresion_unaria
    | expresion_multiplicativa '*' expresion_unaria
    | expresion_multiplicativa '/' expresion_unaria
    | expresion_multiplicativa '%' expresion_unaria
    ;

expresion_unaria
    : expresion_postfijo
    | INC expresion_unaria
    | DEC expresion_unaria
    | '+' expresion_unaria
    | '-' expresion_unaria
    | '!' expresion_unaria
    | '&' expresion_unaria
    | '*' expresion_unaria
    | SIZEOF expresion_unaria
    ;

expresion_postfijo
    : expresion_primaria
    | llamada_funcion 
    | expresion_postfijo '[' expresion ']'
    | expresion_postfijo '(' lista_argumentos_opt ')'
    | expresion_postfijo INC
    | expresion_postfijo DEC
    ;

expresion_primaria
    : IDENTIFICADOR          { free($1); }
    | CTE_ENTERA
    | CTE_REAL
    | CTE_CARACTER           { free($1); }
    | LITERAL_CADENA         { free($1); }
    | '(' expresion ')'
    ;

lista_argumentos_opt
    : lista_argumentos
    | /* vacío */   { $$ = NULL; }
    ;

lista_argumentos
    : expresion_asignacion
    | lista_argumentos ',' expresion_asignacion
    ;

expresion_primaria
    : IDENTIFICADOR {
        /* Validar uso del identificador: si no existe registrar error semántico.
           Se crea un Info_General temporal con el nombre y la ubicación. */
        TipoDeDato tmp_tipo = generar_tipo_de_dato(TIPO_INT, 0, 0, 0, 0, 0, 0, 0);
        Info_General *tmp = generar_info_general($1, tmp_tipo, 0, NULL, @1.first_line, @1.first_column);
        validar_uso_identificador(tmp);
        destruir_generico(tmp);
        free($1);
      }
    | CTE_ENTERA
    | CTE_REAL
    | CTE_CARACTER { free($1); }
    | LITERAL_CADENA { free($1); }
    | '(' expresion ')'
    ;

%%

void yyerror(const char *s) {
    char mensaje[256];

    /* Si es mensaje tipo Bison verbose, intentar extraer el token inesperado
       y registrar un mensaje más compacto ("\"TOKEN\": linea N"). */
    if (s && strncmp(s, "syntax error", 12) == 0) {
        const char *p = strstr(s, "unexpected ");
        if (p) {
            p += strlen("unexpected ");
            char token[128];
            int i = 0;
            while (*p && *p != ',' && *p != '\0' && i < (int)sizeof(token)-1) token[i++] = *p++;
            token[i] = '\0';
            snprintf(mensaje, sizeof(mensaje), "\"%s\": linea %d", token, yylloc.first_line);
        } else {
            /* fallback: usar el mensaje tal cual */
            snprintf(mensaje, sizeof(mensaje), "%s", s);
        }
    } else {
        snprintf(mensaje, sizeof(mensaje), "%s", s ? s : "error sintactico");
    }

    registrar_error(ERROR_SINTACTICO, mensaje, yylloc.first_line, yylloc.first_column);
    fprintf(stderr, "Error sintáctico en línea %d, columna %d: %s\n",
            yylloc.first_line, yylloc.first_column, mensaje);
}