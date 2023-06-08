#ifndef __MENU_H__
#define __MENU_H__

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stddef.h>

#include "hash.h"
#include "tp1.h"

#define SALIR "s"
#define AYUDA "h"
#define CARGAR_HOSPITAL "c"
#define ESTADO_HOSPITALES "e"
#define ACTIVAR_HOSPITAL "a"
#define MOSTRAR_LISTADO_NOMBRES_POKEMONES "m"
#define MOSTRAR_LISTADO_POKEMONES "l"
#define DESTRUIR_HOSPITAL_ACTIVO "d"

typedef struct menu{
    hash_t *opciones; 
    char *seleccion; 
} menu_t; 

void cartel_bienvenido_imprimir();
menu_t *menu_crear(char **simbolos, char **nombres_opciones, size_t cantidad);
bool opciones_imprimir(const char *clave, void *valor, void *aux);
void menu_imprimir(menu_t *menu);
void menu_destruir(menu_t *menu); 

#endif /* __MENU_H__ */