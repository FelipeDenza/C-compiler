#include <general.h>
#include <analizar.h>
#include <gestion_memoria.h>
#include <validaciones.h>
//Redeclaración de variable

int validar_redeclaracion_variable(const char *nombre) {
    Nodo *actual = g_TablaDeSimbolos[VARIABLES_DECLARADAS]->inicio;
    while (actual != NULL) {
        Variable *var = (Variable *)actual->dato;
        if (strcmp(var->info->nombre, nombre) == 0 ) {
            return 1;
        }
        actual = actual->siguiente;
    }
    return 0;
}