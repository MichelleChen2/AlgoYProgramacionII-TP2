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
    if (!simbolos || !nombres_opciones)
        return NULL; 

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
    menu->salir = calloc(MAX_LONGITUD, sizeof(char)); 

    if (!menu->seleccion || !menu->salir)
        return NULL; 

    return menu; 
}

menu_t *menu_opcion_agregar(menu_t *menu, char *simbolo, char *nombre_completo)
{
    if (!menu || !simbolo || !nombre_completo)
        return NULL; 
    
    hash_insertar(menu->opciones, simbolo, nombre_completo, NULL); 
    return menu; 
}

void menu_seleccion_cargar(menu_t *menu, char *opcion)
{
    if (!menu || !opcion)
        return; 
    strcpy(menu->seleccion, opcion); 
}

void menu_salir_cargar(menu_t *menu, char *opcion_salir) 
{
    if (!menu || !opcion_salir)
        return;   
    strcpy(menu->salir, opcion_salir); 
}

char *menu_salir(menu_t *menu) 
{
    if (!menu || !menu->salir)
        return NULL; 
    return menu->salir; 
}

bool menu_contiene(menu_t *menu, char *simbolo)
{
    if (!menu || !simbolo)
        return false; 
    
    return hash_contiene(menu->opciones, simbolo); 
}

/* Función auxiliar utilizada por "menu_imprimir" en "hash_con_cada_clave"
 * que aplica la función "opciones_imprimir" para mostrar las opciones cargadas
 * en el menu */
bool opciones_imprimir(const char *nombre_opcion, void *simbolo, void *aux) {
    char *s = (char *) simbolo; 

    puts("        +--------------------------------------+"); 
    printf("         %-20s            \n", s); 
    puts("        +--------------------------------------+");  
    return true; 
}

void menu_imprimir(menu_t *menu)
{
    if (!menu)
        return; 
        
    hash_con_cada_clave(menu->opciones, opciones_imprimir, NULL); 
}

void menu_destruir(menu_t *menu)
{
    if (!menu)
        return; 

    hash_destruir(menu->opciones); 
    free(menu->salir); 
    free(menu->seleccion); 
    free(menu); 
}