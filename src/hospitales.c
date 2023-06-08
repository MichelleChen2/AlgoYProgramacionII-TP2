#include "hospitales.h"


hospitales_t *hospitales_crear()
{
    hospitales_t *hospitales_nuevo = malloc(1*sizeof(hospitales_t)); 

    hospitales_nuevo->hospitales = hash_crear(3); 
    hospitales_nuevo->cantidad = 0; 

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