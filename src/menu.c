#include "menu.h"

void cartel_bienvenido_imprimir()
{
    puts("==============================================");
    puts("  ¡ BIENVENIDOS al HOSPITAL DE POKEMONES !    ");
    puts("==============================================");
    puts("");
}

menu_t *menu_crear(char **simbolos, char **nombres_opciones, size_t cantidad)
{
    menu_t *menu = malloc(1*sizeof(menu_t)); 

    menu->opciones = hash_crear(cantidad);
    void **anterior = NULL; 

    for (size_t i = 0; i < cantidad; i++) {
        menu->opciones = hash_insertar(menu->opciones, simbolos[i], nombres_opciones[i], anterior); 

        if (!menu)
            return NULL; 
    }
    menu->seleccion = NULL; 
    return menu; 
}

bool opciones_imprimir(const char *clave, void *valor, void *aux) {
    char *v = (char *) valor; 
    puts("        ------------------------"); 
    printf("        |   %-20s|\n", v); 
    puts("        ------------------------");  
    return true; 
}

void menu_imprimir(menu_t *menu)
{
    hash_con_cada_clave(menu->opciones, opciones_imprimir, NULL); 
}

void menu_destruir(menu_t *menu)
{
    hash_destruir(menu->opciones); 
    free(menu); 
}