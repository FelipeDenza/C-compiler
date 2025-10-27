%{
#include <headers_esenciales.h>
#include <general.h>
#include <gestion_memoria.h>
#include <parser.tab.h>
#include <analizar.h> 
//#include "headers/parser.h"

// Actualizar ubicación
void actualizar_ubicacion();
void actualizar_columna();
%}

%option noyywrap
%option yylineno

DIGITO      [0-9]
LETRA       [a-zA-Z_]
HEXDIGITO   [0-9a-fA-F]
OCTDIGITO   [0-7]

/* Patrones para números */
DECIMAL     {DIGITO}+
OCTAL       0{OCTDIGITO}+
HEX         0[xX]{HEXDIGITO}+
REAL        {DIGITO}+\.{DIGITO}*([eE][+-]?{DIGITO}+)?

/* Identificadores */
ID          {LETRA}({LETRA}|{DIGITO})*

/* Espacios y comentarios */
ESPACIOS    [ \t\r]+
SALTO       \n

%%

    /* ===== PALABRAS RESERVADAS - TIPOS ===== */
"void"      { actualizar_columna(); return VOID; }
"char"      { actualizar_columna(); return CHAR; }
"short"     { actualizar_columna(); return SHORT; }
"int"       { actualizar_columna(); return INT; }
"long"      { actualizar_columna(); return LONG; }
"float"     { actualizar_columna(); return FLOAT; }
"double"    { actualizar_columna(); return DOUBLE; }
"signed"    { actualizar_columna(); return SIGNED; }
"unsigned"  { actualizar_columna(); return UNSIGNED; }
"const"     { actualizar_columna(); return CONST; }
"volatile"  { actualizar_columna(); return VOLATILE; }
"struct"    { actualizar_columna(); return STRUCT; }
"union"     { actualizar_columna(); return UNION; }
"enum"      { actualizar_columna(); return ENUM; }
"typedef"   { actualizar_columna(); return TYPEDEF; }

    /* ===== PALABRAS RESERVADAS - ALMACENAMIENTO ===== */
"auto"      { actualizar_columna(); return AUTO; }
"register"  { actualizar_columna(); return REGISTER; }
"static"    { actualizar_columna(); return STATIC; }
"extern"    { actualizar_columna(); return EXTERN; }

    /* ===== PALABRAS RESERVADAS - CONTROL ===== */
"if"        { actualizar_columna(); return IF; }
"else"      { actualizar_columna(); return ELSE; }
"switch"    { actualizar_columna(); return SWITCH; }
"case"      { actualizar_columna(); return CASE; }
"default"   { actualizar_columna(); return DEFAULT; }
"while"     { actualizar_columna(); return WHILE; }
"do"        { actualizar_columna(); return DO; }
"for"       { actualizar_columna(); return FOR; }
"goto"      { actualizar_columna(); return GOTO; }
"continue"  { actualizar_columna(); return CONTINUE; }
"break"     { actualizar_columna(); return BREAK; }
"return"    { actualizar_columna(); return RETURN; }
"sizeof"    { actualizar_columna(); return SIZEOF; }

    /* ===== OPERADORES COMPUESTOS ===== */
"++"        { actualizar_columna(); return INC; }
"--"        { actualizar_columna(); return DEC; }
"=="        { actualizar_columna(); return EQ; }
"!="        { actualizar_columna(); return NE; }
"<="        { actualizar_columna(); return LE; }
">="        { actualizar_columna(); return GE; }
"&&"        { actualizar_columna(); return AND; }
"||"        { actualizar_columna(); return OR; }
"+="        { actualizar_columna(); return ADD_ASSIGN; }
"-="        { actualizar_columna(); return SUB_ASSIGN; }
"*="        { actualizar_columna(); return MUL_ASSIGN; }
"/="        { actualizar_columna(); return DIV_ASSIGN; }
"%="        { actualizar_columna(); return MOD_ASSIGN; }

    /* ===== CONSTANTES NUMERICAS ===== */
{HEX}       { 
                actualizar_columna(); 
                yylval.entero = (int)strtol(yytext, NULL, 16);
                return CTE_ENTERA; 
            }
{OCTAL}     { 
                actualizar_columna(); 
                yylval.entero = (int)strtol(yytext, NULL, 8);
                return CTE_ENTERA; 
            }
{DECIMAL}   { 
                actualizar_columna(); 
                yylval.entero = atoi(yytext);
                return CTE_ENTERA; 
            }
{REAL}      { 
                actualizar_columna(); 
                yylval.real = atof(yytext);
                return CTE_REAL; 
            }

    /* ===== CARACTERES Y CADENAS ===== */
'(\\.|[^\\'])' { 
                actualizar_columna(); 
                yylval.cadena = strdup(yytext);
                return CTE_CARACTER; 
            }
\"(\\.|[^\\"])*\" { 
                actualizar_columna(); 
                yylval.cadena = strdup(yytext);
                return LITERAL_CADENA; 
            }

    /* ===== IDENTIFICADORES ===== */
{ID}        { 
                actualizar_columna(); 
                yylval.cadena = strdup(yytext);
                return IDENTIFICADOR; 
            }

    /* ===== ESPACIOS Y SALTOS DE LINEA ===== */
{ESPACIOS}  { actualizar_columna(); }
{SALTO}     { 
                /* avanzar línea y resetear columnas: mantener first_* coherentes */
                yylloc.last_line++;
                yylloc.last_column = 1;
                yylloc.first_line = yylloc.last_line;
                yylloc.first_column = 1;
            }

    /* ===== OPERADORES Y PUNTUACION ===== */
"{"         { actualizar_columna(); return '{'; }
"}"         { actualizar_columna(); return '}'; }
"("         { actualizar_columna(); return '('; }
")"         { actualizar_columna(); return ')'; }
"["         { actualizar_columna(); return '['; }
"]"         { actualizar_columna(); return ']'; }
";"         { actualizar_columna(); return ';'; }
","         { actualizar_columna(); return ','; }
":"         { actualizar_columna(); return ':'; }
"."         { actualizar_columna(); return '.'; }
"+"         { actualizar_columna(); return '+'; }
"-"         { actualizar_columna(); return '-'; }
"*"         { actualizar_columna(); return '*'; }
"/"         { actualizar_columna(); return '/'; }
"%"         { actualizar_columna(); return '%'; }
"<"         { actualizar_columna(); return '<'; }
">"         { actualizar_columna(); return '>'; }
"="         { actualizar_columna(); return '='; }
"!"         { actualizar_columna(); return '!'; }
"&"         { actualizar_columna(); return '&'; }
"|"         { actualizar_columna(); return '|'; }
"^"         { actualizar_columna(); return '^'; }
"~"         { actualizar_columna(); return '~'; }
"?"         { actualizar_columna(); return '?'; }

    /* ===== ERRORES LEXICOS ===== */
[^ \t\r\n\{\}\(\)\[\];,:.\+\-\*/%<>=!&\|^~?'"]+  { 
                char mensaje[256];
                snprintf(mensaje, sizeof(mensaje), "%s", yytext);
                registrar_error(ERROR_LEXICO, mensaje, yylloc.last_line, yylloc.last_column);
                actualizar_columna();
            }

.           { 
                char mensaje[256];
                snprintf(mensaje, sizeof(mensaje), "%s", yytext);
                registrar_error(ERROR_LEXICO, mensaje, yylloc.last_line, yylloc.last_column);
                actualizar_columna();
            }

%%

void actualizar_ubicacion() {
    yylloc.first_line = yylloc.last_line;
    yylloc.first_column = yylloc.last_column;
}

void actualizar_columna() {
    yylloc.first_line = yylloc.last_line;
    yylloc.first_column = yylloc.last_column;
    yylloc.last_column += yyleng;
}