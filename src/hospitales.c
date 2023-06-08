#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "src/hash.c"
#include "src/tp1.c"


#define MAX_LONGITUD 20

typedef struct hospitales {
    hash_t *hospitales
    size_t cantidad; 
} hospitales_t; 


hospitales_t *hospitales_crear()
{
    hospitales_t *hospitales_nuevo = malloc(1*sizeof(hospitales_t)); 

    hospitales_nuevo->hospitales = hash_crear(3); 
    hospitales->tamanio = 0; 

    return hospitales_nuevo; 
}

char *hospitales_cargar_hospital(hospitales_t *hospital)
{
    printf("Ingrese el nombre del archivo: ");
    
    char nombre_archivo[MAX_LONGITUD]; 
    fgets(nombre_archivo, MAX_LONGITUD, stdin); 
    

}


void hospitales_destruir(hospitales_t *hospital)
{
    hash_destruir(hospital->hospitales); 
    free(hospital); 
}