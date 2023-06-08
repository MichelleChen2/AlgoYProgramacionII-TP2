#ifndef __HOSPITALES_H__
#define __HOSPITALES_H__

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>

#include "hash.h"
#include "tp1.c"


#define MAX_LONGITUD 20

typedef struct hospitales {
    hash_t *hospitales;
    size_t cantidad; 
} hospitales_t; 

hospitales_t *hospitales_crear();
char *hospitales_cargar_hospital(hospitales_t *hospital);
void hospitales_destruir(hospitales_t *hospital); 

#endif /* __HOSPITALES_H__ */