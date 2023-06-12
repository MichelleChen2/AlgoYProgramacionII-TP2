#include "menu.h"

#define MAX_LONGITUD 50

void cartel_bienvenido_imprimir()
{
    puts("   =============================================");
    puts("      ¡ BIENVENIDOS al HOSPITAL DE POKEMONES !    ");
    puts("   =============================================");
    puts("");
}

void cartel_operaciones()
{
    puts("              ======================");
    puts("                    OPERACIONES   ");
    puts("              ======================");
}

void instrucciones()
{
    puts("-------------------------------------------------------");
    puts("* Este programa permite crear hospitales de pokemones *");
    puts("* a partir del archivo cargado. Para manipular un     *");
    puts("* hospital se debe primero activar el hospital        *");
    puts("* que desea manipular.                                *");
    puts("*                                                     *");
    puts("* Cada hospital cargado tiene un número asociado,     *");
    puts("* para elegir el hospital al cual aplicarle una       *");
    puts("* función se debe elegir el número asociado al        *");
    puts("* hospital activo                                     *");
    puts("-------------------------------------------------------");
}

void abreviaciones_opciones()
{
    puts("Para elegir la operación desea se debe ingresar: "); 
    puts("      s - Salir"); 
    puts("      h - Ayuda"); 
    puts("      c - Cargar un hospital ingresando el nombre del archivo");
    puts("      e - Estado de todos los hospitales cargados");
    puts("      a - Activar algún hospital ya cargado");
    puts(""); 
    puts("      Operaciones para hospital activo: ");
    puts("      m - Mostrar un listado con todos los nombres de los pokemones");
    puts("      l - Mostrar un listado con todos los detalles de los pokemones");
    puts("      d - Destruir un hospital activo");
}

void enter()
{
    puts("||  PRESIONE s PARA SALIR / OTRAS LETRAS CUALESQUIEAR PAR CONTINUAR ||"); 
}



void abreviaciones_cortas_opciones()
{
    puts("s: salir  h: ayuda   c: cargar hospital   e: estado hospitales    a: activar"); 
    puts("m: mostrar nombres pokemones   l: mostrar pokemones   d: destruir hospital activo"); 
}

menu_t *menu_crear(char **simbolos, char **nombres_opciones, size_t cantidad)
{
    menu_t *menu = malloc(1*sizeof(menu_t)); 

    if (!menu)
        return NULL; 

    menu->opciones = hash_crear(cantidad*2);

    if (!menu->opciones)
        return NULL; 

    void **anterior = NULL; 

    for (size_t i = 0; i < cantidad; i++) {
        menu->opciones = hash_insertar(menu->opciones, simbolos[i], nombres_opciones[i], anterior);  
    }
    menu->seleccion = calloc(MAX_LONGITUD, sizeof(char)); 

    if (!menu->seleccion)
        return NULL; 

    return menu; 
}

bool opciones_imprimir(const char *nombre_opcion, void *simbolo, void *aux) {
    char *s = (char *) simbolo; 

    puts("        +--------------------------------------+"); 
    printf("         %-20s            \n", s); 
    puts("        +--------------------------------------+");  
    return true; 
}

void menu_imprimir(menu_t *menu)
{
    hash_con_cada_clave(menu->opciones, opciones_imprimir, NULL); 
}

void menu_destruir(menu_t *menu)
{
    hash_destruir(menu->opciones); 
    free(menu->seleccion); 
    free(menu); 
}