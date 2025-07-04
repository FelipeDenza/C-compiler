
/* Inicio de la sección de definiciones. Aquí: */
    /* 1. Cualquier texto sangrado o encerrado entre '%{' y '%}' (estos últimos dos sin sangrar en líneas ocupadas únicamente por ellos) se copia íntegramente al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */
        /* De esas formas podemos poner declaraciones y definiciones de C y directivas del preprocesador */
    /* 2. Los comentarios (sólo hay de múltiples líneas) sin sangría también se copian tal cual al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */

%{

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "funcionalidades.h"
#include "listas.h"
#include "estructuras.h"
#include "comparadores.h"
#include "inserciones.h"

#define archivo_yyin "entrada.txt"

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

    /*Palabras reservadas*/
pRAlmacenamiento (auto|register|static|extern|typedef)
pREspecificacionTipo (int|char|float|double|void|short|long|signed|unsigned)
pRClasificacionTipo (const|volatile)
pRStructUnion (struct|union)
pREnumeracion (enum)
pREtiqueta (case|default)
pRSeleccion (if|else|switch)
pRIteracion (for|while|do)
pRSalto (return|break|continue|goto)
pRUnario (sizeof)

constanteCaracter '(\\.|[^\\'])'
operadoresPuntuadores [+\-*/%=&|^~!<>?:;,.\(\)\{\}\[\]]
literalCadena \"([^\"\\\n]|\\.)*\"

/* Fin de la sección de definiciones */

/* Inicio de la sección de reglas. Aquí: */
    /* 1. Cualquier texto sangrado o encerrado entre '%{' y '%}' (estos últimos dos sin sangrar en líneas ocupadas únicamente por ellos) se copia íntegramente al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */
        /* Esto podría utilizarse para declarar variables que son locales a la rutina de análisis léxico y (después de las declaraciones) al código que debe ejecutarse siempre que se entra a la rutina de análisis léxico */
    /* 2. NO pueden hacerse comentarios sin sangría, ya que estos no se copian literalmente al archivo de salida del analizador léxico (scanner) generado (*.lex.yy.c) */
%%
    /* === CONSTANTES ENTERAS DECIMALES === */
    /* Se guarda su valor en listaDecimales en orden de aparición.
     * Además se acumulan para calcular el total de la suma de todos los decimales.
    */
{digitoNoCero}{digito}* {           
    insertarFinal(&listaDecimales, yytext, strlen(yytext) +1);/*+1 por el \0 al final de la cadena*/
    columna_actual += yyleng;
    } 

    /* === CONSTANTES ENTERAS OCTALES === */
    /* Se guardan en listaOctales en orden de aparición.*/
0{digitoOctal}* { 
    insertarFinal(&listaOctales, yytext, strlen(yytext) +1);
    columna_actual += yyleng;
    } 

    /* === CONSTANTES ENTERO HEXADECIMAL === */
    /* Se guardan en listaHexadecimales en orden de aparición.
     * Se convierten a un entero decimal
    */
0{equis}{digitoHexa}+ { 
    insertarOrdenado(&listaHexadecimales, yytext, strlen(yytext) +1, compararHexa);
    columna_actual += yyleng;
    }

    /* === CONSTANTES REALES === */
    /* Se guardan en listaReales en orden de aparición. 
     * Dsp se separa su parte entera y su mantisa.
    */
{digito}+\.{digito}+ { 
    insertarFinal(&listaReales, yytext, strlen(yytext) +1);
    columna_actual += yyleng;
    }

    /* === CONSTANTES CARACTER === */
    /* Se guardan en listaCaracteres en orden de aparición.
     * Se enumeran.
    */
{constanteCaracter} {
    insertarFinal(&listaCaracteres, yytext, strlen(yytext) +1);
    columna_actual += yyleng;
    }

    /* === LITERALES CADENA === */
    /* Se guardan en listaLiteralCadena ordenadas por longitud ascendente.*/
{literalCadena}  {
    insertarOrdenado(&listaLiteralCadena, yytext, strlen(yytext) + 1, compararCadenaLongitud);
    columna_actual += yyleng;
    }
    /* PALABRAS RESERVADAS GENERAL 
     *Se guardan en su respectiva lista según su categoría sintáctica
     * Se muestra en que número de línea y columna se encuentra.
    */

    /* === PALABRAS RESERVADAS: Especificadores de clase de almacenamiento === */
{pRAlmacenamiento} { 
    insertarPR(&listaPRAlmacenamiento, yytext, linea_actual, &columna_actual, yyleng);
    }

    /* === PALABRAS RESERVADAS: Especificadores de tipo === */
{pREspecificacionTipo} { 
    insertarPR(&listaPREspecificadorTipo, yytext, linea_actual, &columna_actual, yyleng);
}

    /* === PALABRAS RESERVADAS: Calificadores de tipo === */
{pRClasificacionTipo} { 
    insertarPR(&listaPRClasificacionTipo, yytext, linea_actual, &columna_actual, yyleng);
    }

    /* === PALABRAS RESERVADAS: Struct o Union === */
{pRStructUnion} { 
    insertarPR(&listaPRStructUnion, yytext, linea_actual, &columna_actual, yyleng);
    }

    /* === PALABRAS RESERVADAS: Enumeración === */
{pREnumeracion} { 
    insertarPR(&listaPREnumeracion, yytext, linea_actual, &columna_actual, yyleng);
    }

    /* === PALABRAS RESERVADAS: Etiqueta === */
{pREtiqueta} { 
    insertarPR(&listaPREtiqueta, yytext, linea_actual, &columna_actual, yyleng);
    }

    /* === PALABRAS RESERVADAS: Selección === */
{pRSeleccion} { 
    insertarPR(&listaPRSeleccion, yytext, linea_actual, &columna_actual, yyleng);
    }

    /* === PALABRAS RESERVADAS: Iteración === */
{pRIteracion} { 
    insertarPR(&listaPRIteracion, yytext, linea_actual, &columna_actual, yyleng);
    }

    /* === PALABRAS RESERVADAS: Salto === */
{pRSalto} {
    insertarPR(&listaPRSalto, yytext, linea_actual, &columna_actual, yyleng);
    }

    /* === PALABRAS RESERVADAS: Unario === */
{pRUnario} {
    insertarPR(&listaPRUnario, yytext, linea_actual, &columna_actual, yyleng);
    }

    /* === IDENTIFICADORES === */
    /* Se guardan en listaIdentificadores ordenados alfabéticamente.
     * Se indica cuántas veces aparece cada uno.
    */
{noDigito}({noDigito}|{digito})* { 
    insertarOrdenado(&listaIdentificadores, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }

    /* === CARACTERES DE OPERADORES Y PUNTUACIÓN === */
    /* Se guardan en listaOperadorPuntuacion en orden según su primera aparición.
     * Se indica cuántas veces aparece cada uno.
    */
{operadoresPuntuadores} {
    insertarOperador(&listaOperadorPuntuacion, yytext, strlen(yytext) + 1);
    columna_actual += yyleng;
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

<<EOF>> { yyterminate(); }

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

    imprimirResultados(yyout);

    if (argc == 3) //Si se usó archivo de salida, cerrarlo.
    {
        fclose(yyout);
    }
    
    fclose(yyin);

    return 0;
}

/* Fin de la sección de código de usuario */