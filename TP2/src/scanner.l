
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

char primerNoReconocido[8];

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
    insertarOrdenado(&listaLiteralCadena, yytext, strlen(yytext) + 1, compararCadenaLongitud);
    columna_actual += yyleng;
}
(auto|register|static|extern|typedef) {  //PR Almacenamiento
    DatoCargado dato;
    cargarDato(&dato, yytext, linea_actual, columna_actual);
    insertarFinal(&listaPRAlmacenamiento, &dato, sizeof(dato));
    columna_actual += yyleng;
}
(int|char|float|double|void|short|long|signed|unsigned) { //PR Especificador de Tipo
    DatoCargado dato;
    cargarDato(&dato, yytext, linea_actual, columna_actual);
    insertarFinal(&listaPREspecificadorTipo, &dato, sizeof(dato));
    columna_actual += yyleng;
}
(const|volatile) { //PR Clasificación de Tipo
    DatoCargado dato;
    cargarDato(&dato, yytext, linea_actual, columna_actual);
    insertarFinal(&listaPRClasificacionTipo, &dato, sizeof(dato));
    columna_actual += yyleng;
    }
(struct|union) { //PR Struct/Union
    DatoCargado dato;
    cargarDato(&dato, yytext, linea_actual, columna_actual);
    insertarFinal(&listaPRStructUnion, &dato, sizeof(dato));
    columna_actual += yyleng;
    }
(enum) { //PR Enumeración
    DatoCargado dato;
    cargarDato(&dato, yytext, linea_actual, columna_actual);
    insertarFinal(&listaPREnumeracion, &dato, sizeof(dato));
    columna_actual += yyleng;
    }
(case|default) { //PR Etiqueta
    DatoCargado dato;
    cargarDato(&dato, yytext, linea_actual, columna_actual);
    insertarFinal(&listaPREtiqueta, &dato, sizeof(dato));
    columna_actual += yyleng;
    }
(if|else|switch) { //PR Selección
    DatoCargado dato;
    cargarDato(&dato, yytext, linea_actual, columna_actual);
    insertarFinal(&listaPRSeleccion, &dato, sizeof(dato));
    columna_actual += yyleng;
    }
(for|while|do) { //PR Iteración
    DatoCargado dato;
    cargarDato(&dato, yytext, linea_actual, columna_actual);
    insertarFinal(&listaPRIteracion, &dato, sizeof(dato));
    columna_actual += yyleng;
    }
(return|break|continue|goto) { //PR Salto
    DatoCargado dato;
    cargarDato(&dato, yytext, linea_actual, columna_actual);
    insertarFinal(&listaPRSalto, &dato, sizeof(dato));
    columna_actual += yyleng;
    }
(sizeof) { //PR Unario
    DatoCargado dato;
    cargarDato(&dato, yytext, linea_actual, columna_actual);
    insertarFinal(&listaPRUnario, &dato, sizeof(dato));
    columna_actual += yyleng;
    }
{noDigito}({noDigito}|{digito})* { //Identificador
    // printf("\nEncontre un identificador: %s\n", yytext);
    insertarOrdenado(&listaIdentificadores, yytext, strlen(yytext) +1, compararChar);
    columna_actual += yyleng;
    }
{digitoNoCero}{digito}* { //Entero decimal           
    // printf("\nEncontre un Entero decimal: %s\n", yytext);
    insertarOrdenado(&listaDecimales, yytext, strlen(yytext) +1, compararInt);/*+1 por el \0 al final de la cadena*/
    columna_actual += yyleng;
    } 
0{equis}{digitoHexa}+ { //Entero hexadecimal
    insertarOrdenado(&listaHexadecimales, yytext, strlen(yytext) +1, compararHexa);
    columna_actual += yyleng;
    }
0{digitoOctal}* { //Entero octal
    insertarFinal(&listaOctales, yytext, strlen(yytext) +1);
    columna_actual += yyleng;
    } 
{digito}+\.{digito}+ { //Constantes reales
    insertarFinal(&listaReales, yytext, strlen(yytext) +1);
    columna_actual += yyleng;
    }
'(\\.|[^\\'])' { //Constantes caracter
    insertarFinal(&listaCaracteres, yytext, strlen(yytext) +1);
    columna_actual += yyleng;
    }
[+\-*/%=&|^~!<>?:;,.\(\)\{\}\[\]] {
    insertarOperador(&listaOperadorPuntuacion, yytext, strlen(yytext) + 1);
    columna_actual += yyleng;
}

[ \t]+ { columna_actual += yyleng; }

\n+ { linea_actual += yyleng; columna_actual = INICIO_CONTEO_COLUMNA; }

[^ \t\n] {
    snprintf(primerNoReconocido, sizeof(primerNoReconocido), "%s", yytext);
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
        char buffer[256];
        snprintf(buffer, sizeof(buffer), "%s%s", primerNoReconocido, yytext);
        DatoCargado dato;
        cargarDato(&dato, buffer, linea_actual, columna_actual);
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

    printf("* Listado de identificadores encontrados:\n");
    imprimirIdentificadores(listaIdentificadores);
    printf("* Listado de literales cadena encontrados:\n");
    imprimirLiteralCadena(listaLiteralCadena);
    printf("* Listado de palabras reservadas (clase de almacenamiento):\n");
    imprimirPR(listaPRAlmacenamiento);
    printf("* Listado de palabras reservadas (especificadores de tipo):\n");
    imprimirPR(listaPREspecificadorTipo);
    printf("* Listado de palabras reservadas (calificadores de tipo):\n");
    imprimirPR(listaPRClasificacionTipo);
    printf("* Listado de palabras reservadas (struct o union):\n");
    imprimirPR(listaPRStructUnion);
    printf("* Listado de palabras reservadas (enumeracion):\n");
    imprimirPR(listaPREnumeracion);
    printf("* Listado de palabras reservadas (etiqueta):\n");
    imprimirPR(listaPREtiqueta);
    printf("* Listado de palabras reservadas (seleccion):\n");
    imprimirPR(listaPRSeleccion);
    printf("* Listado de palabras reservadas (iteracion):\n");
    imprimirPR(listaPRIteracion);
    printf("* Listado de palabras reservadas (salto):\n");
    imprimirPR(listaPRSalto);
    printf("* Listado de palabras reservadas (unario):\n");
    imprimirPR(listaPRUnario);
    printf("* Listado de constantes enteras decimales:\n");
    imprimirEnteros(listaDecimales, 10);
    printf("* Listado de constantes enteras hexadecimales:\n");
    imprimirEnteros(listaHexadecimales, 16);
    printf("* Listado de constantes enteras octales:\n");
    imprimirEnteros(listaOctales, 8);
    printf("* Listado de constantes reales:\n");
    imprimirReales(listaReales);
    printf("* Listado de constantes caracter enumerados:\n");
    imprimirCaracteres(listaCaracteres);
    printf("* Listado de operadores/caracteres de puntuacion:\n");
    imprimirOperadorPuntuacion(listaOperadorPuntuacion);
    printf("* Listado de cadenas no reconocidas:\n");
    imprimirPR(listaNoReconocidas);

    if (argc == 3) //Si se usó archivo de salida, cerrarlo.
    {
        fclose(yyout);
    }
    
    fclose(yyin);

    return 0;
}

/* Fin de la sección de código de usuario */