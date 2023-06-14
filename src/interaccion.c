#include "interaccion.h"


bool interaccion(menu_t *menu, hospitales_t *hospital)
{
    if (!menu || !hospital)
        return false; 

    if (strcmp(menu->seleccion, AYUDA) == 0) {
            abreviaciones_opciones(); 

    } else if (strcmp(menu->seleccion, CARGAR_HOSPITAL) == 0) {

        hospitales_t *hospital_aux = hospitales_cargar_hospital(hospital); 

        if (!hospital_aux)
            return false; 

        hospital = hospital_aux;
        lista_hospitales_estado_activo_imprimir(hospital);  

    } else if (strcmp(menu->seleccion, ESTADO_HOSPITALES) == 0) {

        lista_hospitales_estado_activo_imprimir(hospital); 

    } else if (strcmp(menu->seleccion, ACTIVAR_HOSPITAL) == 0) {
 
        char *numero_archivo = archivo_pedir();

        if (!numero_archivo) 
            return false; 

        bool exito = hospitales_activar(hospital, numero_archivo); 
        if (!exito) {
            printf("El número de identificación para el hospital no es válido.\n"); 
            return true;
        }
        lista_hospitales_estado_activo_imprimir(hospital);

    } else if (strcmp(menu->seleccion, MOSTRAR_LISTADO_NOMBRES_POKEMONES) == 0) {
        char *numero_archivo = archivo_pedir(); 

        if (!numero_archivo)
            return false; 

        nombres_pokemones_mostrar(hospital, numero_archivo);
        free(numero_archivo); 

    } else if (strcmp(menu->seleccion, MOSTRAR_LISTADO_POKEMONES) == 0) {
        char *numero_archivo = archivo_pedir(); 

        if (!numero_archivo)
            return false; 

        datos_pokemones_mostrar(hospital, numero_archivo); 
        free(numero_archivo); 
        
    } else if (strcmp(menu->seleccion, DESTRUIR_HOSPITAL_ACTIVO) == 0) {
        char *numero_archivo = archivo_pedir(); 

        if (!numero_archivo)
            return false; 

        hospital_activo_destruir(hospital, numero_archivo); 
        free(numero_archivo); 
    }
    return true; 
}

bool continuar()
{
    char *opcion = calloc(MAX_LONGITUD, sizeof(char));

    if (!opcion)
        return false; 

    fgets(opcion, MAX_LONGITUD, stdin);

    size_t longitud = strlen(opcion);
    if (longitud > 0 && opcion[longitud - 1] == '\n') {
        opcion[longitud - 1] = '\0'; 
    }

    for (size_t i = 0; opcion[i] != '\0'; i++) {
        opcion[i] = (char) tolower(opcion[i]); 
    }

    if (strcmp(opcion, SALIR) == 0)  {
        free(opcion); 
        return false; 
    }
    free(opcion); 
    return true; 

}


void input_usuario(menu_t *menu_principal, menu_t *menu_hospital)
{
    printf("Ingrese la operación elegida: ");
    
    char *opcion = calloc(MAX_LONGITUD, sizeof(char));

    if (!opcion)
        return; 

    while (true) {

        fgets(opcion, MAX_LONGITUD, stdin);

        size_t longitud = strlen(opcion);
        if (longitud > 0 && opcion[longitud - 1] == '\n') {
            opcion[longitud - 1] = '\0'; 
        }

        for (size_t i = 0; opcion[i] != '\0'; i++) {
            opcion[i] = (char) tolower(opcion[i]); 
        }

        if (hash_contiene(menu_principal->opciones, opcion)) {
            strcpy(menu_principal->seleccion, opcion); 
            free(opcion); 
            break; 
        } else if (menu_hospital && (strcmp(opcion, SALIR) == 0 || hash_contiene(menu_hospital->opciones, opcion))) {
            strcpy(menu_hospital->seleccion, opcion); 
            free(opcion); 
            break; 
        } 
        else {
            printf("La operación elegida no es válida. Intente nuevamente: "); 
        }
    }
}


