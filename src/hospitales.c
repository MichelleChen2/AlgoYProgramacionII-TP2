#include "hospitales.h"
#include "menu.h"

#define CAPACIDAD_HASH 10

hospitales_t *hospitales_crear()
{
    hospitales_t *hospitales_nuevo = malloc(1*sizeof(hospitales_t));
    
    if (!hospitales_nuevo)
        return NULL; 

    hospitales_nuevo->archivos_hospitales = hash_crear(CAPACIDAD_HASH); 
    hospitales_nuevo->hospitales = hash_crear(CAPACIDAD_HASH); 
    hospitales_nuevo->activos = lista_crear(); 
    hospitales_nuevo->nombres_archivos = lista_crear(); 
    hospitales_nuevo->cantidad = 0; 

    if (!hospitales_nuevo->archivos_hospitales || !hospitales_nuevo->hospitales || !hospitales_nuevo->activos || !hospitales_nuevo->nombres_archivos)
        return NULL; 

    return hospitales_nuevo; 
}

void buffer_stdin_limpiar() 
{
    char c;
    while ((c = (char) getchar()) != '\n' && c != EOF) {
        continue;
    }
}

char *archivo_pedir()
{
    printf("Ingrese el número de archivo: ");
    char *archivo = calloc(MAX_LONGITUD, sizeof(char)); 

    if (!archivo)
        return NULL; 

    fgets(archivo, MAX_LONGITUD, stdin);

    size_t longitud = strlen(archivo);
    if (longitud > 0 && archivo[longitud - 1] == '\n') {
            archivo[longitud - 1] = '\0'; 
    }

    if (strcmp(archivo, SALIR) == 0) {
        free(archivo);
        return NULL; 
    }

    return archivo; 
}

char *numero_a_string(size_t numero)
{
    char *string_numero = calloc(MAX_LONGITUD, sizeof(char)); 

    if (!string_numero)
        return NULL; 

    sprintf(string_numero, "%zu", numero);
    return string_numero; 
}


int comparador_strings(void *numero_activos, void *numero)
{
    char *n_activos = (char *)numero_activos;
    char *n = (char *)numero; 
    return strcmp(n_activos, n); 
}

hospitales_t *hospitales_cargar_hospital(hospitales_t *hospital)
{
    printf("Ingrese el nombre del archivo: ");

    char *nombre_archivo = calloc(MAX_LONGITUD, sizeof(char)); 

    if (!nombre_archivo)
        return NULL; 
    
    while (true) {
        fgets(nombre_archivo, MAX_LONGITUD, stdin);

        size_t longitud = strlen(nombre_archivo);
        if (longitud > 0 && nombre_archivo[longitud - 1] == '\n') {
                nombre_archivo[longitud - 1] = '\0'; 
        }

        if (strcmp(nombre_archivo, SALIR) == 0) {
            free(nombre_archivo);
            return NULL; 
        }

        hospital_t *hospital_a_cargar = hospital_crear_desde_archivo(nombre_archivo); 

        if (!hospital_a_cargar) {

            memset(nombre_archivo, 0, MAX_LONGITUD);
            printf("El nombre de archivo ingresado no es válido. Intente nuevamente: ");

        } else if (lista_buscar_elemento(hospital->nombres_archivos, comparador_strings, nombre_archivo)) {

            printf("El archivo ya existe\n"); 
            free(nombre_archivo); 
            hospital_destruir(hospital_a_cargar); 
            return hospital;

        } else {

            char *string_numero_hospital = numero_a_string(hash_cantidad(hospital->archivos_hospitales)); 

            hash_insertar(hospital->archivos_hospitales, string_numero_hospital, nombre_archivo, NULL); 
            hash_insertar(hospital->hospitales, string_numero_hospital, hospital_a_cargar, NULL); 
            lista_insertar(hospital->nombres_archivos, nombre_archivo); 

            free(string_numero_hospital); 

            hospital->cantidad++; 
            return hospital; 

        }
    }
}



bool hospitales_activar(hospitales_t *hospital, char *numero)
{
       
    if (!hash_contiene(hospital->archivos_hospitales, numero) && lista_buscar_elemento(hospital->activos, comparador_strings, numero))
        return false; 

    lista_insertar(hospital->activos, numero); 
    return true; 
}


bool hospitales_todos_imprimir(const char *numero, void *nombre_archivo, void *activos)
{
    char *n_archivo = (char *) nombre_archivo;
    lista_t *hospital_activos = (lista_t *) activos;

    if (!lista_vacia(hospital_activos) && lista_buscar_elemento(hospital_activos, comparador_strings,(char *)numero)) {
        puts("-------------------------------------------"); 
        printf("| %-10s   %-20s      A|\n", numero, n_archivo); 
        puts("-------------------------------------------");
    } else {
        puts("-------------------------------------------"); 
        printf("| %-10s   %-20s      |\n", numero, n_archivo); 
        puts("-------------------------------------------");
    } 

    return true; 
}

void hospitales_cartel()
{
    puts("==============================================");
    puts("||              HOSPITALES                  ||");
    puts("==============================================");
}

void lista_hospitales_estado_activo_imprimir(hospitales_t *hospital) 
{
    hospitales_cartel(); 
    hash_con_cada_clave(hospital->archivos_hospitales, hospitales_todos_imprimir, hospital->activos);
}

void cartel_nombres_pokemones()
{
    puts("              ======================");
    puts("                  NOMBRES POKEMONES   ");
    puts("              ======================");
}


bool pokemon_nombre_mostrar(pokemon_t *p, void *aux)
{

    int *n_pokemon = (int *) aux; 

    printf("            %i.          %s\n", *n_pokemon, p->nombre); 
    (*n_pokemon)++; 
    return true; 
}


void nombres_pokemones_mostrar(hospitales_t *hospital, char *numero_hospital)
{

    if (!lista_buscar_elemento(hospital->activos, comparador_strings, numero_hospital)) {
        puts("El archivo hospital elegido no está activo.");
        return; 
    }

    int *n_pokemon = malloc(1*sizeof(int));

    if (!n_pokemon)
        return; 

    *n_pokemon = 0;  
    hospital_t *hospital_a_mostrar = hash_obtener(hospital->hospitales, numero_hospital); 
    cartel_nombres_pokemones(); 
    hospital_a_cada_pokemon(hospital_a_mostrar, pokemon_nombre_mostrar, n_pokemon);
    free(n_pokemon); 
}

bool dato_pokemon_mostrar(pokemon_t *p, void *aux)
{

    printf("            %zu.        %-10s              %-5zu              %-5s\n", p->id, p->nombre, p->salud, p->nombre_entrenador); 
    return true; 
}

void encabezado_dato_pokemon()
{
    puts("            ID   |   NOMBRE POKEMON  |   SALUD   |    NOMBRE ENTRENADOR");
}

void datos_pokemones_mostrar(hospitales_t *hospital, char *numero_hospital)
{
    if (!lista_buscar_elemento(hospital->activos, comparador_strings, numero_hospital)) {
        puts("El archivo hospital elegido no está activo.");
        return; 
    }

    hospital_t *hospital_a_mostrar = hash_obtener(hospital->hospitales, numero_hospital); 
    encabezado_dato_pokemon(); 
    hospital_a_cada_pokemon(hospital_a_mostrar, dato_pokemon_mostrar, NULL);
}

bool obtener_posicion(void *elemento, void *quitar) 
{
    char *elem = (char *) elemento;
    char *numero_quitar = (char *) quitar; 

    if (strcmp(elem, numero_quitar) == 0) 
        return false; 
    return true; 
}


void hospital_activo_destruir(hospitales_t *hospital, char *numero_hospital)
{
    if (!lista_buscar_elemento(hospital->activos, comparador_strings, numero_hospital)) {
        puts("El archivo hospital elegido no está activo.");
        return; 
    }

    char *nombre_archivo = hash_quitar(hospital->archivos_hospitales, numero_hospital); 

    size_t posicion = lista_con_cada_elemento(hospital->activos, obtener_posicion, numero_hospital); 
    lista_elemento_en_posicion(hospital->activos, posicion - 1); 

    hospital_t *hospital_elegido = hash_quitar(hospital->hospitales, numero_hospital); 
    hospital_destruir(hospital_elegido); 

    size_t posicion_nombre_archivo = lista_con_cada_elemento(hospital->nombres_archivos, obtener_posicion, nombre_archivo); 
    lista_quitar_de_posicion(hospital->nombres_archivos, posicion_nombre_archivo - 1); 
    free(nombre_archivo); 
    hospital->cantidad--;  
}

void destructor_hospital (void * hospital) 
{
    hospital_t *h = (hospital_t *) hospital; 
    hospital_destruir(h); 
}

void hospitales_destruir(hospitales_t *hospital)
{
    hash_destruir_todo(hospital->archivos_hospitales, free); 
    hash_destruir_todo(hospital->hospitales, destructor_hospital); 
    lista_destruir_todo(hospital->activos, free); 
    lista_destruir(hospital->nombres_archivos); 
    free(hospital); 
}