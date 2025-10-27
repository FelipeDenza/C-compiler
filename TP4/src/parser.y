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
static TipoDeDato tipo_actual, tipo_decl_actual;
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
%type <info_gral> expresion expresion_asignacion expresion_condicional
%type <info_gral> expresion_or_logico expresion_and_logico expresion_igualdad
%type <info_gral> expresion_relacional expresion_aditiva expresion_multiplicativa
%type <info_gral> expresion_unaria expresion_postfijo expresion_primaria
%type <info_gral> expresion_opt
%type <lista> lista_declaradores lista_parametros lista_argumentos lista_argumentos_opt
%type <info_gral> declarador_variable_init
//%type <cadena> identificador_opt

%start programa

%%

programa
    : lista_declaraciones_externas
    | /* vacÃ­o */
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
        
        /* Establecer función actual para validaciones de return */
        funcion_actual = func;
        
        destruir_generico($2);
      } cuerpo_funcion {
        /* Al terminar la función, limpiar función actual */
        funcion_actual = NULL;
      }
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
    | /* vacÃ­o */
    ;

lista_sentencias
    : sentencia
    | lista_sentencias sentencia
    ;

/* ===== DECLARACIONES ===== */

declaracion
    : especificador_tipo { tipo_decl_actual = $1; } lista_declaradores ';' {
        registrar_lista_variables($1, $3);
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
    | declarador_variable '=' expresion_asignacion {
        $$ = $1;
        if ($1 && $3) {
            Info_General *tmp_lhs = duplicar_info_general($1);
            /* aplicar el tipo capturado en la declaración y conservar '*' del declarador */
            tmp_lhs->tipo = tipo_decl_actual;
            tmp_lhs->tipo.esPuntero = $1->tipo.esPuntero;

            validar_asignacion(tmp_lhs, $3, 1); /* 1 = es inicialización */
            destruir_generico(tmp_lhs);
        }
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
        //$$->es_funcion = 0;  // Marca: aÃºn no sabemos si es funciÃ³n
        free($1);
      }
    | declarador_directo '(' lista_parametros ')' {
        $$ = $1;
        //$$->es_funcion = 1;  // AHORA sabemos que ES funciÃ³n
        Info_General *func = duplicar_info_general($1);
        func->lista_parametros = $3;
        registrar_funcion(func);
      }
    | declarador_directo '(' ')' {
        $$ = $1;
        //$$->es_funcion = 1;  // AHORA sabemos que ES funciÃ³n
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

/* ===== PARÃMETROS ===== */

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
            @2.first_line,  /* usar ubicación del declarador */
            @2.first_column
        );
        free($2);
      }
    | especificador_tipo {
        $$ = generar_info_general(
            NULL, // nombre vacio
            $1, // tipo
            0,
            NULL,
            @1.first_line,  /* usar ubicación del especificador_tipo */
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
    : /* vacÃ­o */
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
    /* permitir varias sentencias bajo un case/default y aÃ±adir recuperacion local */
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
    | RETURN expresion_opt ';' {
        /* Validar sentencia return */
        if ($2) {
            validar_sentencia_return($2, 1); // 1 = tiene valor
        } else {
            TipoDeDato tmp_tipo = generar_tipo_de_dato(TIPO_VOID, 0, 0, 0, 0, 0, 0, 0);
            Info_General *tmp = generar_info_general("", tmp_tipo, 0, NULL, @1.first_line, @1.first_column);
            validar_sentencia_return(tmp, 0); // 0 = no tiene valor
            destruir_generico(tmp);
        }
      }
    ;

/* ===== EXPRESIONES ===== */

expresion_opt
    : expresion {
        $$ = $1;
      }
    | /* vacío */ {
        $$ = NULL;
      }
    ;

expresion
    : expresion_asignacion {
        $$ = $1;
      }
    | expresion ',' expresion_asignacion {
        $$ = $3; // En la expresión coma, el resultado es el último
      }
    ;

expresion_asignacion
    : expresion_condicional {
        $$ = $1;
      }
    | expresion_unaria '=' expresion_asignacion {
        if ($1 && $3) {
            int old_line = $1->linea;
            int old_col  = $1->columna;
            $1->linea   = @1.first_line;
            $1->columna = @2.first_column;

            validar_lvalue($1);
            validar_asignacion($1, $3, 0); // 0 = no es inicialización
            validar_asignacion($1, $3, 0); /* 0 = asignación simple */

            $1->linea   = old_line;
            $1->columna = old_col;
        }
        $$ = $1;
      }
    | expresion_unaria ADD_ASSIGN expresion_asignacion {
        if ($1 && $3) {
            int old_line = $1->linea; int old_col = $1->columna;
            $1->linea   = @1.first_line; $1->columna = @2.first_column;

            validar_lvalue($1);
            validar_asignacion($1, $3, 1); /* 1 = asignación compuesta */

            $1->linea = old_line; $1->columna = old_col;
        }
        $$ = $1;
      }
    | expresion_unaria SUB_ASSIGN expresion_asignacion {
        if ($1 && $3) {
            int old_line = $1->linea; int old_col = $1->columna;
            $1->linea   = @1.first_line; $1->columna = @2.first_column;

            validar_lvalue($1);
            validar_asignacion($1, $3, 1);

            $1->linea = old_line; $1->columna = old_col;
        }
        $$ = $1;
      }
    | expresion_unaria MUL_ASSIGN expresion_asignacion {
        if ($1 && $3) {
            int old_line = $1->linea; int old_col = $1->columna;
            $1->linea   = @1.first_line; $1->columna = @2.first_column;

            validar_lvalue($1);
            validar_asignacion($1, $3, 1);

            $1->linea = old_line; $1->columna = old_col;
        }
        $$ = $1;
      }
    | expresion_unaria DIV_ASSIGN expresion_asignacion {
        if ($1 && $3) {
            int old_line = $1->linea; int old_col = $1->columna;
            $1->linea   = @1.first_line; $1->columna = @2.first_column;

            validar_lvalue($1);
            validar_asignacion($1, $3, 1);

            $1->linea = old_line; $1->columna = old_col;
        }
        $$ = $1;
      }
    | expresion_unaria MOD_ASSIGN expresion_asignacion {
        if ($1 && $3) {
            int old_line = $1->linea; int old_col = $1->columna;
            $1->linea   = @1.first_line; $1->columna = @2.first_column;

            validar_lvalue($1);
            validar_asignacion($1, $3, 1);

            $1->linea = old_line; $1->columna = old_col;
        }
        $$ = $1;
      }
    ;

expresion_condicional
    : expresion_or_logico {
        $$ = $1;
      }
    | expresion_or_logico '?' expresion ':' expresion_condicional {
        $$ = $3; // Simplificado: retorna tipo de la expresión verdadera
      }
    ;

expresion_or_logico
    : expresion_and_logico {
        $$ = $1;
      }
    | expresion_or_logico OR expresion_and_logico {
        // Resultado de operador lógico es int
        TipoDeDato tipo_int = generar_tipo_de_dato(TIPO_INT, 0, 0, 0, 0, 0, 0, 0);
        $$ = generar_info_general("", tipo_int, 0, NULL, @2.first_line, @2.first_column);
      }
    ;

expresion_and_logico
    : expresion_igualdad {
        $$ = $1;
      }
    | expresion_and_logico AND expresion_igualdad {
        // Resultado de operador lógico es int
        TipoDeDato tipo_int = generar_tipo_de_dato(TIPO_INT, 0, 0, 0, 0, 0, 0, 0);
        $$ = generar_info_general("", tipo_int, 0, NULL, @2.first_line, @2.first_column);
      }
    ;

expresion_igualdad
    : expresion_relacional {
        $$ = $1;
      }
    | expresion_igualdad EQ expresion_relacional {
        // Resultado de operador de igualdad es int
        TipoDeDato tipo_int = generar_tipo_de_dato(TIPO_INT, 0, 0, 0, 0, 0, 0, 0);
        $$ = generar_info_general("", tipo_int, 0, NULL, @2.first_line, @2.first_column);
      }
    | expresion_igualdad NE expresion_relacional {
        TipoDeDato tipo_int = generar_tipo_de_dato(TIPO_INT, 0, 0, 0, 0, 0, 0, 0);
        $$ = generar_info_general("", tipo_int, 0, NULL, @2.first_line, @2.first_column);
      }
    ;

expresion_relacional
    : expresion_aditiva {
        $$ = $1;
      }
    | expresion_relacional '<' expresion_aditiva {
        TipoDeDato tipo_int = generar_tipo_de_dato(TIPO_INT, 0, 0, 0, 0, 0, 0, 0);
        $$ = generar_info_general("", tipo_int, 0, NULL, @2.first_line, @2.first_column);
      }
    | expresion_relacional '>' expresion_aditiva {
        TipoDeDato tipo_int = generar_tipo_de_dato(TIPO_INT, 0, 0, 0, 0, 0, 0, 0);
        $$ = generar_info_general("", tipo_int, 0, NULL, @2.first_line, @2.first_column);
      }
    | expresion_relacional LE expresion_aditiva {
        TipoDeDato tipo_int = generar_tipo_de_dato(TIPO_INT, 0, 0, 0, 0, 0, 0, 0);
        $$ = generar_info_general("", tipo_int, 0, NULL, @2.first_line, @2.first_column);
      }
    | expresion_relacional GE expresion_aditiva {
        TipoDeDato tipo_int = generar_tipo_de_dato(TIPO_INT, 0, 0, 0, 0, 0, 0, 0);
        $$ = generar_info_general("", tipo_int, 0, NULL, @2.first_line, @2.first_column);
      }
    ;

expresion_aditiva
    : expresion_multiplicativa {
        $$ = $1;
      }
    | expresion_aditiva '+' expresion_multiplicativa {
        // Simplificado: propagar tipo del operando izquierdo
        $$ = $1;
      }
    | expresion_aditiva '-' expresion_multiplicativa {
        $$ = $1;
      }
    ;

expresion_multiplicativa
    : expresion_unaria {
        $$ = $1;
      }
    | expresion_multiplicativa '*' expresion_unaria {
        /* Validar operación de multiplicación (tipos aritméticos) */
        if ($1 && $3) {
            validar_operacion_multiplicacion($1, $3);
        }
        $$ = $1; // El tipo resultante se propaga (simplificado)
      }
    | expresion_multiplicativa '/' expresion_unaria {
        $$ = $1;
      }
    | expresion_multiplicativa '%' expresion_unaria {
        $$ = $1;
      }
    ;

expresion_unaria
    : expresion_postfijo {
        $$ = $1;
      }
    | INC expresion_unaria {
        $$ = $2;
      }
    | DEC expresion_unaria {
        $$ = $2;
      }
    | '+' expresion_unaria {
        $$ = $2;
      }
    | '-' expresion_unaria {
        $$ = $2;
      }
    | '!' expresion_unaria {
        TipoDeDato tipo_int = generar_tipo_de_dato(TIPO_INT, 0, 0, 0, 0, 0, 0, 0);
        $$ = generar_info_general("", tipo_int, 0, NULL, @1.first_line, @1.first_column);
      }
    | '&' expresion_unaria {
        // Operador dirección: resultado es puntero al tipo del operando
        $$ = $2;
        if ($$) $$->tipo.esPuntero = 1;
      }
    | '*' expresion_unaria {
        // Operador indirección: resultado pierde un nivel de puntero
        $$ = $2;
        if ($$ && $$->tipo.esPuntero) $$->tipo.esPuntero = 0;
      }
    | SIZEOF expresion_unaria {
        TipoDeDato tipo_int = generar_tipo_de_dato(TIPO_INT, 0, 0, 0, 0, 0, 0, 0);
        $$ = generar_info_general("", tipo_int, 0, NULL, @1.first_line, @1.first_column);
      }
    ;

expresion_postfijo
    : expresion_primaria {
        $$ = $1;
      }
    | expresion_postfijo '[' expresion ']' {
        $$ = $1;
      }
    | expresion_postfijo '(' lista_argumentos_opt ')' {
        /* Validar invocación de función */
        if ($1 && $1->nombre) {
            // Crear un Info_General temporal con los argumentos para validación
            Info_General *func_invocada = duplicar_info_general($1);
            func_invocada->lista_parametros = $3; // Asignar lista de argumentos
            func_invocada->linea = @1.first_line;
            func_invocada->columna = @1.first_column;
            
            validar_invocacion_funcion(func_invocada);
            
            // Liberar solo la estructura temporal (los argumentos ya se validan)
            func_invocada->lista_parametros = NULL; // Evitar doble liberación
            destruir_generico(func_invocada);
        }
        
        // Limpiar lista de argumentos
        if ($3) destruir_lista($3);
        
        $$ = $1;
      }
    | expresion_postfijo INC {
        $$ = $1;
      }
    | expresion_postfijo DEC {
        $$ = $1;
      }
    ;

lista_argumentos_opt
    : lista_argumentos {
        $$ = $1;
      }
    | /* vacío */ {
        $$ = crear_lista(destruir_generico);
      }
    ;

lista_argumentos
    : expresion_asignacion {
        $$ = crear_lista(destruir_generico);
        if ($1) agregar_a_lista($$, $1);
      }
    | lista_argumentos ',' expresion_asignacion {
        $$ = $1;
        if ($3) agregar_a_lista($$, $3);
      }
    ;

expresion_primaria
    : IDENTIFICADOR {
        /* Buscar el identificador en la TS y si es función, hacer decay a puntero a función */
        TipoDeDato tmp_tipo = generar_tipo_de_dato(TIPO_INT, 0, 0, 0, 0, 0, 0, 0);
        Info_General *tmp = generar_info_general($1, tmp_tipo, 0, NULL, @1.first_line, @1.first_column);

        Info_General *simbolo = buscar_variable(tmp);
        if (!simbolo) simbolo = buscar_funcion(tmp);

        if (simbolo) {
            $$ = duplicar_info_general(simbolo);
            $$->linea = @1.first_line;
            $$->columna = @1.first_column;

            /* decay: nombre de función usado como valor -> puntero a función */
            if ($$->lista_parametros) {
                $$->tipo.esPuntero = 1;
            }
            destruir_generico(tmp);
        } else {
            $$ = tmp;
        }
        free($1);
      }
    | CTE_ENTERA {
        TipoDeDato tipo_int = generar_tipo_de_dato(TIPO_INT, 0, 0, 0, 0, 0, 0, 0);
        $$ = generar_info_general("", tipo_int, 0, NULL, @1.first_line, @1.first_column);
      }
    | CTE_REAL {
        TipoDeDato tipo_double = generar_tipo_de_dato(TIPO_DOUBLE, 0, 0, 0, 0, 0, 0, 0);
        $$ = generar_info_general("", tipo_double, 0, NULL, @1.first_line, @1.first_column);
      }
    | CTE_CARACTER {
        TipoDeDato tipo_char = generar_tipo_de_dato(TIPO_CHAR, 0, 0, 0, 0, 0, 0, 0);
        $$ = generar_info_general("", tipo_char, 0, NULL, @1.first_line, @1.first_column);
        free($1);
      }
    | LITERAL_CADENA {
        TipoDeDato tipo_char_ptr = generar_tipo_de_dato(TIPO_CHAR, 0, 0, 1, 0, 0, 0, 0);
        $$ = generar_info_general("", tipo_char_ptr, 0, NULL, @1.first_line, @1.first_column);
        free($1);
      }
    | '(' expresion ')' {
        $$ = $2;
      }
    ;

%%

void yyerror(const char *s) {
    char mensaje[256];

    /* Si es mensaje tipo Bison verbose, intentar extraer el token inesperado
       y registrar un mensaje mÃ¡s compacto ("\"TOKEN\": linea N"). */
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
    fprintf(stderr, "Error sintÃ¡ctico en lÃ­nea %d, columna %d: %s\n",
            yylloc.first_line, yylloc.first_column, mensaje);
}