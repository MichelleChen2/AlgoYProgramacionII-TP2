#include "interaccion.h"

#define INPUT_NOMBRE_ARCHIVO "Ingrese el nombre del archivo (ej. ejemplos/hospital1.txt) : "
#define INPUT_NUMERO_ARCHIVO "Ingrese el número asociado al archivo: " 
#define INPUT_OPERACION "Ingrese la operación elegida: "
#define ERROR_OPERACION_INVALIDA "La operación elegida es inválida. Intente nuevamente: "
#define ERROR_NUMERO_HOSPITAL_INVALIDO "El número ingresado es inválido."
#define ERROR_ARCHIVO_EXISTENTE "El archivo ya existe."
#define ERROR_ARCHIVO_INEXISTENTE "El archivo no existe. "
#define ERROR_NOMBRE_ARCHIVO "El nombre del archivo ingresado no es válido."
#define ERROR_ARCHIVO_ACTIVO "El archivo ya está activo. "
#define ERROR_ARCHIVO_NO_ACTIVO "El archivo hospital elegido no está activo."


char *usuario_pedir(menu_t *menu)
{
    char *archivo = calloc(MAX_LONGITUD, sizeof(char)); 

    if (!archivo)
        return NULL; 

    fgets(archivo, MAX_LONGITUD, stdin);

    size_t longitud = strlen(archivo);
    if (longitud > 0 && archivo[longitud - 1] == '\n') {
            archivo[longitud - 1] = '\0'; 
    }

    for (size_t i = 0; archivo[i] != '\0'; i++) {
        archivo[i] = (char) tolower(archivo[i]); 
    }

    if (strcmp(archivo, menu_salir(menu)) == 0) {
        free(archivo);
        return NULL; 
    }

    return archivo; 
}


bool interaccion(menu_t *menu, hospitales_t *hospital)
{
    if (!menu || !hospital)
        return false; 

    if (strcmp(menu->seleccion, AYUDA) == 0) {
            abreviaciones_opciones(); 

    } else if (strcmp(menu->seleccion, CARGAR_HOSPITAL) == 0) {

        printf(INPUT_NOMBRE_ARCHIVO); 
        char *nombre_archivo = usuario_pedir(menu);

        if (!nombre_archivo)
            return false; 

        size_t cantidad_antes_cargar = hospital->cantidad; 
        hospitales_t *hospital_aux = hospitales_cargar_hospital(hospital, nombre_archivo); 

        if (!hospital_aux) {
            puts(ERROR_NOMBRE_ARCHIVO); 
            free(nombre_archivo); 
            return true; 
        }

        hospital = hospital_aux;
        if (hospital->cantidad == cantidad_antes_cargar) {
            puts(ERROR_ARCHIVO_EXISTENTE);
            free(nombre_archivo); 
            return true; 
        }

        lista_hospitales_estados_imprimir(hospital); 

    } else if (strcmp(menu->seleccion, ESTADO_HOSPITALES) == 0) {

        lista_hospitales_estados_imprimir(hospital); 

    } else if (strcmp(menu->seleccion, ACTIVAR_HOSPITAL) == 0) {

        printf(INPUT_NUMERO_ARCHIVO); 
        char *numero_archivo = usuario_pedir(menu);

        if (!numero_archivo) 
            return false; 

        bool existencia = hospitales_verificar_existencia(hospital, NULL, numero_archivo); 

        if (!existencia) {
            free(numero_archivo); 
            puts(ERROR_ARCHIVO_INEXISTENTE); 
            return true; 
        }

        bool activo = hospitales_activo(hospital, numero_archivo); 

        if (activo) {
            free(numero_archivo); 
            puts(ERROR_ARCHIVO_ACTIVO); 
            return true; 
        }

        bool exito = hospitales_activar(hospital, numero_archivo); 

        if (!exito) {
            free(numero_archivo); 
            puts(ERROR_NUMERO_HOSPITAL_INVALIDO); 
            return true;
        }
        lista_hospitales_estados_imprimir(hospital);

    } else if (strcmp(menu->seleccion, MOSTRAR_LISTADO_NOMBRES_POKEMONES) == 0) {

        printf(INPUT_NUMERO_ARCHIVO); 
        char *numero_archivo = usuario_pedir(menu); 

        if (!numero_archivo) 
            return false; 

        bool existencia = hospitales_verificar_existencia(hospital, NULL, numero_archivo); 

        if (!existencia) {
            free(numero_archivo); 
            puts(ERROR_ARCHIVO_INEXISTENTE); 
            return true; 
        }

        bool mostrar = nombres_pokemones_mostrar(hospital, numero_archivo);

        if (!mostrar)
            puts(ERROR_ARCHIVO_NO_ACTIVO); 

        free(numero_archivo); 

    } else if (strcmp(menu->seleccion, MOSTRAR_LISTADO_POKEMONES) == 0) {

        printf(INPUT_NUMERO_ARCHIVO); 
        char *numero_archivo = usuario_pedir(menu); 

        if (!numero_archivo)
            return false; 

        bool existencia = hospitales_verificar_existencia(hospital, NULL, numero_archivo); 

        if (!existencia) {
            free(numero_archivo); 
            puts(ERROR_ARCHIVO_INEXISTENTE); 
            return true; 
        }

        bool mostrar = datos_pokemones_mostrar(hospital, numero_archivo); 

        if (!mostrar) 
            puts(ERROR_ARCHIVO_NO_ACTIVO);
        free(numero_archivo); 
        
    } else if (strcmp(menu->seleccion, DESTRUIR_HOSPITAL_ACTIVO) == 0) {

        printf(INPUT_NUMERO_ARCHIVO);
        char *numero_archivo = usuario_pedir(menu); 

        if (!numero_archivo) 
            return false; 

        bool existencia = hospitales_verificar_existencia(hospital, NULL, numero_archivo); 

        if (!existencia) {
            free(numero_archivo); 
            puts(ERROR_ARCHIVO_INEXISTENTE); 
            return true; 
        }

        bool destruir = hospital_activo_destruir(hospital, numero_archivo); 

        if (!destruir) 
            puts(ERROR_ARCHIVO_NO_ACTIVO);
        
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
    printf(INPUT_OPERACION);
    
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

        if (menu_contiene(menu_principal, opcion)) {
            menu_seleccion_cargar(menu_principal, opcion); 
            free(opcion); 
            break; 
        } else if (menu_hospital && (strcmp(opcion, menu_salir(menu_hospital)) == 0 || menu_contiene(menu_hospital, opcion))) {
            menu_seleccion_cargar(menu_hospital, opcion); 
            free(opcion); 
            break; 
        } 
        else {
            printf(ERROR_OPERACION_INVALIDA); 
        }
    }
}


