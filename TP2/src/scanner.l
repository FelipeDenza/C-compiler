
/* Inicio de la sección de definiciones. Aquí: */
    /* 1. Cualquier texto sangrado o encerrado entre '%{' y '%}' (estos últimos dos sin sangrar en líneas ocupadas únicamente por ellos) se copia íntegramente al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */
        /* De esas formas podemos poner declaraciones y definiciones de C y directivas del preprocesador */
    /* 2. Los comentarios (sólo hay de múltiples líneas) sin sangría también se copian tal cual al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */

%{

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "funcionalidades.h"

#define archivo_yyin "entrada.txt"

#define INICIO_CONTEO_LINEA 1
#define INICIO_CONTEO_COLUMNA 1

int linea_actual = INICIO_CONTEO_LINEA, columna_actual = INICIO_CONTEO_COLUMNA;

const char* operadores[] = { "(", ")", "{", "*", "=", ";", "+", "}" }; 
const int operadoresTam = 8;

NodoGenerico *listaIdentificadores = NULL;
NodoGenerico *listaLiteralCadena = NULL;
NodoGenerico *listaPRAlmacenamiento = NULL;
NodoGenerico *listaPREspecificadorTipo = NULL;
NodoGenerico *listaPRClasificacionTipo = NULL;
NodoGenerico *listaPRStructUnion = NULL;
NodoGenerico *listaPREnumeracion = NULL;
NodoGenerico *listaPREtiqueta = NULL;
NodoGenerico *listaPRSeleccion = NULL;
NodoGenerico *listaPRIteracion = NULL;
NodoGenerico *listaPRSalto = NULL;
NodoGenerico *listaPRUnario = NULL;
NodoGenerico *listaDecimales = NULL;
NodoGenerico *listaHexadecimales = NULL;
NodoGenerico *listaOctales = NULL;
NodoGenerico *listaReales = NULL;
NodoGenerico *listaCaracteres = NULL;
NodoGenerico *listaOperadorPuntuacion = NULL;
NodoGenerico *listaNoReconocidas = NULL;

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

/* Fin de la sección de definiciones */

/* Inicio de la sección de reglas. Aquí: */
    /* 1. Cualquier texto sangrado o encerrado entre '%{' y '%}' (estos últimos dos sin sangrar en líneas ocupadas únicamente por ellos) se copia íntegramente al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */
        /* Esto podría utilizarse para declarar variables que son locales a la rutina de análisis léxico y (después de las declaraciones) al código que debe ejecutarse siempre que se entra a la rutina de análisis léxico */
    /* 2. NO pueden hacerse comentarios sin sangría, ya que estos no se copian literalmente al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */
%%

\"([^\"\\\n]|\\.)*\"  { //Literal cadena
    // printf("\nEncontre un literal cadena: %s\n", yytext);
    insertarOrdenado(&listaLiteralCadena, yytext, strlen(yytext) +1, compararCadena);
    columna_actual += yyleng;
    }
(auto|register|static|extern|typedef) {
    DatoCargado dato;
    strncpy(dato.palabra, yytext, sizeof(dato.palabra)-1);
    dato.palabra[sizeof(dato.palabra)-1] = '\0';
    dato.linea = linea_actual;
    dato.columna = columna_actual;
    insertarFinal(&listaPRAlmacenamiento, &dato, sizeof(dato));
    columna_actual += yyleng;
}
(int|char|float|double|void|short|long|signed|unsigned) {
    DatoCargado dato;
    strncpy(dato.palabra, yytext, sizeof(dato.palabra)-1);
    dato.palabra[sizeof(dato.palabra)-1] = '\0';
    dato.linea = linea_actual;
    dato.columna = columna_actual;
    insertarFinal(&listaPREspecificadorTipo, &dato, sizeof(dato));
    columna_actual += yyleng;
}
(const|volatile) { //PR Clasificación de Tipo
    // printf("\nEncontre una palabra reservada de clasificacion de tipo: %s\n", yytext);
    }
(struct|union) { //PR Struct/Union
    // printf("\nEncontre una palabra reservada de struct/union: %s\n", yytext);
    }
(enum) { //PR Enumeración
    // printf("\nEncontre una palabra reservada enum: %s\n", yytext);
    }
(case|default) { //PR Etiqueta
    // printf("\nEncontre una palabra reservada de etiqueta: %s\n", yytext);
    }
(if|else|switch) { //PR Selección
    // printf("\nEncontre una palabra reservada de selección: %s\n", yytext);
    }
(for|while|do) { //PR Iteración
    // printf("\nEncontre una palabra reservada de iteracion: %s\n", yytext);
    }
(return|break|continue|goto) { //PR Salto
    // printf("\nEncontre una palabra reservada de salto: %s\n", yytext);
    }
(sizeof) { //PR Unario
    // printf("\nEncontre una palabra reservada unaria: %s\n", yytext);
    }
{noDigito}({noDigito}|{digito})* { //Identificador
    // printf("\nEncontre un identificador: %s\n", yytext);
    insertarOrdenado(&listaIdentificadores, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
{digitoNoCero}{digito}* { //Entero decimal           
    // printf("\nEncontre un Entero decimal: %s\n", yytext);
    insertarInicio(&listaDecimales, yytext, strlen(yytext) +1);/*+1 por el \0 al final de la cadena*/
    columna_actual += yyleng;
    } 
0{equis}{digitoHexa}+ { //Entero hexadecimal
    // printf("\nEncontre un Entero hexadecimal: %s\n", yytext);
    insertarInicio(&listaHexadecimales, yytext, strlen(yytext) +1);
    columna_actual += yyleng;
    }
0{digitoOctal}* { //Entero octal
    // printf("\nEncontre un Entero octal: %s\n", yytext);
    insertarInicio(&listaOctales, yytext, strlen(yytext) +1);
    columna_actual += yyleng;
    } 
{digito}+\.{digito}+ { //Constantes reales
    // printf("\nEncontre una Constante real: %s\n", yytext);
    insertarInicio(&listaReales, yytext, strlen(yytext) +1);
    columna_actual += yyleng;
    }
'(\\.|[^\\'])' { //Constantes caracter
    // printf("\nEncontre un caracter: %s\n", yytext);
    insertarInicio(&listaCaracteres, yytext, strlen(yytext) +1);
    columna_actual += yyleng;
    }
"(" { //Operadores/Puntuadores
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
")" {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
"{" {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
"}" {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
"[" {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
"]" {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
";" {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
"," {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
":" {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
"." {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
"=" {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
"+" {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
"-" {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
"*" {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
"/" {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
"%" {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
"&" {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
"|" {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
"^" {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
"~" {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
"!" {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
"<" {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
">" {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
"?" {
    insertarOrdenado(&listaOperadorPuntuacion, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }

[ \t]+ { columna_actual += yyleng; }

\n+ { linea_actual += yyleng; columna_actual = INICIO_CONTEO_COLUMNA; }

[^ \t\n] { //Falta implementar que imprima el primer caracter no reconocido
    columna_actual += yyleng;
    BEGIN(tokenNoReconocido);
    }
<tokenNoReconocido>{ //NoReconocido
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
        columna_actual += yyleng;
        insertarInicio(&listaNoReconocidas, yytext, strlen(yytext) +1);
        fprintf(stderr, "%s\n", yytext);
        BEGIN(INITIAL);
    }
}

<<EOF>> { printf("%s:%d:%d: EOF alcanzado \n", archivo_yyin, linea_actual, columna_actual); yyterminate(); }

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

int main(int argc, char *argv[]) {
    if (argc < 2) //No se ingresaron suficientes parámetros
    {
        printf("Not enough arguments, expected: %s <ARCHIVO DE ENTRADA> [...]\n", argv[0]);
        return EXIT_FAILURE;
    }

    yyin = fopen(argv[1], "r");
    if (!yyin) //Error con el archivo de entrada
    {
        printf("%s: Error al intentar abrir el archivo\n", argv[1]);
        return EXIT_FAILURE;
    }

    if (argc == 3)  //Si se especifica, se establece el archivo de salida
    {
        yyout = fopen(argv[2], "w");
        if (!yyout)
        {
            printf("Error al intentar abrir el archivo: %s\n", argv[2]);
            fclose(yyin);
            return EXIT_FAILURE;
        }
    }

    yylex();

printf("* Listado de identificadores encontrados:\n");
    imprimirIdentificadores(listaIdentificadores);
    
    printf("* Listado de literales cadena encontrados:\n");
    imprimirLiteralCadena(listaLiteralCadena);

    printf("* Listado de palabras reservadas (clase de almacenamiento):\n");
    
    printf("* Listado de palabras reservadas (especificadores de tipo):\n");
    imprimirPREspecificadorTipo(listaPREspecificadorTipo);
    
    printf("* Listado de palabras reservadas (calificadores de tipo):\n");
    
    printf("* Listado de palabras reservadas (struct o union):\n");

    printf("* Listado de palabras reservadas (enumeracion):\n");
    
    printf("* Listado de palabras reservadas (etiqueta):\n");
    
    printf("* Listado de palabras reservadas (seleccion):\n");
    
    printf("* Listado de palabras reservadas (iteracion):\n");
    
    printf("* Listado de palabras reservadas (salto):\n");
    
    printf("* Listado de palabras reservadas (unario):\n");

    printf("* Listado de constantes enteras decimales:\n");
    imprimirEnteros(listaDecimales, 10);
    
    printf("* Listado de constantes enteras hexadecimales:\n");
    imprimirEnteros(listaDecimales, 16);

    printf("* Listado de constantes enteras octales:\n");
    imprimirEnteros(listaDecimales, 8);

    printf("* Listado de constantes reales:\n");
    imprimirReales(listaReales);
    
    printf("* Listado de constantes caracter enumerados:\n");
    
    printf("* Listado de operadores/caracteres de puntuacion:\n");
    imprimirOperadorPuntuacion(listaOperadorPuntuacion);
    
    printf("* Listado de cadenas no reconocidas:\n");
    imprimirNoReconocidas(listaNoReconocidas);



    if (argc == 3) //Si se usó archivo de salida, cerrarlo.
    {
        fclose(yyout);
    }
    
    fclose(yyin);

    return 0;
}

/* Fin de la sección de código de usuario */