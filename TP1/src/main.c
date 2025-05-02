#include <stdio.h>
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
    if (c == '0')
    {
        return CERO;
    }
    else if (c >= '1' && c <= '7')
    {
        return UNO_SIETE;
    }
    else if (c == '8' || c == '9')
    {
        return OCHO_NUEVE;
    }
    else if ((c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'))
    {
        return A_F;
    }
    else if (c == 'x' || c == 'X')
    {
        return xX;
    }
    else {
        return OTRO;
    }
}

void fin_de_cadena(e_Estado estado, FILE* output){
    if (estado == 1 || estado == 5)
    {
        fprintf(output, " OCTAL\n");
    }
    else if (estado == 2)
    {
        fprintf(output, " DECIMAL\n");
    }
    else if (estado == 4)
    {
        fprintf(output, " HEXADECIMAL\n");
    }
    else if (estado == 6)
    {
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
        return -1;
    }

    FILE* entrada = fopen(argv[1], "r");
    if (!entrada) //Error con el archivo de entrada
    {
        printf("%s: Error al intentar abrir el archivo\n", argv[1]);
        return -1;
    }

    FILE* salida = stdout;

    if (argc == 3) //Si se especifica, s establece el archivo de salida
    {
        salida = fopen(argv[2], "w");
        if (!salida)
        {
            printf("Error al intentar abrir el archivo: %s\n", argv[2]);
            fclose(entrada);
            return -1;
        }
    }
    
    scan_txt(entrada, salida); //Procesamiento

    if (argc == 3) //Si se usó archivo de salida, cerrarlo
    {
        fclose(salida);
    }
    
    fclose(entrada);
    return 0;
}