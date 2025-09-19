#ifndef PARSER_H
#define PARSER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "general.h"
#include "headers/gestion_colas.h"

extern int yylex(void);
extern FILE *yyin;
void yyerror(const char*);

int yyparse(void);

/* Variables para tracking del tipo actual en declaraciones */
char *tipo_actual = NULL;

#endif