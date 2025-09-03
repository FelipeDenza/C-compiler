#include <stdlib.h>
#include <string.h>

int compararChar(const void* a, const void* b) {
    return strcmp(a,b);
}

int compararInt(const void *a, const void *b) {
    int ia = *(const int *)a;
    int ib = *(const int *)b;
    return (ia > ib) - (ia < ib);
}

int compararHexa(const void *a, const void *b) {
    int ia = (int)strtol((const char *)a, NULL, 16);
    int ib = (int)strtol((const char *)b, NULL, 16);
    return (ia > ib) - (ia < ib);
}

int compararOctal(const void *a, const void *b) {
    int ia = (int)strtol((const char *)a, NULL, 8);
    int ib = (int)strtol((const char *)b, NULL, 8);
    return (ia > ib) - (ia < ib);
}

int compararCadenaLongitud(const void *a, const void *b) {
    const char *sa = (const char *)a;
    const char *sb = (const char *)b;
    int la = strlen(sa);
    int lb = strlen(sb);

    if (la != lb)
        return la - lb;
    return strcmp(sa, sb);
}