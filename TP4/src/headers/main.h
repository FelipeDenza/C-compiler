#pragma once

#include <headers_esenciales.h>

// Variables externas
extern int yyparse(void);
extern void inicializarUbicacion(void);
extern FILE *yyin;

// ====== Funcion Principal ======
int main(int argc, char *argv[]);