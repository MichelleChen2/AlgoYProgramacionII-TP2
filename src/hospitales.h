#ifndef __HOSPITALES_H__
#define __HOSPITALES_H__

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <ctype.h>

#include "hash.h"
#include "lista.h"
#include "pokemon.h"
#include "pokemon_privado.h"
#include "tp1.h"

#define MAX_LONGITUD 50

typedef struct hospitales {
	hash_t *archivos_hospitales; // CLAVE: número archivo VALOR: nombre_archivo
	hash_t *hospitales; // CLAVE: numero archivo VALOR: hospital de pokemones
	size_t cantidad;
	lista_t *activos; // lista de número de archivo activo
	lista_t *nombres_archivos; // lista de nombres de archivos
} hospitales_t;

/* Crea un "hospitales" resevando memoria necesaria.
  * Devuelve NULL en caso de no poder crearlo. 
  *
  * Si la capacidad es menor que 3, la capacidad sería de 3*/
hospitales_t *hospitales_crear(size_t capacidad);

/* Recibe un hospitales, el nombre del archivo o el numero de archivo y devuelve true si el archivo 
 * existe y false si el archivo no existe. */
bool hospitales_verificar_existencia(hospitales_t *hospital,
				     char *nombre_archivo,
				     char *numero_archivo);

/* Recibe un "hospitales" y el nombre del archivo a cargar. Y
 * devuelve un "hospitales". 
 *
 * Intenta crear un hospital con el nombre del archivo ingresado. 
 * 
 * Si falla la creación del hospital devuelve NULL. 
 * 
 * Si el archivo ya existe, libera la memoria pedida y devuelve
 * el "hospitales" original
 * 
 * Si se pudo crear el hospital y el nombre del archivo también 
 * es nuevo, se carga el nombre del archivo, el hospital creado
 * y el número correspondiete al arhivo a "hospitales". Se 
 * incrementa la cantidad de hospitales en 1.
 * Se devuelve el hospital con el nuevo archivo cargo. */
hospitales_t *hospitales_cargar_hospital(hospitales_t *hospital,
					 char *nombre_archivo); // Hubo cambios

/* Reibe un hospitales y un número de archivo.
 *
 * Devuelve true si el número de archivo se encuentra en la lista de los archivos 
 * activos. 
 * 
 * Devuelve false si el número de archivo no se encuentra en la lista de los 
 * archivos activos o si hubo el agún error. */
bool hospitales_activo(hospitales_t *hospital, char *numero_archivo);

/* Recibe un "hospitales" y un número del archivo a procesar.
 * 
 * Si el archivo no está cargado devuelve false. 
 * 
 * Si el archivo está cargado, pero no está en la lista de activos
 * se inserta el número de archivo en la lista de activos
 * y se devuelve true. */
bool hospitales_activar(hospitales_t *hospital, char *numero_archivo);

/* Recibe un hospitales y un número de archivo.
 * 
 * Devuelve un hospital si el archivo está cargado.
 * Devuelve NULL si el hospital no existe o en caso de error. */
hospital_t *hospitales_hospital_buscar(hospitales_t *hospital,
				       char *numero_archivo);

/* Recibe un hospitales y devuelve la cantidad de de hospital
 * cargada. Devuelve 0 si el hospital no tiene hospital cargado
 * o si hubo algún error. */
size_t hospitales_cantidad_hospitales(hospitales_t *hospital);

/* Recibe un "hospitales" y recorrer cada uno de los pares
 * <numero, nombre_archivo> e imprime cada uno de los pares
 * por consola, si el archivo está activo se imprime con
 * una 'A'" */
void lista_hospitales_estados_imprimir(hospitales_t *hospital);

/* Muestra los nombres de los pokemones de un hospital activo.
 * 
 * Si el hospital no está en la lista de los activos, no se imprime. 
 * 
 * Si el hospital está activo, se busca el hospital guardado y se 
 * recorre por todos los pokemones del hospita imprimiendo el nombre
 * de cada uno. */
bool nombres_pokemones_mostrar(hospitales_t *hospital, char *numero_hospital);

/* Muestra los datos detallados de cada pokemon de un hospital. 
 * <ID>,<NOMBRE>,<SALUD>,<NOMBRE ENTRENADOR> 
 * 
 * Si el hospital no está activo no realiza nada. 
 * Se obtiene el hospital y se recorre cada pokemon del hospital imprimiendo
 * sus datos. */
bool datos_pokemones_mostrar(hospitales_t *hospital, char *numero_hospital);

/* Destruye un hospital activo. Si el hospital no está activo no se realiza
 * nada. 
 
 * Si el hospital está activo, se destruye el hospital eliminando todo el 
 * nombre del archivo, el hospital asociado y su número asociado en la lista
 * de los hospitales activos. 
 * 
 * Devuelve true si se destruyó el hospital pedido y false en caso contrario*/
bool hospital_activo_destruir(hospitales_t *hospital, char *numero_hospital);

/* Se destruye "hospitales" liberando la memoria reservada para cada uno 
 * de los componentes. */
void hospitales_destruir(hospitales_t *hospital);

#endif /* __HOSPITALES_H__ */