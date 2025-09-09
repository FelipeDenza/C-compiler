/* Inicio de la sección de definiciones. Aquí: */
    /* 1. Cualquier texto sangrado o encerrado entre '%{' y '%}' (estos últimos dos sin sangrar en líneas ocupadas únicamente por ellos) se copia íntegramente al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */
        /* De esas formas podemos poner declaraciones y definiciones de C y directivas del preprocesador */
    /* 2. Los comentarios (sólo hay de múltiples líneas) sin sangría también se copian tal cual al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */

%{

#include "general.h"

/* Es indispensable que incluyamos el archivo de cabecera con las definiciones de YACC (*.tab.h) que se genera a partir del archivo fuente de YACC (*.y) */
#include "parser.tab.h"

#define INICIO_CONTEO_LINEA 1
#define INICIO_CONTEO_COLUMNA 1
int linea_actual = INICIO_CONTEO_LINEA, columna_actual = INICIO_CONTEO_COLUMNA;

char primerNoReconocido[8];
int columna_token_no_reconocido = 0;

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

/* Fin de la sección de definiciones */

/* Inicio de la sección de reglas. Aquí: */
    /* 1. Cualquier texto sangrado o encerrado entre '%{' y '%}' (estos últimos dos sin sangrar en líneas ocupadas únicamente por ellos) se copia íntegramente al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */
        /* Esto podría utilizarse para declarar variables que son locales a la rutina de análisis léxico y (después de las declaraciones) al código que debe ejecutarse siempre que se entra a la rutina de análisis léxico */
    /* 2. NO pueden hacerse comentarios sin sangría, ya que estos no se copian literalmente al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */

/*
    En parser por el momento queda como:
%union 
{
    char* str;
    int   num;
    float real;
}

%token <num>  CTE_ENTERA
%token <real> CTE_REAL
%token <str>  CTE_CARACTER LITERAL_CADENA IDENTIFICADOR  

Pero hay que ver como vamos a continuar...
*/

%%
    /* === CONSTANTES ENTERAS DECIMALES === */
{digitoNoCero}{digito}* {           
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    yylval.num = atoi(yytext);
    columna_actual += yyleng;
    return CTE_ENTERA;    
    } 

    /* === CONSTANTES ENTERAS OCTALES === */
0{digitoOctal}* { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    yylval.num = strtol(yytext, NULL, 8);
    columna_actual += yyleng;
    return CTE_ENTERA;
    } 

    /* === CONSTANTES ENTERO HEXADECIMAL === */
0{equis}{digitoHexa}+ { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    yylval.num = strtol(yytext, NULL, 16);
    columna_actual += yyleng;
    return CTE_ENTERA;  
    }

    /* === CONSTANTES REALES === */
{digito}+\.{digito}+ { 
    columna_actual += yyleng;
    yylval.real = atof(yytext);
    return CTE_REAL;  
    }

    /* === CONSTANTES CARACTER === */
{constanteCaracter} {
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    yylval.str = strdup(yytext);
    columna_actual += yyleng;
    return CTE_CARACTER;  
    }

    /* === LITERALES CADENA === */
{literalCadena}  {
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    yylval.str = strdup(yytext);
    columna_actual += yyleng;
    return LITERAL_CADENA;  
    }
    /* PALABRAS RESERVADAS GENERAL */

    /* === PALABRAS RESERVADAS: Especificadores de clase de almacenamiento === */
"auto" { 
    yylloc.first_line = linea_actual; 
    yylloc.first_column = columna_actual; 
    columna_actual += yyleng; 
    return AUTO;
}
"register"  { 
    yylloc.first_line = linea_actual; 
    yylloc.first_column = columna_actual; 
    columna_actual += yyleng; 
    return REGISTER; 
}
"static"    { 
    yylloc.first_line = linea_actual; 
    yylloc.first_column = columna_actual; 
    columna_actual += yyleng; 
    return STATIC; 
}
"extern"    { 
    yylloc.first_line = linea_actual; 
    yylloc.first_column = columna_actual; 
    columna_actual += yyleng; 
    return EXTERN; 
}
"typedef"   { 
    yylloc.first_line = linea_actual; 
    yylloc.first_column = columna_actual; 
    columna_actual += yyleng; 
    return TYPEDEF; 
}

    /* === PALABRAS RESERVADAS: Especificadores de tipo === */
"void" {
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return VOID;
}
"char"      { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return CHAR; 
}
"short"     { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return SHORT; 
}
"int"       { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return INT; 
}
"long"      { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return LONG; 
}
"float"     { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return FLOAT; 
}
"double"    { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return DOUBLE; 
}
"signed" { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return SIGNED; 
}
"unsigned"  { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return UNSIGNED; 
}

    /* === PALABRAS RESERVADAS: Calificadores de tipo === */
"const" { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return CONST; 
}
"volatile"  { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return VOLATILE; 
}

    /* === PALABRAS RESERVADAS: Struct o Union === */
"struct" { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return STRUCT; 
}
"union"     { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return UNION; 
}

    /* === PALABRAS RESERVADAS: Enumeración === */
"enum"      { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return ENUM; 
}

    /* === PALABRAS RESERVADAS: Etiqueta === */
"case"      { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return CASE; 
}
"default"   { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return DEFAULT; 
}

    /* === PALABRAS RESERVADAS: Selección === */
"if"        { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return IF; 
}
"else"      { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return ELSE; 
}
"switch"    { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return SWITCH; 
}

    /* === PALABRAS RESERVADAS: Iteración === */
"while"     { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return WHILE; 
}
"do"        { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return DO; 
}
"for"       { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return FOR; 
}

    /* === PALABRAS RESERVADAS: Salto === */
"goto"      { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return GOTO; 
}
"continue"  { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return CONTINUE; 
}
"break"     { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return BREAK; 
}
"return"    { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return RETURN; 
}

    /* === PALABRAS RESERVADAS: Unario === */
"sizeof"    { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return SIZEOF; 
}

    /* === IDENTIFICADORES === */
{noDigito}({noDigito}|{digito})* { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    yylval.str = strdup(yytext); 
    columna_actual += yyleng;
    return IDENTIFICADOR;
    }

    /* === CARACTERES DE OPERADORES Y PUNTUACIÓN === */
"++" { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return INC; 
}
"--" { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return DEC; 
}
"==" { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return EQ; 
}
"!=" { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return DIF; 
}
"<=" { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return MENOR_IGUAL; 
}
">=" { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return MAYOR_IGUAL; 
}
"&&" { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return AND; 
}
"||" { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return OR; 
}
"+=" { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return ADD_ASSIGN; 
}
"-=" { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return SUB_ASSIGN; 
}
"*=" { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return MUL_ASSIGN; 
}
"/=" { 
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return DIV_ASSIGN; 
}
{operadoresPuntuadores} {
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    return yytext[0];
}

[ \t]+ { columna_actual += yyleng; }

\n+ { linea_actual += yyleng; columna_actual = INICIO_CONTEO_COLUMNA; }

    /* === LISTADO DE CADENAS NO RECONOCIDAS === */
    /* Si se encuentra un carácter que no coincide con ninguna regla, 
     * se almacena como primerNoReconocido e ingresamos al estado tokenNoReconocido.
     * Se guardan en listaNoReconocidas junto con el número de línea y columna.
    */
[^ \t\n] {
    snprintf(primerNoReconocido, sizeof(primerNoReconocido), "%s", yytext);
    columna_token_no_reconocido = columna_actual;
    yylloc.first_line = linea_actual;
    yylloc.first_column = columna_actual;
    columna_actual += yyleng;
    BEGIN(tokenNoReconocido);
}
<tokenNoReconocido>{ 
    <<EOF>> {
        fprintf(stderr, "\n");
        BEGIN(INITIAL);
    }
    " "|\t|\n {
        columna_actual += yyleng;
        yyless(0);
        fprintf(stderr, "\n");
        BEGIN(INITIAL);
    }
    [^ \t\n]+ {
        char buffer[256]; //Buffer para unir el primer caracter con el resto del token no reconocido
        snprintf(buffer, sizeof(buffer), "%s%s", primerNoReconocido, yytext);
        DatoCargado dato;
        cargarDato(&dato, buffer, linea_actual, columna_token_no_reconocido);
        insertarFinal(&listaNoReconocidas, &dato, sizeof(dato));
        columna_actual += yyleng;
        BEGIN(INITIAL);
    }
}

    /* Reglas por defecto de Flex: */
        /* <*>.|\n { ECHO; } */
            /* (ECHO; escribe yytext en la salida del escáner: FILE* yyout (variable global a la cual por defecto se le asigna stdout)) */
        /* <<EOF>> { yyterminate(); } */
            /* (yyterminate(); hace que la función yylex finalice retornando un 0, indicando un fin-de-entrada (EOF)) */

%%
/* Fin de la sección de reglas */ 

/* Inicio de la sección de código de usuario, la cual: */
    /* 1. Se utiliza para rutinas de complemento que llaman al analizador léxico o son llamadas por este; la presencia de esta sección es opcional */
    /* 2. Toda esta sección simplemente se copia íntegramente al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */

/* Fin de la sección de código de usuario */
