#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "src/hash.h"
#include "src/tp1.h"
#include "src/menu.h"
#include "src/hospitales.h"
#include "src/interaccion.h"

#define MAX_LONGITUD 20


int main()
{
    cartel_bienvenido_imprimir(); 
    char *simbolos[] = {SALIR, AYUDA, CARGAR_HOSPITAL, ESTADO_HOSPITALES}; 
    char *nombres_opciones[] = {"salir", "ayuda", "cargar hospital", "estado hospitales"}; 
    size_t cantidad_principal = 4; 
    menu_t *menu_principal = menu_crear(simbolos, nombres_opciones, cantidad_principal); 
    menu_imprimir(menu_principal); 

    hospitales_t *hospital = hospitales_crear(); 

    input_usuario(menu_principal); 
    interaccion(menu_principal); 

    menu_destruir(menu_principal);
    hospitales_destruir(hospital);  
	//Crear menu
	//Mostrar menu
	//Interactuar con el usuario
	//Liberar memoria

	return 0;
}
