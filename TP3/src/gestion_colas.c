#include "./headers/gestion_colas.h"

void instanciar_colas(){
    variables = (Cola *)malloc(sizeof(Cola));
    funciones = (Cola *)malloc(sizeof(Cola));
    sentencias = (Cola *)malloc(sizeof(Cola));
    sintacticas_no_reconocidas = (Cola *)malloc(sizeof(Cola));
    cadenas_no_reconocidas = (Cola *)malloc(sizeof(Cola));

    if (variables == NULL || funciones == NULL || sentencias == NULL || sintacticas_no_reconocidas == NULL || cadenas_no_reconocidas == NULL){
        perror("Error al asignar memoria para las colas");
        exit(EXIT_FAILURE);
    }

    inicializar_cola(variables, liberar_variable);
    inicializar_cola(funciones, liberar_funcion);
    inicializar_cola(sentencias, liberar_sentencia);
    inicializar_cola(sintacticas_no_reconocidas, liberar_sintactica_no_reconocida);
    inicializar_cola(cadenas_no_reconocidas, liberar_cadena_no_reconocida);
}

void inicializar_cola(Cola *cola, void (*destructor)(void *)){
    cola->primero = NULL;
    cola->ultimo = NULL;
    cola->cant = 0;
    cola->destructor = destructor;
}

void encolar(Cola *cola, void *dato){
    Nodo *nuevo = (Nodo *)malloc(sizeof(Nodo));
    if (nuevo == NULL){
        perror("Error al asignar memoria para el nuevo nodo");
        return;
    }
    nuevo->dato = dato;
    nuevo->sig = NULL;

    if (cola->primero == NULL){
        cola->primero = nuevo;
    }
    else{
        cola->ultimo->sig = nuevo;
    }
    cola->ultimo = nuevo;
    cola->cant++;
}

void encolar_variable(char *nombre, char *tipo, int linea){
    Variable *nueva_variable = (Variable *)malloc(sizeof(Variable));
    if (nueva_variable == NULL){
        perror("Error al asignar memoria para la nueva variable");
        return;
    }
    nueva_variable->nombre = strdup(nombre);
    nueva_variable->tipo = strdup(tipo);
    nueva_variable->linea = linea;
    encolar(variables, nueva_variable);
}
void encolar_funcion(char *nombre, char *tipo, char *parametros, char *retorno, int linea){
    Funcion *nueva_funcion = (Funcion *)malloc(sizeof(Funcion));
    if (nueva_funcion == NULL){
        perror("Error al asignar memoria para la nueva funcion");
        return;
    }
    nueva_funcion->nombre = strdup(nombre);
    nueva_funcion->tipo = strdup(tipo);
    nueva_funcion->parametros = parametros ? strdup(parametros) : "void";
    nueva_funcion->retorno = strdup(retorno);
    nueva_funcion->linea = linea;
    encolar(funciones, nueva_funcion);
}
void encolar_sentencia(char *tipo, int linea, int columna){
    Sentencia *nueva_sentencia = (Sentencia *)malloc(sizeof(Sentencia));
    if (nueva_sentencia == NULL){
        perror("Error al asignar memoria para la nueva sentencia");
        return;
    }
    nueva_sentencia->tipo = strdup(tipo);
    nueva_sentencia->linea = linea;
    nueva_sentencia->columna = columna;
    encolar(sentencias, nueva_sentencia);
}
void encolar_sintactica_no_reconocida(char *cadena, int linea){
    SintacticaNoReconocida *nueva_sintactica = (SintacticaNoReconocida *)malloc(sizeof(SintacticaNoReconocida));
    if (nueva_sintactica == NULL){
        perror("Error al asignar memoria para la nueva sintáctica no reconocida");
        return;
    }
    nueva_sintactica->cadena = strdup(cadena);
    nueva_sintactica->linea = linea;
    encolar(sintacticas_no_reconocidas, nueva_sintactica);
}
void encolar_cadena_no_reconocida(char *cadena, int linea, int columna){
    CadenaNoReconocida *nueva_cadena = (CadenaNoReconocida *)malloc(sizeof(CadenaNoReconocida));
    if (nueva_cadena == NULL){
        perror("Error al asignar memoria para la nueva cadena no reconocida");
        return;
    }
    nueva_cadena->cadena = strdup(cadena);
    nueva_cadena->linea = linea;
    nueva_cadena->columna = columna;
    encolar(cadenas_no_reconocidas, nueva_cadena);
    free(cadena);
}

/*-------- Liberar Memoria --------*/
void liberar_memoria(){
    liberar_cola(variables);
    liberar_cola(funciones);
    liberar_cola(sentencias);
    liberar_cola(sintacticas_no_reconocidas);
    liberar_cola(cadenas_no_reconocidas);
}
void liberar_cola(Cola *cola){
    Nodo *actual = cola->primero;
    while (actual != NULL){
        Nodo *temp = actual;
        actual = actual->sig;
        cola->destructor(temp->dato);
    }
    free(cola);
}
void liberar_variable(void *var){
    Variable *variable = (Variable *)var;
    free(variable->nombre);
    free(variable->tipo);
    free(variable);
}
void liberar_funcion(void *func){
    Funcion *funcion = (Funcion *)func;
    free(funcion->nombre);
    free(funcion->tipo);
    free(funcion->parametros);
    free(funcion->retorno);
    free(funcion);
}
void liberar_sentencia(void *sent){
    Sentencia *sentencia = (Sentencia *)sent;
    free(sentencia->tipo);
    free(sentencia);
}
void liberar_sintactica_no_reconocida(void *sint){
    SintacticaNoReconocida *sintactica = (SintacticaNoReconocida *)sint;
    free(sintactica->cadena);
    free(sintactica);
}
void liberar_cadena_no_reconocida(void *cad){
    CadenaNoReconocida *cadena = (CadenaNoReconocida *)cad;
    free(cadena->cadena);
    free(cadena);
}

// Ordenar sentencias
void ordenar_sentencias(){
    if (sentencias == NULL || sentencias->primero == NULL || sentencias->cant <= 1){
        return; // No hay nada que ordenar
    }
    
    int intercambio;
    do {
        intercambio = 0;
        Nodo *actual = sentencias->primero;
        
        while (actual != NULL && actual->sig != NULL){
            Sentencia *sent_actual = (Sentencia *)actual->dato;
            Sentencia *sent_siguiente = (Sentencia *)actual->sig->dato;
            
            // Comparar primero por línea, luego por columna
            int debe_intercambiar = 0;
            if (sent_actual->linea > sent_siguiente->linea){
                debe_intercambiar = 1;
            } else if (sent_actual->linea == sent_siguiente->linea && 
                      sent_actual->columna > sent_siguiente->columna){
                debe_intercambiar = 1;
            }
            
            if (debe_intercambiar){
                // Intercambiar los datos de los nodos
                void *temp = actual->dato;
                actual->dato = actual->sig->dato;
                actual->sig->dato = temp;
                intercambio = 1;
            }
            
            actual = actual->sig;
        }
    } while (intercambio);
}