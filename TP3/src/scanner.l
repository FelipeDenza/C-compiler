/* Inicio de la sección de definiciones. Aquí: */
    /* 1. Cualquier texto sangrado o encerrado entre '%{' y '%}' (estos últimos dos sin sangrar en líneas ocupadas únicamente por ellos) se copia íntegramente al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */
        /* De esas formas podemos poner declaraciones y definiciones de C y directivas del preprocesador */
    /* 2. Los comentarios (sólo hay de múltiples líneas) sin sangría también se copian tal cual al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */

%{

#include "../headers/general.h"

/* Es indispensable que incluyamos el archivo de cabecera con las definiciones de YACC (*.tab.h) que se genera a partir del archivo fuente de YACC (*.y) */
#include "parser.tab.h"
#include "../headers/gestion_colas.h"
#include <stdio.h>
#include <string.h>

#define INICIO_CONTEO_LINEA 1
#define INICIO_CONTEO_COLUMNA 1
int linea_actual = INICIO_CONTEO_LINEA, columna_actual = INICIO_CONTEO_COLUMNA;

char *primerNoReconocido = NULL;
int columna_token_no_reconocido = 0;

char *cadena_actual = NULL;

void concatenar_regla_actual(const char *str){
    const char *frag = (str && *str) ? str : yytext;

    if (cadena_actual == NULL) {
        cadena_actual = strdup(frag);
    } else {
        size_t n = strlen(cadena_actual) + strlen(frag) + 1;
        char *nueva_cadena = (char *)malloc(n);
        strcpy(nueva_cadena, cadena_actual);
        strcat(nueva_cadena, frag);
        free(cadena_actual);
        cadena_actual = nueva_cadena;
    }
}

// Funciones inline para manejar tokens
static inline void actualizar_ubicacion() {
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
}

static inline int token_simple(int token) {
    actualizar_ubicacion();
    concatenar_regla_actual(NULL);
    return token;
}

static inline int token_entero(int token, int valor) {
    actualizar_ubicacion();
    yylval.numero_entero = valor;
    concatenar_regla_actual(NULL);
    return token;
}

static inline int token_real(int token, double valor) {
    actualizar_ubicacion();
    yylval.numero_real = valor;
    concatenar_regla_actual(NULL);
    return token;
}

static inline int token_cadena(int token) {
    actualizar_ubicacion();
    yylval.literal_cadena = strdup(yytext);
    concatenar_regla_actual(NULL);
    return token;
}

%}

    /* La siguiente línea define explícitamente a yytext como un puntero a un caracter ( char* yytext; ). Ésta es la opción por defecto si no se pone nada. */
%pointer
    /* Con la siguiente opción la función de análisis int yylex(void); se comporta como si en la sección de usuario existiera la función int yywrap(void) return 1; la cual devuelve verdadero (no-cero), haciendo que una vez que la función de análisis int yylex(void) reciba una indicación de EOF desde YY_INPUT, asuma que no hay nada más para analizar de yyin y finalice (haciendo un return 0;) */
%option noyywrap

    /* Condiciones de arranque inclusivas */
/* %s */
    /* Condiciones de arranque exclusivas */
%x tokenNoReconocido

    /* Declaraciones con cada nombre y su definición; se utilizan para simplificar las reglas */

digito [0-9]
digitoNoCero [1-9]
digitoOctal [0-7]
digitoHexa [0-9a-fA-F]
noDigito [_a-zA-Z]
equis [xX]
constanteCaracter '(\\.|[^\\'])'
operadoresPuntuadores [+\-*/%=&|^~!<>?:;,.\(\)\{\}\[\]]
literalCadena \"([^\"\\\n]|\\.)*\"
identificador {noDigito}({noDigito}|{digito})*

/* Fin de la sección de definiciones */

/* Inicio de la sección de reglas. Aquí: */
    /* 1. Cualquier texto sangrado o encerrado entre '%{' y '%}' (estos últimos dos sin sangrar en líneas ocupadas únicamente por ellos) se copia íntegramente al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */
        /* Esto podría utilizarse para declarar variables que son locales a la rutina de análisis léxico y (después de las declaraciones) al código que debe ejecutarse siempre que se entra a la rutina de análisis léxico */
    /* 2. NO pueden hacerse comentarios sin sangría, ya que estos no se copian literalmente al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */

%%
    
    /* === PALABRAS RESERVADAS: Especificadores de clase de almacenamiento === */
"auto"                          { return token_simple(AUTO); }
"register"                      { return token_simple(REGISTER); }
"static"                        { return token_simple(STATIC); }
"extern"                        { return token_simple(EXTERN); }
"typedef"                       { return token_simple(TYPEDEF); }

    /* === PALABRAS RESERVADAS: Especificadores de tipo === */
"void"                          { return token_simple(VOID); }
"char"                          { return token_simple(CHAR); }
"short"                         { return token_simple(SHORT); }
"int"                           { return token_simple(INT); }
"long"                          { return token_simple(LONG); }
"float"                         { return token_simple(FLOAT); }
"double"                        { return token_simple(DOUBLE); }
"signed"                        { return token_simple(SIGNED); }
"unsigned"                      { return token_simple(UNSIGNED); }

    /* === PALABRAS RESERVADAS: Calificadores de tipo === */
"const"                         { return token_simple(CONST); }
"volatile"                      { return token_simple(VOLATILE); }

    /* === PALABRAS RESERVADAS: Struct o Union === */
"struct"                        { return token_simple(STRUCT); }
"union"                         { return token_simple(UNION); }

    /* === PALABRAS RESERVADAS: Enumeración === */
"enum"                          { return token_simple(ENUM); }

    /* === PALABRAS RESERVADAS: Etiqueta === */
"case"                          { return token_simple(CASE); }
"default"                       { return token_simple(DEFAULT); }

    /* === PALABRAS RESERVADAS: Selección === */
"if"                            { return token_simple(IF); }
"else"                          { return token_simple(ELSE); }
"switch"                        { return token_simple(SWITCH); }

    /* === PALABRAS RESERVADAS: Iteración === */
"while"                         { return token_simple(WHILE); }
"do"                            { return token_simple(DO); }
"for"                           { return token_simple(FOR); }

    /* === PALABRAS RESERVADAS: Salto === */
"goto"                          { return token_simple(GOTO); }
"continue"                      { return token_simple(CONTINUE); }
"break"                         { return token_simple(BREAK); }
"return"                        { return token_simple(RETURN); }

    /* === PALABRAS RESERVADAS: Unario === */
"sizeof"                        { return token_simple(SIZEOF); }

    /* === CARACTERES DE OPERADORES Y PUNTUACIÓN === */
"++"                            { return token_simple(INC); }
"--"                            { return token_simple(DEC); }
"=="                            { return token_simple(EQ); }
"!="                            { return token_simple(NE); }
"<="                            { return token_simple(LE); }
">="                            { return token_simple(GE); }
"&&"                            { return token_simple(AND); }
"||"                            { return token_simple(OR); }
"+="                            { return token_simple(ADD_ASSIGN); }
"-="                            { return token_simple(SUB_ASSIGN); }
"*="                            { return token_simple(MUL_ASSIGN); }
"/="                            { return token_simple(DIV_ASSIGN); }

    /* === OPERADORES SIMPLES === */
{operadoresPuntuadores}         { return token_simple(yytext[0]); }

    /* === CONSTANTES CARACTER === */
{constanteCaracter}             { return token_cadena(CTE_CARACTER); }

    /* === LITERALES CADENA === */
{literalCadena}                 { return token_cadena(LITERAL_CADENA); }

    /* === IDENTIFICADORES === */
{identificador}                 { return token_cadena(IDENTIFICADOR); }

    /* === CONSTANTES ENTERAS DECIMALES === */
0{equis}{digitoHexa}+           { return token_entero(CTE_ENTERA, strtol(yytext, NULL, 16)); }
0{digitoOctal}+                 { return token_entero(CTE_ENTERA, strtol(yytext, NULL, 8)); }
{digitoNoCero}{digito}*         { return token_entero(CTE_ENTERA, atoi(yytext)); }
0                               { return token_entero(CTE_ENTERA, 0); }

    /* === CONSTANTES REALES === */
{digito}+\.{digito}+            { return token_real(CTE_REAL, atof(yytext)); }

    /* === ESPACIOS EN BLANCO === */
[ \t]+                          { if (cadena_actual) {for(int i = 0; i < yyleng; i++) { concatenar_regla_actual(" "); } } columna_actual += yyleng; }
\r?\n                           { linea_actual += yyleng; columna_actual = INICIO_CONTEO_COLUMNA; if (cadena_actual) { free(cadena_actual); cadena_actual = NULL; } } 

    /* === LISTADO DE CADENAS NO RECONOCIDAS === */
[^ \t\n] {
    if (primerNoReconocido) {
        free(primerNoReconocido);
    }
    primerNoReconocido = strdup(yytext);
    columna_token_no_reconocido = columna_actual;
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    BEGIN(tokenNoReconocido);
}

<tokenNoReconocido>{
    [ \t] {
        encolar_cadena_no_reconocida(primerNoReconocido ? primerNoReconocido : strdup(""), yylloc.first_line, columna_token_no_reconocido);
        primerNoReconocido = NULL;      
        BEGIN(INITIAL);
        yyless(0);                   
    }

    \r?\n {
        encolar_cadena_no_reconocida(primerNoReconocido ? primerNoReconocido : strdup(""), yylloc.first_line, columna_token_no_reconocido);
        primerNoReconocido = NULL;
        BEGIN(INITIAL);
        yyless(0);                      
    }

    [^ \t\n]+ {
        size_t tamanio_pnr = primerNoReconocido ? strlen(primerNoReconocido) : 0;
        char *buffer = (char*)malloc(tamanio_pnr + yyleng + 1);
        if (tamanio_pnr) { memcpy(buffer, primerNoReconocido, tamanio_pnr); free(primerNoReconocido); }
        memcpy(buffer + tamanio_pnr, yytext, yyleng);
        buffer[tamanio_pnr + yyleng] = '\0';
        primerNoReconocido = buffer;
        columna_actual += yyleng;
    }

    <<EOF>> {
        if (primerNoReconocido) {
            encolar_cadena_no_reconocida(primerNoReconocido, yylloc.first_line, columna_token_no_reconocido);
            primerNoReconocido = NULL;
        }
        BEGIN(INITIAL);
        return 0;
    }
}

%%
/* Fin de la sección de reglas */ 

/* Inicio de la sección de código de usuario, la cual: */
    /* 1. Se utiliza para rutinas de complemento que llaman al analizador léxico o son llamadas por este; la presencia de esta sección es opcional */
    /* 2. Toda esta sección simplemente se copia íntegramente al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */

/* === FUNCIONES DE USUARIO === */

/* Fin de la sección de código de usuario */