#include "hospitales.h"
#include "menu.h"




hospitales_t *hospitales_crear(size_t capacidad)
{
    if (capacidad < 3)
        capacidad = 3; 

    hospitales_t *hospitales_nuevo = malloc(1*sizeof(hospitales_t));
    
    if (!hospitales_nuevo)
        return NULL; 

    hospitales_nuevo->archivos_hospitales = hash_crear(capacidad); 
    hospitales_nuevo->hospitales = hash_crear(capacidad); 
    hospitales_nuevo->activos = lista_crear(); 
    hospitales_nuevo->nombres_archivos = lista_crear(); 
    hospitales_nuevo->cantidad = 0; 

    if (!hospitales_nuevo->archivos_hospitales || !hospitales_nuevo->hospitales || !hospitales_nuevo->activos || !hospitales_nuevo->nombres_archivos)
        return NULL; 

    return hospitales_nuevo; 
}

int comparador_strings(void *numero_activos, void *numero)
{
    char *n_activos = (char *)numero_activos;
    char *n = (char *)numero; 
    return strcmp(n_activos, n); 
}


bool hospitales_verificar_existencia(hospitales_t *hospital, char *nombre_archivo, char *numero_archivo)
{
    if (!hospital || (!nombre_archivo && !numero_archivo))
        return false; 

    if (nombre_archivo && lista_buscar_elemento(hospital->nombres_archivos, comparador_strings, nombre_archivo))
        return true; 
    if (numero_archivo && hash_contiene(hospital->archivos_hospitales, numero_archivo))
        return true; 
    return false; 
}

/* Función auxliar usado por 
 * "hospitales_t *hospitales_cargar_hospital(hospitales_t *hospital, char *nombre_archivo)"
 * para pasar el número de archivo del tipo de dato size_t a char *. */

char *numero_a_string(size_t numero)
{
    char *string_numero = calloc(MAX_LONGITUD, sizeof(char)); 

    if (!string_numero)
        return NULL; 

    sprintf(string_numero, "%zu", numero);
    return string_numero; 
}


hospitales_t *hospitales_cargar_hospital(hospitales_t *hospital, char *nombre_archivo)
{

    hospital_t *hospital_a_cargar = hospital_crear_desde_archivo(nombre_archivo); 

    if (!hospital_a_cargar) {

        return NULL; 

    } else if (hospitales_verificar_existencia(hospital, nombre_archivo, NULL)) {
 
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

bool hospitales_activo(hospitales_t *hospital, char *numero_archivo)
{
    if (!hospital || !numero_archivo)
        return false; 

    if (lista_buscar_elemento(hospital->activos, comparador_strings, numero_archivo))
        return true; 
    return false; 
}



bool hospitales_activar(hospitales_t *hospital, char *numero_archivo)
{
       
    if (!hospital || !numero_archivo || !hospitales_verificar_existencia(hospital, NULL, numero_archivo))
        return false; 

    lista_insertar(hospital->activos, numero_archivo); 
    return true; 
}


hospital_t *hospitales_hospital_buscar(hospitales_t *hospital, char *numero_archivo)
{
    if (!hospital || !numero_archivo)
        return NULL; 
    
    hospital_t *hospital_buscado = hash_obtener(hospital->archivos_hospitales, numero_archivo); 
    
    if (!hospital_buscado)
        return NULL; 

    return hospital_buscado; 
}

size_t hospitales_cantidad_hospitales(hospitales_t *hospital)
{
    if (!hospital)
        return 0; 
    return hospital->cantidad; 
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


/* Cartel de encabezado usado por la función "lista_hospitales_estados_imprimir" 
 * para la impresión de los hospitales */

void hospitales_cartel()
{
    puts("==============================================");
    puts("||              HOSPITALES                  ||");
    puts("==============================================");
}

void lista_hospitales_estados_imprimir(hospitales_t *hospital) 
{
    hospitales_cartel(); 
    hash_con_cada_clave(hospital->archivos_hospitales, hospitales_todos_imprimir, hospital->activos);
}

/* Cartel de encabezado utilizado por la función 
 * "bool nombres_pokemones_mostrar(hospitales_t *hospital, char *numero_hospital) "
 * para los nombres de los pokemones. */

void cartel_nombres_pokemones()
{
    puts("              ======================");
    puts("                  NOMBRES POKEMONES   ");
    puts("              ======================");
}

/* Función auxliar usado por "hospital_a_cada_pokemon" en la función
 * "bool nombres_pokemones_mostrar(hospitales_t *hospital, char *numero_hospital)"
 * para mostrar cada uno de los nombres de los pokemones de un hospital. */

bool pokemon_nombre_mostrar(pokemon_t *p, void *aux)
{

    int *n_pokemon = (int *) aux; 

    printf("            %i.          %s\n", *n_pokemon, p->nombre); 
    (*n_pokemon)++; 
    return true; 
}


bool nombres_pokemones_mostrar(hospitales_t *hospital, char *numero_hospital)
{

    if (!hospitales_activo(hospital, numero_hospital)) 
        return false; 

    int *n_pokemon = malloc(1*sizeof(int));

    if (!n_pokemon)
        return false; 

    *n_pokemon = 0;  
    hospital_t *hospital_a_mostrar = hash_obtener(hospital->hospitales, numero_hospital); 
    cartel_nombres_pokemones(); 
    hospital_a_cada_pokemon(hospital_a_mostrar, pokemon_nombre_mostrar, n_pokemon);
    free(n_pokemon); 
    return true; 
}

/* Función auxliar usado por "hospital_a_cada_pokemon" en la función
 * "bool datos_pokemones_mostrar(hospitales_t *hospital, char *numero_hospital)"
 * para mostrar el dato completo de cada uno de los pokemones del hospital. */

bool dato_pokemon_mostrar(pokemon_t *p, void *aux)
{

    printf("            %zu.        %-10s              %-5zu              %-5s\n", p->id, p->nombre, p->salud, p->nombre_entrenador); 
    return true; 
}

/* Encabezado usado por la función "bool datos_pokemones_mostrar(hospitales_t *hospital, char *numero_hospital)"
 * para mostrar la lista de datos de los pokemones. */

void encabezado_dato_pokemon()
{
    puts("            ID   |   NOMBRE POKEMON  |   SALUD   |    NOMBRE ENTRENADOR");
}

bool datos_pokemones_mostrar(hospitales_t *hospital, char *numero_hospital)
{
    if (!lista_buscar_elemento(hospital->activos, comparador_strings, numero_hospital)) 
        return false; 

    hospital_t *hospital_a_mostrar = hash_obtener(hospital->hospitales, numero_hospital); 
    encabezado_dato_pokemon(); 
    hospital_a_cada_pokemon(hospital_a_mostrar, dato_pokemon_mostrar, NULL);
    return true; 
}

/* Función auxliar usado por "lista_con_cada_elemento" en la función
 * "bool hospital_activo_destruir(hospitales_t *hospital, char *numero_hospital)"
 * para buscar la posición del elemento en la lista. */

bool obtener_posicion(void *elemento, void *quitar) 
{
    char *elem = (char *) elemento;
    char *numero_quitar = (char *) quitar; 

    if (strcmp(elem, numero_quitar) == 0) 
        return false; 
    return true; 
}

bool hospital_activo_destruir(hospitales_t *hospital, char *numero_hospital)
{
    if (!hospitales_activo(hospital, numero_hospital)) 
        return false; 

    char *nombre_archivo = hash_quitar(hospital->archivos_hospitales, numero_hospital); 

    size_t posicion = lista_con_cada_elemento(hospital->activos, obtener_posicion, numero_hospital); 
    char *quitado_activo = lista_quitar_de_posicion(hospital->activos, posicion - 1); 
    free(quitado_activo); 

    hospital_t *hospital_elegido = hash_quitar(hospital->hospitales, numero_hospital); 
    hospital_destruir(hospital_elegido); 

    size_t posicion_nombre_archivo = lista_con_cada_elemento(hospital->nombres_archivos, obtener_posicion, nombre_archivo); 
    lista_quitar_de_posicion(hospital->nombres_archivos, posicion_nombre_archivo - 1); 
    free(nombre_archivo); 
    hospital->cantidad--;  
    return true; 
}

/* Función auxliar usado por "hash_destruir_todo" en la función
 * "void hospitales_destruir(hospitales_t *hospital)"
 * para destruir cada uno de los hospitales. */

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