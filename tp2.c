#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "src/hash.h"
#include "src/tp1.h"
#include "src/pokemon.h"
#include "src/lista.h"
#include "src/menu.h"
#include "src/hospitales.h"
#include "src/interaccion.h"

#define MAX_LONGITUD 50
#define CAPACIDAD_HASH 10
#define CANTIDAD_OPCIONES_PRINCIPAL 4
#define CANTIDAD_OPCIONES_HOSPITAL 4

int main()
{
    cartel_bienvenido_imprimir(); 

    instrucciones(); 
    abreviaciones_opciones(); 
    enter(); 
    bool seguir = continuar(); 

    if (!seguir) 
        return 0; 


    char *simbolos_principal[] = {SALIR, AYUDA, CARGAR_HOSPITAL, ESTADO_HOSPITALES}; 
    char *simbolos_hospital[] = {ACTIVAR_HOSPITAL, MOSTRAR_LISTADO_NOMBRES_POKEMONES, MOSTRAR_LISTADO_POKEMONES, DESTRUIR_HOSPITAL_ACTIVO}; 
    char *nombres_opciones_principal[] = {"salir", "ayuda", "cargar hospital", "estado hospitales"}; 
    char *nombres_opciones_hospital[] = {"activar hospital","mostrar listado de nombres pokemones", "mostrar listado pokemones", "destruir hospital activo"};
    menu_t *menu_principal = menu_crear(simbolos_principal, nombres_opciones_principal, CANTIDAD_OPCIONES_PRINCIPAL); 
    menu_t *menu_hospital = menu_crear(simbolos_hospital, nombres_opciones_hospital, CANTIDAD_OPCIONES_HOSPITAL);

    if (!menu_principal || ! menu_hospital)
        return 0; 


    hospitales_t *hospital = hospitales_crear(CAPACIDAD_HASH); 
    menu_salir_cargar(menu_principal, SALIR); 
    menu_salir_cargar(menu_hospital, SALIR); 

    while (true) {
        cartel_operaciones(); 
        abreviaciones_cortas_opciones(); 
        menu_imprimir(menu_principal);
        if (hash_cantidad(hospital->archivos_hospitales) != 0) {
            menu_imprimir(menu_hospital); 
            input_usuario(menu_principal, menu_hospital); 

        } else {
            input_usuario(menu_principal, NULL);
        }

        if (strcmp(menu_principal->seleccion, menu_salir(menu_principal)) == 0) 
            break; 
    

        bool resultado_principal = interaccion(menu_principal, hospital); 
        bool resultado_hospital = interaccion(menu_hospital, hospital);

        if (!resultado_hospital || !resultado_principal)
            break; 

        memset(menu_hospital->seleccion, 0, MAX_LONGITUD);
        memset(menu_principal->seleccion, 0, MAX_LONGITUD);

    }

    menu_destruir(menu_hospital); 
    menu_destruir(menu_principal);
    hospitales_destruir(hospital);  
	//Crear menu
	//Mostrar menu
	//Interactuar con el usuario
	//Liberar memoria

	return 0;
}
