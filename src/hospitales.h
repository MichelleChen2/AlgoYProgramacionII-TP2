#ifndef __HOSPITALES_H__
#define __HOSPITALES_H__

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>

#include "hash.h"
#include "lista.h"
#include "pokemon.h"
#include "pokemon_privado.h"
#include "tp1.h"


#define MAX_LONGITUD 50


typedef struct hospitales {
    hash_t *archivos_hospitales;
    hash_t *hospitales;  
    size_t cantidad; 
    lista_t *activos; 
    lista_t *nombres_archivos; 
} hospitales_t; 

 /* Crea un "hospitales" resevando memoria necesaria.
  * Devuelve NULL en caso de no poder crearlo*/
hospitales_t *hospitales_crear();

/* Recibe un "hospitales" y devuelve un "hospitales" 
 * Pide por consola el nombre del archivo para cargar. 
 *
 * Intenta crear un hospital con el nombre del archivo ingresado
 * 
 * Si falla la creación del hospital, resetea la memoria y pide 
 * de nuevo por consola el nombre del archivo
 * 
 * Si el archivo ya existe, libera la memoria pedida y devuelve
 * el "hospitales" original
 * 
 * Si se pudo crear el hospital y el nombre del archivo también 
 * es nuevo, se carga el nombre del archivo, el hospital creado
 * y el número correspondiete al arhivo a "hospitales". Se 
 * incrementa la cantidad de hospitales en 1.
 * Se devuelve el hospital con el nuevo archivo cargo. */
hospitales_t *hospitales_cargar_hospital(hospitales_t *hospital);

/* Pide por consola el número asociado al archivo que desea procesar.
 * 
 * Pide memoria para guardar el número ingresado en forma de string.
 * 
 * Si lo que ingresó el usuario coincide con la operación SALIR, 
 * libera la memroria pedida y devuelve NULL. 
 * 
 * Sino devuelve la cadena de número ingresado. */
char *archivo_pedir();

/* Limpia el buffer de stdin */
void buffer_stdin_limpiar(); 

/* Recibe un "hospitales" y un string del número del archivo a procesar.
 * 
 * Si el archivo no está cargado o ya está activo devuelve false. 
 * 
 * Si el archivo está cargado, pero no está en la lista de activos
 * se inserta el string de número del archivo en la lista de activos
 * y se devuelve true. */
bool hospitales_activar(hospitales_t *hospital, char *numero);

/* Recibe un "hospitales" y recorrer cada uno de los pares
 * <numero, nombre_archivo> e imprime cada uno de los pares
 * por consola, si el archivo está activo se imprime con
 * una 'A'" */
void lista_hospitales_estado_activo_imprimir(hospitales_t *hospital);

/* Muestra los nombres de los pokemones de un hospital activo.
 * 
 * Si el hospital no está en la lista de los activos, no se imprime. 
 * 
 * Si el hospital está activo, se busca el hospital guardado y se 
 * recorre por todos los pokemones del hospita imprimiendo el nombre
 * de cada uno. */
void nombres_pokemones_mostrar(hospitales_t *hospital, char *numero_hospital);

/* Muestra los datos detallados de cada pokemon de un hospital. 
 * <ID>,<NOMBRE>,<SALUD>,<NOMBRE ENTRENADOR> 
 * 
 * Si el hospital no está activo no realiza nada. 
 * Se obtiene el hospital y se recorre cada pokemon del hospital imprimiendo
 * sus datos. */
void datos_pokemones_mostrar(hospitales_t *hospital, char *numero_hospital);

/* Destruye un hospital activo. Si el hospital no está activo no se realiza
 * nada. 
 
 * Si el hospital está activo, se destruye el hospital eliminando todo el 
 * nombre del archivo, el hospital asociado y su número asociado en la lista
 * de los hospitales activos. */
void hospital_activo_destruir(hospitales_t *hospital, char *numero_hospital);

/* Se destruye "hospitales" liberando la memoria reservada para cada uno 
 * de los componentes. */
void hospitales_destruir(hospitales_t *hospital); 

#endif /* __HOSPITALES_H__ */