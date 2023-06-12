#ifndef __MENU_H__
#define __MENU_H__

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stddef.h>

#include "hash.h"
#include "lista.h"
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

 /* Muestra la frase de bienenevenida por consola. */
void cartel_bienvenido_imprimir();

/* Muestra el cartel de "OPERACIONES" por consola. */
void cartel_operaciones();

/* Muestra las instrucciones de uso del programa por consola. */
void instrucciones();

/* Muestra una lista de las operaciones permitidas por el programa
 * dando una breve explicación de cada una. */
void abreviaciones_opciones();

/* Muestra una lista de las operaciones permitidas pero con una abreviación
 * más corta. */
void abreviaciones_cortas_opciones();

/* Muestra un cartel por consola para instruir al usuario cómo comenzar 
 * con el programa. */
void enter();

/* Recibe un puntero a un vector de cadena de símbolos y un puntero a un vector
 * de cadena con los nombres completos asociados a cada símobolo. Y recibe la 
 * cantidad de símbolos.
 * 
 * Crea un menu pidiendo memoria para los símoblos con sus nombres asociados. 
 * Si falla la creación devuelve NULL, sino devuelve el menu creado. 
*/
menu_t *menu_crear(char **simbolos, char **nombres_opciones, size_t cantidad);

/* Recibe un menu y recorre cada una de las opciones del menu y los imprime por
 * consola dándeles el formato especificado. */
void menu_imprimir(menu_t *menu);

/* Destruye el menu liberando la la memoria pedida. */
void menu_destruir(menu_t *menu); 

#endif /* __MENU_H__ */