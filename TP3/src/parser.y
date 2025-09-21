%{
#include "../headers/parser.h"
#include "../headers/gestion_colas.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Variables globales externas
extern Cola *variables;
extern Cola *funciones;
extern Cola *sentencias;
extern Cola *sintacticas_no_reconocidas;
extern Cola *cadenas_no_reconocidas;

static char *tipo_actual = NULL;

extern char *yytext;
extern char *cadena_actual;

// Funciones externas
extern int yylex(void);
void yyerror(const char* msg);
%}

%error-verbose
%locations

%union {
    char* literal_cadena;
    int numero_entero;
    double numero_real;
    //struct ParameterList* params;
}

// Tokens para constantes y literales
%token <numero_entero> CTE_ENTERA
%token <numero_real> CTE_REAL
%token <literal_cadena> CTE_CARACTER LITERAL_CADENA IDENTIFICADOR

// Palabras reservadas - tipos
%token INT DOUBLE CHAR FLOAT VOID
%token SIGNED UNSIGNED SHORT LONG
%token CONST VOLATILE
%token STRUCT UNION ENUM TYPEDEF
%token AUTO REGISTER STATIC EXTERN

// Palabras reservadas - control
%token IF ELSE SWITCH CASE DEFAULT
%token WHILE DO FOR
%token GOTO CONTINUE BREAK RETURN
%token SIZEOF

// Operadores
%token INC DEC EQ NE LE GE AND OR
%token ADD_ASSIGN SUB_ASSIGN MUL_ASSIGN DIV_ASSIGN

%token ENTER

// Precedencias (de menor a mayor)
%right '=' ADD_ASSIGN SUB_ASSIGN MUL_ASSIGN DIV_ASSIGN
%left OR
%left AND
%left EQ NE
%left '<' '>' LE GE
%left '+' '-'
%left '*' '/' '%'
%right UMINUS '!' '~'
%right INC DEC
%left '(' ')' '[' ']'

// Tipos no terminales
%type <literal_cadena> tipo_especificador especificador_tipo
%type <literal_cadena> listaParametros parametro
%type <literal_cadena> declarador_id

%type <literal_cadena> error

%start programa

%%

programa
    : /* vacío */
    | programa declaracion_externa
    ;
    
    
declaracion_externa
    : definicion_funcion
    | declaracion
    | error ';' {
      encolar_sintactica_no_reconocida(cadena_actual ? strdup(cadena_actual) : strdup(""), @1.first_line);
      if (cadena_actual) { free(cadena_actual); cadena_actual = NULL; }
      yyerrok;
    }
    | error '\n' {
      encolar_sintactica_no_reconocida(cadena_actual ? strdup(cadena_actual) : strdup(""), @1.first_line);
      if (cadena_actual) { free(cadena_actual); cadena_actual = NULL; }
      yyerrok;
    }

/* === DEFINICIONES DE FUNCIONES === */
definicion_funcion
    : tipo_especificador IDENTIFICADOR '(' listaParametros ')' sentencia_compuesta {
        encolar_funcion($2, "definicion", $4, $1, @2.first_line);
        free($1);
        free($2);
    }
    | tipo_especificador IDENTIFICADOR '(' VOID ')' sentencia_compuesta {
        encolar_funcion($2, "definicion", NULL, $1, @2.first_line);
        free($1);
        free($2);
    }
    | tipo_especificador IDENTIFICADOR '(' ')' sentencia_compuesta {
        encolar_funcion($2, "definicion", NULL, $1, @2.first_line);
        free($1);
        free($2);
    }
    ;

/* === DECLARACIONES === */
declaracion
    : declaracion_variables
    | declaracion_funcion
    ;

declaracion_variables
    : tipo_especificador lista_declaradores ';' {
        free($1);
        if (tipo_actual) { free(tipo_actual); tipo_actual = NULL; }
      }
    ;

declaracion_funcion
    : tipo_especificador IDENTIFICADOR '(' listaParametros ')' ';' {
        encolar_funcion($2, "declaracion", $4, $1, @2.first_line);
        free($1);
        free($2);
    }
    | tipo_especificador IDENTIFICADOR '(' VOID ')' ';' {
        encolar_funcion($2, "declaracion", NULL, $1, @2.first_line);
        free($1);
        free($2);
    }
    | tipo_especificador IDENTIFICADOR '(' ')' ';' {
        encolar_funcion($2, "declaracion", NULL, $1, @2.first_line);
        free($1);
        free($2);
    }
    ;

especificador_tipo
    : VOID   { $$ = strdup("void");   }
    | CHAR   { $$ = strdup("char");   }
    | SHORT  { $$ = strdup("short");  }
    | INT    { $$ = strdup("int");    }
    | LONG   { $$ = strdup("long");   }
    | FLOAT  { $$ = strdup("float");  }
    | DOUBLE { $$ = strdup("double"); }
    ;

tipo_especificador
    : especificador_tipo {
        tipo_actual = strdup($1);
        $$ = $1;
      }
    | UNSIGNED especificador_tipo {
        $$ = malloc(strlen("unsigned ") + strlen($2) + 1);
        strcpy($$, "unsigned "); strcat($$, $2);
        tipo_actual = strdup($$);
        free($2);
      }
    | SIGNED especificador_tipo {
        $$ = malloc(strlen("signed ") + strlen($2) + 1);
        strcpy($$, "signed "); strcat($$, $2);
        tipo_actual = strdup($$);
        free($2);
      }
    | UNSIGNED {
        $$ = strdup("unsigned int");
        tipo_actual = strdup($$);
      }
    ;

lista_declaradores
    : declarador_var
    | lista_declaradores ',' declarador_var
    ;

declarador_var
    : IDENTIFICADOR {
        if (tipo_actual) encolar_variable(strdup($1), strdup(tipo_actual), @1.first_line);
        free($1);
      }
    | IDENTIFICADOR '=' CTE_ENTERA {
        if (tipo_actual) encolar_variable(strdup($1), strdup(tipo_actual), @1.first_line);
        free($1);
      }
    | IDENTIFICADOR '=' CTE_REAL {
        if (tipo_actual) encolar_variable(strdup($1), strdup(tipo_actual), @1.first_line);
        free($1);
      }
    | IDENTIFICADOR '=' IDENTIFICADOR {
        if (tipo_actual) encolar_variable(strdup($1), strdup(tipo_actual), @1.first_line);
        free($1);
        free($3);
      }
    ;

declarador_id
    : IDENTIFICADOR           { $$ = $1; }
    | IDENTIFICADOR '=' CTE_ENTERA { $$ = $1; }
    | IDENTIFICADOR '=' CTE_REAL { $$ = $1; }
    | IDENTIFICADOR '=' IDENTIFICADOR { $$ = $1; free($3); }
    ;

parametro
    : tipo_especificador declarador_id {
        size_t n = strlen($1) + 1 + strlen($2) + 1; 
        $$ = (char*)malloc(n);
        snprintf($$, n, "%s %s", $1, $2);
        free($1);
        free($2);
      }
    ;

listaParametros
    : parametro                         { $$ = $1; }
    | listaParametros ',' parametro     {
        size_t n = strlen($1) + 2 + strlen($3) + 1; 
        $$ = (char*)malloc(n);
        snprintf($$, n, "%s, %s", $1, $3);
        free($1);
        free($3);
      }
    ;


/* === SENTENCIAS === */
sentencia
    : sentencia_expresion
    | sentencia_compuesta
    | sentencia_seleccion
    | sentencia_iteracion
    | sentencia_etiquetada
    | sentencia_salto
    | declaracion
    | error ';' {
          encolar_sintactica_no_reconocida(cadena_actual ? strdup(cadena_actual) : strdup(""), @1.first_line);
          if (cadena_actual) { free(cadena_actual); cadena_actual = NULL; }
          yyerrok;
      }
    ;

sentencia_expresion
    : ';'
    | expresion ';'
    ;

sentencia_compuesta
    : '{' '}'
    | '{' lista_sentencias '}'
    ;

lista_sentencias
    : sentencia
    | lista_sentencias sentencia
    ;

sentencia_seleccion
    : IF '(' expresion ')' sentencia {
        encolar_sentencia("if", @1.first_line, @1.first_column);
    }
    | IF '(' expresion ')' sentencia ELSE sentencia {
        encolar_sentencia("if/else", @1.first_line, @1.first_column);
    }
    | SWITCH '(' expresion ')' sentencia {
        encolar_sentencia("switch", @1.first_line, @1.first_column);
    }
    ;

sentencia_iteracion
    : WHILE '(' expresion ')' sentencia {
        encolar_sentencia("while", @1.first_line, @1.first_column);
    }
    | DO sentencia WHILE '(' expresion ')' ';' {
        encolar_sentencia("do/while", @1.first_line, @1.first_column);
    }
    | FOR '(' expresion_opt ';' expresion_opt ';' expresion_opt ')' sentencia {
        encolar_sentencia("for", @1.first_line, @1.first_column);
    }
    ;

sentencia_etiquetada
    : CASE expresion ':' {
        encolar_sentencia("case", @1.first_line, @1.first_column);
    }
    | DEFAULT ':' {
        encolar_sentencia("default", @1.first_line, @1.first_column);
    }
    | IDENTIFICADOR ':' sentencia {
        free($1);
    }
    ;

sentencia_salto
    : GOTO IDENTIFICADOR ';' {
        free($2);
    }
    | CONTINUE ';' {
        encolar_sentencia("continue", @1.first_line, @1.first_column);
    }
    | BREAK ';' {
        encolar_sentencia("break", @1.first_line, @1.first_column);
    }
    | RETURN ';' {
        encolar_sentencia("return", @1.first_line, @1.first_column);
    }
    | RETURN expresion ';' {
        encolar_sentencia("return", @1.first_line, @1.first_column);
    }
    ;

expresion_opt
    : /* vacío */
    | expresion
    ;

/* === EXPRESIONES === */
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
    | '+' expresion_unaria %prec UMINUS
    | '-' expresion_unaria %prec UMINUS
    | '!' expresion_unaria
    | '~' expresion_unaria
    | '*' expresion_unaria
    | '&' expresion_unaria
    | SIZEOF expresion_unaria
    | SIZEOF '(' tipo_especificador ')'
    ;

expresion_postfijo
    : expresion_primaria
    | expresion_postfijo '[' expresion ']'
    | expresion_postfijo '(' ')'
    | expresion_postfijo '(' lista_argumentos ')'
    | expresion_postfijo INC
    | expresion_postfijo DEC
    ;

lista_argumentos
    : expresion_asignacion
    | lista_argumentos ',' expresion_asignacion
    ;

expresion_primaria
    : IDENTIFICADOR { free($1); }
    | CTE_ENTERA
    | CTE_REAL
    | CTE_CARACTER { free($1); }
    | LITERAL_CADENA { free($1); }
    | '(' expresion ')'
    ;

%%

void yyerror(const char* msg) {
    // No imprimir errores para permitir que el análisis continúe
    // Los errores se manejan a través de las reglas de recuperación
}
