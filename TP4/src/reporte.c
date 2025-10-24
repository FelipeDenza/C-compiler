#include <struct.h>

char *print_tipo_de_dato(TipoDeDato tipo) {
    int len = strlen(g_TipoDeDatoSimpleStrings[tipo.tipo]) 
            + strlen(g_ModificadoresDeTipoStrings[MOD_UNSIGNED]) 
            + strlen(g_ModificadoresDeTipoStrings[MOD_CONST]) 
            + strlen(g_ModificadoresDeTipoStrings[MOD_PUNTERO])
            + strlen(g_ModificadoresDeTipoStrings[MOD_SHORT])
            + strlen(g_ModificadoresDeTipoStrings[MOD_LONG])
            + 1 + 8; // espacios y null terminator
    char *buffer = malloc(len);

    if (tipo.esConst) {
        strcat(buffer, g_ModificadoresDeTipoStrings[MOD_CONST]);
        strcat(buffer, " ");
    }
    if (tipo.esUnsigned) {
        strcat(buffer, g_ModificadoresDeTipoStrings[MOD_UNSIGNED]);
        strcat(buffer, " ");
    }
    if (tipo.esShort) {
        strcat(buffer, g_ModificadoresDeTipoStrings[MOD_SHORT]);
        strcat(buffer, " ");
    }
    if (tipo.esLong == 1) {
        strcat(buffer, g_ModificadoresDeTipoStrings[MOD_LONG]);
        strcat(buffer, " ");
    } else if (tipo.esLong == 2) {
        strcat(buffer, g_ModificadoresDeTipoStrings[MOD_LONG_LONG]);
        strcat(buffer, " ");
    }
    if (tipo.esPuntero) {
        strcat(buffer, g_ModificadoresDeTipoStrings[MOD_PUNTERO]);
        strcat(buffer, " ");
    }

    // Tipo base
    strcat(buffer, g_TipoDeDatoSimpleStrings[tipo.tipo]);
    
    char *result = strdup(buffer);
    free(buffer);

    return result;
}