#ifndef PARSER_H
#define PARSER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "headers/general.h"
#include "headers/gestion_colas.h"

/*-------- Declaración de funciones de bison --------*/
extern int yylex(void);
extern FILE *yyin;
void yyerror(const char*);

int yyparse(void);

#endif