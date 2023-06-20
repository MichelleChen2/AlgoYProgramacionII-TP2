#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "pa2m.h"

#include "src/hash.h"
#include "src/tp1.h"
#include "src/pokemon.h"
#include "src/lista.h"
#include "src/menu.h"
#include "src/hospitales.h"
#include "src/interaccion.h"

void pruebas_menu()
{
    char *simbolos[] = {"c", "b", "a", "s", "j"}; 
    char *nombres[] = {"comer", "beber", "agarrar", "sentar", "jugar"}; 
    char simbolo[] = "h"; 
    char nombre[] = "ayuda"; 

    menu_t *menu_1 = menu_crear(simbolos, nombres, 5); 
    menu_t *menu_2 = menu_crear(NULL, nombres, 5);
    menu_t *menu_3 = menu_crear(simbolos, NULL, 5);  

    pa2m_afirmar(menu_1 != NULL, "Se crea un menu"); 
    pa2m_afirmar(menu_2 == NULL, "Menu que recibe símbolos NULL devuelve NULL");
    pa2m_afirmar(menu_3 == NULL, "Menu que recibe nombres de símbolos NULL devuelve NULL\n");

    int i; 
    for (i = 0; i < MAX_LONGITUD; i++) {
        if (menu_1->seleccion[i] != 0) {
            break;
        }
    }

    pa2m_afirmar(menu_contiene(menu_1, simbolos[0]) == true, "Menu tiene almacenada la opción cargada");
    pa2m_afirmar(menu_contiene(menu_1, simbolos[1]) == true, "Menu tiene almacenada la opción cargada");
    pa2m_afirmar(menu_contiene(menu_1, simbolos[2]) == true, "Menu tiene almacenada la opción cargada");
    pa2m_afirmar(menu_contiene(menu_1, simbolos[3]) == true, "Menu tiene almacenada la opción cargada");
    pa2m_afirmar(menu_contiene(menu_1, simbolos[4]) == true, "Menu tiene almacenada la opción cargada\n");

    menu_t *menu_aux = menu_opcion_agregar(menu_1, simbolo, nombre); 
    pa2m_afirmar(menu_aux != NULL, "Menu agregar opcion agrega una opción");
    pa2m_afirmar(menu_contiene(menu_1, simbolo) == true, "Menu contiene la nueva opción agregada");

    pa2m_afirmar(i == MAX_LONGITUD, "Seleccion de un menu nuevo es 0");
    menu_seleccion_cargar(menu_1, simbolos[2]); 
    pa2m_afirmar(strcmp(menu_1->seleccion, simbolos[2]) == 0, "Selección tiene almacenada la opción caragada");
    menu_seleccion_cargar(menu_1, simbolos[4]);
    pa2m_afirmar(strcmp(menu_1->seleccion, simbolos[4]) == 0, "Selección tiene almacenada la nueva opción caragada");

    menu_salir_cargar(menu_1, simbolos[3]); 
    pa2m_afirmar(strcmp(menu_salir(menu_1), simbolos[3]) == 0, "Opción salir cargada es la correcta");

    menu_destruir(menu_1); 
}

void pruebas_hospitales()
{
    hospitales_t *hospitales_1 = hospitales_crear(10); 

    char *archivos[] = {"ejemplos/hospital1.txt", "ejemplos/grande.txt", "ejemplos/invalido.txt", "ejemplos/grande2.txt", "ejemplos/grande3.txt"}; 
    char *numeros_archivos[] = {"0", "1", "2", "3"};
    
    char *archivo_1 = calloc(MAX_LONGITUD, sizeof(char)); 
    strcpy(archivo_1, archivos[0]); 

    char *archivo_invalido_1 = calloc(MAX_LONGITUD, sizeof(char)); 
    strcpy(archivo_invalido_1, archivos[2]); 

    char *numero_1 = calloc(MAX_LONGITUD, sizeof(char)); 
    strcpy(numero_1, numeros_archivos[0]); 

    pa2m_afirmar(hospitales_1 != NULL, "Se crea un hospitales");

    bool existencia_archivo_1 = hospitales_verificar_existencia(hospitales_1, archivo_1, NULL); 
    bool existencia_numero_archivo_1 = hospitales_verificar_existencia(hospitales_1, NULL, numeros_archivos[0]);
    pa2m_afirmar(existencia_archivo_1 == false, "Hospitales vacío no tiene ningún nombre de archivo existente");
    pa2m_afirmar(existencia_numero_archivo_1 == false, "Hospitales vacío no tiene ningún número de archivo existente");

    hospitales_cargar_hospital(hospitales_1, archivo_1); 
    bool existencia_archivo_2 = hospitales_verificar_existencia(hospitales_1, archivo_1, NULL);
    pa2m_afirmar(existencia_archivo_2 == true, "Cargo un archivo y el archivo existe en hospitales");
    pa2m_afirmar(hospitales_cantidad_hospitales(hospitales_1) == 1, "Cargo un archivo y la cantidad de hospitales de 1");
    pa2m_afirmar(hospitales_hospital_buscar(hospitales_1, numeros_archivos[0]) != NULL, "Cargo un archivo y encuentro al hospital creado");
    pa2m_afirmar(hospitales_activo(hospitales_1, numeros_archivos[0]) == false, "Cargo un archivo y no está activo");

    hospitales_cargar_hospital(hospitales_1, archivo_1);
    pa2m_afirmar(hospitales_cantidad_hospitales(hospitales_1) == 1, "Cargo el mismo archivo y la cantidad sigue siendo 1");

    hospitales_activar(hospitales_1, numero_1); 
    pa2m_afirmar(hospitales_activo(hospitales_1, numeros_archivos[0]) == true, "Activo el archivo");
    hospital_activo_destruir(hospitales_1, numeros_archivos[0]); 
    pa2m_afirmar(hospitales_hospital_buscar(hospitales_1, numeros_archivos[0]) == NULL, "Busco un archivo activo destruído devuelve NULL");
    pa2m_afirmar(hospitales_cantidad_hospitales(hospitales_1) == 0, "La cantidad de hospitales es 0");
    pa2m_afirmar(hospitales_activo(hospitales_1, numeros_archivos[0]) == false, "El archivo no está activo\n");

    hospitales_t *hospitales = hospitales_cargar_hospital(hospitales_1, archivo_invalido_1);
    bool existencia_archivo_invalido_1 = hospitales_verificar_existencia(hospitales_1, archivo_invalido_1, NULL);
    pa2m_afirmar(hospitales == NULL, "No se puede cargar un archivo inválido");
    pa2m_afirmar(existencia_archivo_invalido_1 == false, "Archivo inválido no existe en hospitales");
    pa2m_afirmar(hospitales_cantidad_hospitales(hospitales_1) == 0, "La cantidad de hospitales sigue siendo 0\n");

    char *archivo_2 = calloc(MAX_LONGITUD, sizeof(char)); 
    strcpy(archivo_2, archivos[1]);

    for (int i = 0; i < 50; i++) {
        hospitales_cargar_hospital(hospitales_1, archivo_2);
    }
    bool existencia_archivo_3 = hospitales_verificar_existencia(hospitales_1, archivo_2, NULL);
    pa2m_afirmar(existencia_archivo_3 == true, "Cargo varias veces el mismo archivo válido y el archivo existe");
    pa2m_afirmar(hospitales_cantidad_hospitales(hospitales_1) == 1, "La cantidad de hospitales es 1\n");

    free(archivo_invalido_1); 
    hospitales_destruir(hospitales_1); 

    hospitales_t *hospitales_2 = hospitales_crear(10); 

    char *archivo_3 = calloc(MAX_LONGITUD, sizeof(char)); 
    strcpy(archivo_3, archivos[0]); 
    char *archivo_4 = calloc(MAX_LONGITUD, sizeof(char)); 
    strcpy(archivo_4, archivos[1]); 
    char *archivo_5 = calloc(MAX_LONGITUD, sizeof(char)); 
    strcpy(archivo_5, archivos[3]); 
    char *archivo_6 = calloc(MAX_LONGITUD, sizeof(char)); 
    strcpy(archivo_6, archivos[4]); 

    char *numero_3 = calloc(MAX_LONGITUD, sizeof(char)); 
    strcpy(numero_3, numeros_archivos[0]); 

    char *numero_4 = calloc(MAX_LONGITUD, sizeof(char)); 
    strcpy(numero_4, numeros_archivos[1]);

    char *numero_5 = calloc(MAX_LONGITUD, sizeof(char)); 
    strcpy(numero_5, numeros_archivos[2]);

    char *numero_6 = calloc(MAX_LONGITUD, sizeof(char)); 
    strcpy(numero_6, numeros_archivos[3]);   

    hospitales_t *h1 = hospitales_cargar_hospital(hospitales_2, archivo_3);
    hospitales_t *h2 = hospitales_cargar_hospital(hospitales_2, archivo_4);
    hospitales_t *h3 = hospitales_cargar_hospital(hospitales_2, archivo_5);
    hospitales_t *h4 = hospitales_cargar_hospital(hospitales_2, archivo_6);

    pa2m_afirmar(h1 && h2 && h3 && h4, "Cargo varios archivos válidos");
    pa2m_afirmar(hospitales_cantidad_hospitales(hospitales_2) == 4, "La cantidad de hospitales es 4");

    bool activar_3 = hospitales_activar(hospitales_2, numero_3); 
    bool activar_4 = hospitales_activar(hospitales_2, numero_4);
    bool activar_5 = hospitales_activar(hospitales_2, numero_5);

    pa2m_afirmar(activar_3 && activar_4 && activar_5, "Activo parte de los hospitales cargados");

    bool activo_3 = hospitales_activo(hospitales_2, numeros_archivos[0]); 
    bool activo_4 = hospitales_activo(hospitales_2, numeros_archivos[1]);
    bool activo_5 = hospitales_activo(hospitales_2, numeros_archivos[2]);
    bool activo_6 = hospitales_activo(hospitales_2, numeros_archivos[3]);   
    pa2m_afirmar(activo_3 && activo_4 && activo_5, "Los hospitales se activaron correctamente");
    pa2m_afirmar(!activo_6, "Hospital no activado no está activo");

    bool destruido_3 = hospital_activo_destruir(hospitales_2, numeros_archivos[0]); 
    bool destruido_4 = hospital_activo_destruir(hospitales_2, numeros_archivos[1]);
    bool destruido_5 = hospital_activo_destruir(hospitales_2, numeros_archivos[2]);
    bool destruido_6 = hospital_activo_destruir(hospitales_2, numeros_archivos[3]);  
    pa2m_afirmar(destruido_3 && destruido_4 && destruido_5, "Se destruyeron todos los hospitales activos correctamente");
    pa2m_afirmar(!destruido_6, "Hospital no activo no puede ser destruido"); 

    hospitales_activar(hospitales_2, numero_6);
    hospital_activo_destruir(hospitales_2, numeros_archivos[3]);  

    hospitales_destruir(hospitales_2); 
}

int main()
{
	pa2m_nuevo_grupo(
		"\n======================== PRUEBAS TP2 ========================");
    
    pa2m_nuevo_grupo("\nPRUEBAS MENU"); 
    pruebas_menu(); 

    pa2m_nuevo_grupo("\nPRUEBAS HOSPITALES");
    pruebas_hospitales(); 


	return pa2m_mostrar_reporte();
}

