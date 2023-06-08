#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "src/hash.c"
#include "src/tp1.c"
#include "src/menu.c"
#include "src/hospitales.c"
#include "src/interaccion.c"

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
    interaccion(menu_principal, &salir); 

    menu_destruir(menu_principal);
    hospitales_destruir(hospital);  
	//Crear menu
	//Mostrar menu
	//Interactuar con el usuario
	//Liberar memoria

	return 0;
}
