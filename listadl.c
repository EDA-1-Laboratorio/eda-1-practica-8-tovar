#include "listadlc.h"

dllcircular *crear_elemento_c(DATO dato) {
    dllcircular *nuevo = (dllcircular *)malloc(sizeof(dllcircular));
    if (nuevo == NULL)
        return NULL;
    nuevo->dato      = dato;
    nuevo->previo    = NULL;
    nuevo->siguiente = NULL;
    return nuevo;
}

ListaDLC *crear_lista_c(void) {
    ListaDLC *lista = (ListaDLC *)malloc(sizeof(ListaDLC));
    if (lista == NULL)
        return NULL;
    lista->cabeza   = NULL;
    lista->longitud = 0;
    return lista;
}

void insertar_inicio_c(ListaDLC *lista, DATO dato) {
    dllcircular *nuevo = crear_elemento_c(dato);
    if (nuevo == NULL)
        return;
    if (lista->cabeza == NULL) {
        nuevo->siguiente = nuevo;
        nuevo->previo    = nuevo;
        lista->cabeza    = nuevo;
    } else {
        dllcircular *cola = lista->cabeza->previo;
        nuevo->siguiente        = lista->cabeza;
        nuevo->previo           = cola;
        cola->siguiente         = nuevo;
        lista->cabeza->previo   = nuevo;
        lista->cabeza           = nuevo;
    }
    lista->longitud++;
}

void insertar_final_c(ListaDLC *lista, DATO dato) {
    dllcircular *nuevo = crear_elemento_c(dato);
    if (nuevo == NULL)
        return;
    if (lista->cabeza == NULL) {
        nuevo->siguiente = nuevo;
        nuevo->previo    = nuevo;
        lista->cabeza    = nuevo;
    } else {
        dllcircular *cola = lista->cabeza->previo;
        nuevo->siguiente      = lista->cabeza;
        nuevo->previo         = cola;
        cola->siguiente       = nuevo;
        lista->cabeza->previo = nuevo;
    }
    lista->longitud++;
}

void insertar_en_posicion_c(ListaDLC *lista, DATO dato, int posicion) {
    if (posicion < 0 || posicion > lista->longitud)
        return;
    if (posicion == 0) {
        insertar_inicio_c(lista, dato);
        return;
    }
    if (posicion == lista->longitud) {
        insertar_final_c(lista, dato);
        return;
    }
    dllcircular *nuevo = crear_elemento_c(dato);
    if (nuevo == NULL)
        return;
    dllcircular *actual = lista->cabeza;
    for (int i = 0; i < posicion; i++)
        actual = actual->siguiente;
    nuevo->previo              = actual->previo;
    nuevo->siguiente           = actual;
    actual->previo->siguiente  = nuevo;
    actual->previo             = nuevo;
    lista->longitud++;
}

DATO eliminar_inicio_c(ListaDLC *lista) {
    if (lista->cabeza == NULL)
        return -1;
    dllcircular *eliminado = lista->cabeza;
    DATO dato = eliminado->dato;
    if (lista->longitud == 1) {
        lista->cabeza = NULL;
    } else {
        dllcircular *cola = eliminado->previo;
        lista->cabeza         = eliminado->siguiente;
        lista->cabeza->previo = cola;
        cola->siguiente       = lista->cabeza;
    }
    free(eliminado);
    lista->longitud--;
    return dato;
}

DATO eliminar_final_c(ListaDLC *lista) {
    if (lista->cabeza == NULL)
        return -1;
    dllcircular *cola = lista->cabeza->previo;
    DATO dato = cola->dato;
    if (lista->longitud == 1) {
        lista->cabeza = NULL;
    } else {
        cola->previo->siguiente = lista->cabeza;
        lista->cabeza->previo   = cola->previo;
    }
    free(cola);
    lista->longitud--;
    return dato;
}

DATO eliminar_en_posicion_c(ListaDLC *lista, int posicion) {
    if (posicion < 0 || posicion >= lista->longitud)
        return -1;
    if (posicion == 0)
        return eliminar_inicio_c(lista);
    if (posicion == lista->longitud - 1)
        return eliminar_final_c(lista);
    dllcircular *actual = lista->cabeza;
    for (int i = 0; i < posicion; i++)
        actual = actual->siguiente;
    DATO dato = actual->dato;
    actual->previo->siguiente = actual->siguiente;
    actual->siguiente->previo = actual->previo;
    free(actual);
    lista->longitud--;
    return dato;
}

int buscar_c(ListaDLC *lista, DATO dato) {
    if (lista->cabeza == NULL)
        return -1;
    dllcircular *actual = lista->cabeza;
    for (int i = 0; i < lista->longitud; i++) {
        if (actual->dato == dato)
            return i;
        actual = actual->siguiente;
    }
    return -1;
}

DATO obtener_c(ListaDLC *lista, int posicion) {
    if (posicion < 0 || posicion >= lista->longitud)
        return -1;
    dllcircular *actual = lista->cabeza;
    for (int i = 0; i < posicion; i++)
        actual = actual->siguiente;
    return actual->dato;
}

int esta_vacia_c(ListaDLC *lista) {
    return lista->cabeza == NULL;
}

int longitud_c(ListaDLC *lista) {
    return lista->longitud;
}

void imprimir_lista_c(ListaDLC *lista) {
    if (lista->cabeza == NULL) {
        printf("(lista vacía)\n");
        return;
    }
    dllcircular *actual = lista->cabeza;
    for (int i = 0; i < lista->longitud; i++) {
        printf("[%d]", actual->dato);
        if (i < lista->longitud - 1)
            printf(" <-> ");
        actual = actual->siguiente;
    }
    printf(" <-> (cabeza)\n");
}

void imprimir_lista_reversa_c(ListaDLC *lista) {
    if (lista->cabeza == NULL) {
        printf("(lista vacía)\n");
        return;
    }
    dllcircular *actual = lista->cabeza->previo;
    for (int i = 0; i < lista->longitud; i++) {
        printf("[%d]", actual->dato);
        if (i < lista->longitud - 1)
            printf(" <-> ");
        actual = actual->previo;
    }
    printf(" <-> (cola)\n");
}

void liberar_lista_c(ListaDLC *lista) {
    if (lista->cabeza == NULL) {
        free(lista);
        return;
    }
    dllcircular *actual = lista->cabeza;
    for (int i = 0; i < lista->longitud; i++) {
        dllcircular *siguiente = actual->siguiente;
        free(actual);
        actual = siguiente;
    }
    free(lista);
}
//La extensión de la definición de la estructura respecto a la lista doblemente ligada simple consiste en eliminar 
los valores NULL en los extremos de la cadena: en la lista circular, el puntero siguiente del último nodo apunta de 
regreso a la cabeza de la lista, y el puntero previo de la cabeza apunta al último nodo, formando así un ciclo cerrado. 
Esto implica que ya no existe un nodo terminal reconocible por NULL, por lo que el recorrido y las operaciones de 
inserción/eliminación deben controlarse mediante el contador de longitud o comparando con la dirección de la cabeza, 
en lugar de verificar si el puntero es NULL la consecuecia práctica es que desde cualquier nodo es posible 
recorrer la lista completa en ambas direcciones sin necesidad de regresar explícitamente al inicio.//


