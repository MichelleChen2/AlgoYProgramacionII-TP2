#ifndef __INTERACCION_H__
#define __INTERACCION_H__

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <ctype.h>

#include "hash.h"
#include "tp1.h"
#include "lista.h"
#include "menu.h"
#include "hospitales.h"

/* Recibe un hospitales y un menu y evalúo la seleccion del 
 * usuario. Dependiendo de la opción elegida llama a las funciones
 * respectivas. */
bool interaccion(menu_t *menu, hospitales_t *hospital);

/* Pide por consola el número asociado al archivo que desea procesar.
 * 
 * Pide memoria para guardar el número ingresado en forma de string.
 * 
 * Si lo que ingresó el usuario coincide con la operación SALIR, 
 * libera la memroria pedida y devuelve NULL. 
 * 
 * Sino devuelve la cadena de número ingresado. */
char *usuario_pedir(menu_t *menu);

/* Devuelve false en caso de que el usuario decide no inicializar el 
 * programa. Devuelve true en caso de que el usuario desea continuar. */
bool continuar();

/* Pide por consola la operación elegida por el usuario, evalúa el 
 * input.
 *
 * Si la operación elegida no está contenida en el menu, se vuelve a
 * pedir que el usuario elija una operación hasta que el usuario ingrese
 * una operación válida. 
 * 
 * Se evalúa primero si la operación está en el menu principal, si está 
 * actualiza la variable selección del menu. Si no está en el principal
 * se evalúa para el menu exclusivamente para cuando haya hospital cargado, 
 * si está incluído en las operaciones para el hospital se actualiza la
 * variable sección del menu del hospital. */
void input_usuario(menu_t *menu_principal, menu_t *menu_hospital);


#endif /* __INTERACCION_H__ */