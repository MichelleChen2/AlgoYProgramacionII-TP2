#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "src/hash.c"
#include "src/tp1.c"
#include "src/menu.c"


void interaccion(menu_t *menu, bool **salir)
{
    if (menu->seleccion == SALIR) {

    } else if (menu->seleccion == AYUDA) {

    } else if (menu->seleccion == CARGAR_HOSPITAL) {

    } else if (menu->seleccion == ESTADO_HOSPITALES) {

    } else if (menu->seleccion == ACTIVAR_HOSPITAL) {
    
    } else if (menu->seleccion == MOSTRAR_LISTADO_NOMBRES_POKEMONES) {

    } else if (menu->seleccion == MOSTRAR_LISTADO_POKEMONES) {

    } else {

    }
  
}


void input_usuario(menu_t *menu)
{
    printf("Ingrese la operación elegida: ");
    
    char *opcion = calloc(2, sizeof(char));
    while (true) {
        scanf("%s", opcion); 
        if (hash_contiene(menu->opciones, opcion)) {
            menu->seleccion = opcion; 
            break; 
        } else {
            printf("La operación elegida no es válida. Intente nuevamente: "); 
        }
    }
   free(opcion);  
}
