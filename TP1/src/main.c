#include <stdio.h>
#include <stdlib.h>

typedef enum e_Estado {
    Q0,
    Q1,
    Q2,
    Q3,
    Q4,
    Q5,
    Q6
} e_Estado;

typedef enum e_Columna{
    CERO,
    UNO_SIETE,
    OCHO_NUEVE,
    A_F,
    xX,
    OTRO
} e_Columna;

#define ESTADO_INICIAL Q0
#define CENTINELA ','

#define CANT_ESTADOS 7
#define CANT_COLUMNAS 6

e_Estado tabla_transiciones[CANT_ESTADOS][CANT_COLUMNAS] = {
           /*  0  */   /* [1-7] */ /* [8-9] */ /* [a-fA-F] *//* [xX] *//* Otro */
/* Q0 */ {    Q1     ,     Q2     ,     Q2     ,     Q6     ,    Q6   ,   Q6   },
/* Q1 */ {    Q5     ,     Q5     ,     Q6     ,     Q6     ,    Q3   ,   Q6   },
/* Q2 */ {    Q2     ,     Q2     ,     Q2     ,     Q6     ,    Q6   ,   Q6   },
/* Q3 */ {    Q4     ,     Q4     ,     Q4     ,     Q4     ,    Q6   ,   Q6   },
/* Q4 */ {    Q4     ,     Q4     ,     Q4     ,     Q4     ,    Q6   ,   Q6   },
/* Q5 */ {    Q5     ,     Q5     ,     Q6     ,     Q6     ,    Q6   ,   Q6   },
/* Q6 */ {    Q6     ,     Q6     ,     Q6     ,     Q6     ,    Q6   ,   Q6   }
};

e_Columna caracter_a_columna(int c) {
    switch (c){
        case '0': 
            return CERO;

        case '1': case '2': case '3': case '4': case '5': case '6': case '7': 
            return UNO_SIETE;

        case '8': case '9': 
            return OCHO_NUEVE;

        case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
        case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
            return A_F;

        case 'x': case 'X': 
            return xX;

        default: 
            return OTRO;
    }
}
 
void fin_de_cadena(e_Estado estado, FILE* output){
    switch (estado)
    {
        case Q1: case Q5: 
            fprintf(output, " OCTAL\n");
            break;
    
        case Q2: 
            fprintf(output, " DECIMAL\n");
            break;

        case Q4:
            fprintf(output, " HEXADECIMAL\n");
            break;
        
        default:
            fprintf(output, " NO RECONOCIDA\n");
    }
}

void scan_txt(FILE *entrada, FILE *salida)
{
    int caracterActual;
    e_Estado estadoActual = ESTADO_INICIAL;
    int procesoCaracter = 0; //Para trackear si se procesó al menos un caracter válido del autómata
    
    while((caracterActual= fgetc(entrada)) != EOF) //Mientras no sea final del archivo
    {
        if(caracterActual != CENTINELA && caracterActual != '\n' && caracterActual != '\r') { //Si es un carácter válido
            fputc(caracterActual, salida); //Escribir el carácter
            estadoActual = tabla_transiciones [estadoActual] [caracter_a_columna(caracterActual)]; //Transicionar al estado correspondiente
            procesoCaracter = 1; //Se procesó al menos un carácter válido
        }
        else { //Si es un carácter inválido
            if (procesoCaracter == 1) //Y se procesó un carácter válido
            {
                fin_de_cadena(estadoActual, salida); //Escribir el resultado del AFD
            }
            estadoActual = ESTADO_INICIAL; //Reiniciar el estado del AFD
            procesoCaracter = 0; //Reiniciar el tracker
        }
    }
    if (procesoCaracter == 1) //Si se llegó al final del archivo y se procesó un carácter válido
    {
        fin_de_cadena(estadoActual, salida); //Escribir el resultado del AFD
    }
}

int main(int argc, char *argv[]) {

    if (argc < 2) //No se ingresaron suficientes parámetros
    {
        printf("Not enough arguments, expected: %s <ARCHIVO DE ENTRADA> [...]\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE* entrada = fopen(argv[1], "r");
    if (!entrada) //Error con el archivo de entrada
    {
        printf("%s: Error al intentar abrir el archivo\n", argv[1]);
        return EXIT_FAILURE;
    }

    FILE* salida = stdout;

    if (argc == 3)  //Si se especifica, s establece el archivo de salida
    {
        salida = fopen(argv[2], "w");
        if (!salida)
        {
            printf("Error al intentar abrir el archivo: %s\n", argv[2]);
            fclose(entrada);
            return EXIT_FAILURE;
        }
    }
    
    scan_txt(entrada, salida); //Procesamiento

    if (argc == 3) //Si se usó archivo de salida, cerrarlo.
    {
        fclose(salida);
    }
    
    fclose(entrada);
    return EXIT_SUCCESS;
}