/* Calculadora de notación polaca inversa */

/* Inicio de la seccion de prólogo (declaraciones y definiciones de C y directivas del preprocesador) */
%{
#include <stdio.h>
#include <math.h>

#include "general.h"

	/* Declaración de la funcion yylex del analizador léxico, necesaria para que la funcion yyparse del analizador sintáctico pueda invocarla cada vez que solicite un nuevo token */
extern int yylex(void);
	/* Declaracion de la función yyerror para reportar errores, necesaria para que la función yyparse del analizador sintáctico pueda invocarla para reportar un error */
void yyerror(const char*);
%}
/* Fin de la sección de prólogo (declaraciones y definiciones de C y directivas del preprocesador) */

/* Inicio de la sección de declaraciones de Bison */

	/* Para requerir una versión mínima de Bison para procesar la gramática */
/* %require "2.4.1" */

	/* Para requirle a Bison que describa más detalladamente los mensajes de error al invocar a yyerror */
%error-verbose
	/* Nota: esta directiva (escrita de esta manera) quedó obsoleta a partir de Bison v3.0, siendo reemplazada por la directiva: %define parse.error verbose */

	/* Para activar el seguimiento de las ubicaciones de los tokens (número de linea, número de columna) */
%locations

	/* Para especificar la colección completa de posibles tipos de datos para los valores semánticos */
%union {
        char* litera_cadena;
        int numero_entero;
	unsigned long unsigned_long_type;
        struct yylval_struct{
          int tipo; -- 1 ENTERO, 2 REAL
          int valor_entero;
          float valor_real;
        } structTipo;
}

        /* */
%token <unsigned_long_type> NUM
%token <unsigned_long_type> NUMERO_REAL
%token <unsigned_long_type> NUMERO_ENTERO
%token <litera_cadena> IDENTIFICADOR
%token <litera_cadena> LITERAL_CADENA 


%left OR
%left AND
%nonassoc '<' '>' LE GE EQ NEQ
%left '+' '-'
%left '*' '/'
%right '^'
%right UMINUS
%right '=' ADD_ASSIGN SUB_ASSIGN MUL_ASSIGN DIV_ASSIGN
%right INCR DECR

	/* */
%type <unsigned_long_type> exp

	/* Para especificar el no-terminal de inicio de la gramática (el axioma). Si esto se omitiera, se asumiría que es el no-terminal de la primera regla */
%start input



/* Fin de la sección de declaraciones de Bison */



/* Inicio de la sección de reglas gramaticales */
%%

input
        : /* intencionalmente se deja el resto de esta línea vacía: es la producción nula */
        | input line
        ;

line
        : '\n'
        | exp '\n'  { printf ("El resultado de la expresion es: %lu\n", $1); YYACCEPT; } /* la macro 'YYACEPT;' produce que la función yyparse() retorne inmediatamente con valor 0 */
        ;

--Separar en varios exp?

--Ver si usamos validaciones o hacemos difentes exp por enteros/reales

exp
        : NUM             { $$ = $1; }
        | NUMERO_ENTERO   {$<structTipo>$.tipo=$<structTipo>1.tipo; $<structTipo>$.valor_entero=$<structTipo>1.valor_entero;}
        | NUMERO_REAL     {$<structTipo>$.tipo=$<structTipo>1.tipo; $<structTipo>$.valor_real=$<structTipo>1.valor_real;}       	
        | IDENTIFICADOR   { } --implementar
        | LITERAL_CADENA  { } --implementar
        | exp '+' exp
                {
                if ($<structTipo>1.tipo == $<structTipo>3.tipo) { 
                        if ($<structTipo>1.tipo == 1) {
                        $<structTipo>$.valor_entero = $<structTipo>1.valor_entero + $<structTipo>3.valor_entero;
                        } else {
                        $<structTipo>$.valor_real = $<structTipo>1.valor_real + $<structTipo>3.valor_real;
                        }
                } else {
                        printf("Los operandos son de distinto tipo \n");
                }
                }
        | exp '-' exp
           {
                if($<structTipo>1.tipo == $<structTipo>3.tipo) {
                        if($<structTipo>1.tipo == 1) {
                        $<structTipo>$.valor_entero = $<structTipo>1.valor_entero + $<structTipo>3.valor_entero;
                        } else {
                        $<structTipo>$.valor_real = $<structTipo>1.valor_real + $<structTipo>3.valor_real;
                }
                } else {
                printf("Los operandos son de distinto tipo \n");
                }
          }
        | exp '*' exp
          {
                if($<structTipo>1.tipo == $<structTipo>3.tipo) { 
                        if($<structTipo>1.tipo == 1) {
                        $<structTipo>$.valor_entero = $<structTipo>1.valor_entero + $<structTipo>3.valor_entero;
                } else {
                    $<structTipo>$.valor_real = $<structTipo>1.valor_real + $<structTipo>3.valor_real;
                }
                } else {
                printf("Los operandos son de distinto tipo \n");
                }
        }
        | exp exp '/'     { $$ = $1 / $2; }
        | exp exp '^'     { $$ = pow($1, $2); }
        | VAR '='  exp    { $$ = $3; $1->value.var = $3; }
        | VAR '+=' exp    { $1->value.var += $3; $$ = $1->value.var; }
        | VAR '-=' exp    { $1->value.var -= $3; $$ = $1->value.var; }
        | VAR '*=' exp    { $1->value.var *= $3; $$ = $1->value.var; }
        | VAR '/=' exp    { $1->value.var /= $3; $$ = $1->value.var; }
        | '++' VAR        {$2->value.var +=1; $$ = $2->value.var; }
        | '--' VAR        {$2->value.var -=1; $$ = $2->value.var; }
        | VAR '++'        { $$ = $2->value.var; $2->value.var +=1;}
        | VAR '--'        { $$ = $2->value.var; $2->value.var -=1;} 
        | exp '<'  exp    { $$ = ($1 < $3) ? 1 : 0; }
        | exp '>'  exp    { $$ = ($1 > $3) ? 1 : 0; }
        | exp '<=' exp    { $$ = ($1 <= $3) ? 1 : 0;}
        | exp '>=' exp    { $$ = ($1 >= $3) ? 1 : 0;}
        | exp '==' exp    { $$ = ($1 == $3) ? 1 : 0;}
        | exp AND exp     { $$ = ($1 && $3) ? 1 : 0; }
        | exp OR exp      { $$ = ($1 || $3) ? 1 : 0; }
        ;





%%
/* Fin de la sección de reglas gramaticales */

/* Inicio de la sección de epílogo (código de usuario) */

int main(int argc, char *argv[]) {
        inicializarUbicacion();

        #if YYDEBUG
                yydebug = 1;
        #endif

        while(1) {
                printf("Ingrese una expresion aritmetica en notacion polaca inversa para resolver:\n");
                printf("(La funcion yyparse ha retornado con valor: %d)\n\n", yyparse());
                /* Valor | Significado */
                /*   0   | Análisis sintáctico exitoso (debido a un fin de entrada (EOF) indicado por el analizador léxico (yylex), ó bien a una invocación de la macro YYACCEPT) */
                /*   1   | Fallo en el análisis sintáctico (debido a un error en el análisis sintáctico del que no se pudo recuperar, ó bien a una invocación de la macro YYABORT) */
                /*   2   | Fallo en el análisis sintáctico (debido a un agotamiento de memoria) */
        }

        pausa();
        return 0;
}

	/* Definición de la funcion yyerror para reportar errores, necesaria para que la funcion yyparse del analizador sintáctico pueda invocarla para reportar un error */
void yyerror(const char* literalCadena) {
        fprintf(stderr, "Bison: %d:%d: %s\n", yylloc.first_line, yylloc.first_column, literalCadena);
}

/* Fin de la sección de epílogo (código de usuario) */