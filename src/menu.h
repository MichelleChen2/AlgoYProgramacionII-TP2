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
    hash_t *opciones;  // CLAVE: Símbolo VALOR: Nombre completo de la opción
    char *seleccion;
    char *salir;  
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

/* Recibe un menu, un string de símbolo y un string del nombre completo de la opción
 * 
 * Devuelve un menu si se pudo agregar la nueva opción y devuelve NULL si hubo algún
 * error. */
menu_t *menu_opcion_agregar(menu_t *menu, char *simbolo, char *nombre_completo);

/* Recibe un menu y una opción y carga la opción dada en la variable de selección
 * del menu pasado */
void menu_seleccion_cargar(menu_t *menu, char *opcion);

/* Recibe un menu y un string elegida para ser la opción de salir
 * carga la opción elegida en la variable salir*/
void menu_salir_cargar(menu_t *menu, char *opcion_salir);

/* Recibe un menu y devuelve la cadena elegida para 
 * ser la operación de salida. */
char *menu_salir(menu_t *menu);

 /* Recibe un menú y un símbolo del tipo de dato string
  * y evalúa si el menú contiene esa opción.
  * 
  * Devuelve true si la contiene y false si no o si
  * hubo algún error. */
bool menu_contiene(menu_t *menu, char *simbolo);

/* Recibe un menu y recorre cada una de las opciones del menu y los imprime por
 * consola dándeles el formato especificado. */
void menu_imprimir(menu_t *menu);

/* Destruye el menu liberando la la memoria pedida. */
void menu_destruir(menu_t *menu); 

#endif /* __MENU_H__ */