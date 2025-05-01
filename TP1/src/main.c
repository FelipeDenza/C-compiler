#include <stdio.h>

#define CANT_ESTADOS 7
#define CANT_COLUMNAS 6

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
    } else if (c >= '1' && c <= '7')
    {
        return UNO_SIETE;
    } else if (c == '8' || c == '9')
    {
        return OCHO_NUEVE;
    } else if ((c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'))
    {
        return A_F;
    } else if (c == 'x' || c == 'X')
    {
        return xX;
    } else {
        return OTRO;
    }
}

void fin_de_cadena(e_Estado estado, FILE* output){
    int resultado;
    if (estado == Q1)
    {
        resultado = 1;
    } else if (estado == Q2)
    {
        resultado = 2;
    } else if (estado == Q4)
    {
        resultado = 4;
    } else if (estado == Q5)
    {
        resultado = 5;
    } else {
        resultado = 6;
    }
        
    if (resultado == 1 || resultado == 5)
    {
        fprintf(output, "    OCTAL\n");
    } else if (resultado == 2)
    {
        fprintf(output, "    DECIMAL\n");
    } else if (resultado == 4)
    {
        fprintf(output, "    HEXADECIMAL\n");
    } else if (resultado == 6)
    {
        fprintf(output, "    NO RECONOCIDA\n");
    }
}

void scan_txt(FILE *entrada, FILE *salida)
{
    int caracterActual;
    e_Estado estadoActual = ESTADO_INICIAL;
    int procesoCaracter = 0;
    while((caracterActual= fgetc(entrada)) != EOF)
    {
        if(caracterActual != CENTINELA && caracterActual != '\n' && caracterActual != '\r') {
            fputc(caracterActual, salida);
            estadoActual = tabla_transiciones [estadoActual] [caracter_a_columna(caracterActual)];
            procesoCaracter = 1;
        }
        else {
            if (procesoCaracter == 1)
            {
                fin_de_cadena(estadoActual, salida);
            }
            estadoActual = ESTADO_INICIAL;
            procesoCaracter = 0;
        }
    }
    if (procesoCaracter == 1)
    {
        fin_de_cadena(estadoActual, salida);
    }
}

int main(int argc, char *argv[]) {

    if (argc < 2)
    {
        printf("Not enough arguments, expected: %s <ARCHIVO DE ENTRADA> [...]\n", argv[0]);
        return -1;
    }

    FILE* entrada = fopen(argv[1], "r");
    if (!entrada)
    {
        printf("%s: Error al intentar abrir el archivo\n", argv[1]);
        return -1;
    }

    FILE* salida = stdout;

    if (argc == 3)
    {
        salida = fopen(argv[2], "w");
        if (!salida)
        {
            printf("Error al intentar abrir el archivo: %s\n", argv[2]);
            fclose(entrada);
            return -1;
        }
    }
    
    scan_txt(entrada, salida);

    if (argc == 3)
    {
        fclose(salida);
    }
    
    fclose(entrada);
    return 0;
}