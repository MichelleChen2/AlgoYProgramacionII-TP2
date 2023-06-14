<div align="right">
<img width="32px" src="img/algo2.svg">
</div>

# TP2

## Repositorio de Michelle Chen - 105506 - mchen@fi.uba.ar

- Para compilar:

```bash
línea de compilación
```

- Para ejecutar:

```bash
línea de ejecución
```

- Para ejecutar con valgrind:
```bash
línea con valgrind
```
---
##  Funcionamiento

Explicación de cómo funcionan las estructuras desarrolladas en el TP y el funcionamiento general del mismo.

Aclarar en esta parte todas las decisiones que se tomaron al realizar el TP, cosas que no se aclaren en el enunciado, fragmentos de código que necesiten explicación extra, etc.

Incluír **EN TODOS LOS TPS** los diagramas relevantes al problema (mayormente diagramas de memoria para explicar las estructuras, pero se pueden utilizar otros diagramas si es necesario).

### Por ejemplo:

El programa funciona abriendo el archivo pasado como parámetro y leyendolo línea por línea. Por cada línea crea un registro e intenta agregarlo al vector. La función de lectura intenta leer todo el archivo o hasta encontrar el primer error. Devuelve un vector con todos los registros creados.

<div align="center">
<img width="70%" src="img/diagrama1.svg">
</div>

En el archivo `sarasa.c` la función `funcion1` utiliza `realloc` para agrandar la zona de memoria utilizada para conquistar el mundo. El resultado de `realloc` lo guardo en una variable auxiliar para no perder el puntero original en caso de error:

```c
int *vector = realloc(vector_original, (n+1)*sizeof(int));

if(vector == NULL)
    return -1;
vector_original = vector;
```


<div align="center">
<img width="70%" src="img/diagrama2.svg">
</div>

---

## Respuestas a las preguntas teóricas

### Reemplazo del vector dinámico de pokemones con ABB (Árbol Binario de Búsqueda)

Como algunas de las funciones del `tp1.c` tienen involucradas el problema del orden de prioridad (`hospital_a_cada_pokemon` y `hospital_obtener_pokemon`) elijo reeplazar el vector dinámico de pokemones con un **ABB**, de esta manera, los pokemones quedan ordenados a medida que los vaya insertando. 

Como para el `tp1.c` el orden de los pokemones gira alrededor de la salud de cada pokemón, el comparador pasado como parámetro para la creación de un `abb_t` sería un comparador que compare la salud de los pokemones. 

### Reemplazo del vector dinámico de pokemones con HEAP BINARIO

Teniendo en cuenta el tema del orden, el segundo TDA elegido para reemplazar al vector de dinámico sería un **TDA HEAP BINARIO** implementada con un vector dinámico. 

Como para las funciones del `tp1.c` se necesitan pokemones de menor salud, debería usar un **HEAP MAXIMAL** en la que la raíz sería siempre el pokemón con mayor salud para después realizar **HEAPSORT** y tener a los pokemones ordenados de menor a mayor salud. 

### Tabla de Complejidades para Reemplazo con ABB 

| **Función**                       | **Complejidad ABB**   | **Justificación** |
|-------------------------------|-------------------|---------------|
| **hospital_crear_desde_archivo** | O(N<sup>2</sup>) / O(N LOG N)| Se crean los pokemones desde el archivo para insertar al hospital leyendo cada línea del archivo. Si el archivo contiene N líneas, entonces se crean N pokemones para la inserción y se loopea N veces para insertar a cada uno de ellos. Para insertar en un ABB, empleamos la función `abb_insertar` que tiene complejidad O(N) en el peor de los casos. Como para recorrer e insertar a los pokemones, se loopea N veces `abb_insertar`, la complejidad en el peor de los casos sería  **O(N<sup>2</sup>)**. En este caso nos ahorramos el paso de ordenamiento, ya que los pokemones quedan ordenados en el proceso de inserción. Pero si consideramos a la operación de `abb_insertar` en su caso promedio, la complejidad de insertar en un ABB sería **O(LOG N)** entonces la complejidad sería de **O(N LOG N)**. |
| **hospital_cantidad_pokemones** | O(1) | La complejidad de obtener la cantidad sería **O(1)**, ya que la estructura `hospital_t` tiene una variable que registra la cantidad de pokemones en el hospital. |
| **hospital_a_cada_pokemon** | O(N) | Esta función que recorre los pokemones del hospital aplicando la función pasada por parámetro mientras que la función devuelva `true` podría ser implementada con `abb_con_cada_elemento` con recorrido **INORDEN** que recorre los pokemones de menor salud a mayor aplicándoles la función pasada. Como `abb_con_cada_elemento` tiene complejidad O(N) ya que tiene que recorrer todos los elementos del ABB. | 
| **hospital_aceptar_emergencias** | O(N<sup>2</sup>) / O(N LOG N) | Se debe ingresar los pokemones que están contenidos en un vector al hospital. Si suponemos que la cantidad de pokemones que llegan con la ambulacia como N, entonces debemos hacer N veces `abb_insertar` al hospital. Si considero el peor caso de `abb_insertar`la complejidad para `hospital_aceptar_emergencias` sería **O(N<sup>2</sup>)** y si considero la complejidad de `abb_insertar` en su caso promedio que sería O(LOG N), realizando N inserciones sería **O(N LOG N)**. |
| **hospital_obtener_pokemon** | O(N) | No podría usar la función `abb_buscar` porque para poder usarlo necesito el elemento buscado que en este caso tengo solamente la prioridad. La podría implementar usando la función `abb_recorrer` de manera INORDEN y limitar el tamaño del `array` pasado como parámetro a `abb_recorrer` para que sea igual a la prioridad. De esta manera puedo obtener el pokemón con la prioridad requerida a través del `array`. Como `abb_recorrer` en el peor de los casos tienen complejidad O(N), la complejidad de `hospital_obtener_pokemon` sería de **O(N)**. |
| **hospital_destruir** | O(N) | Para destruir el hospital se podría utilizar la función `abb_destruir_todo` que recorre todos los pokemones del hospital y aplica un destructor de pokemones a cada uno de ellos, y por último libera el hospital. Como la función `abb_destruir_todo` debe liberar a todos los pokemones del ABB la complejidad sería **O(N)**. |

### Tabla de Complejidades para Reemplazo con HEAP BINARIO

| **Función**                       | **Complejidad HEAP BINARIO**   | **Justificación** |
|-------------------------------|-------------------|---------------|
| **hospital_crear_desde_archivo** | O(N LOG N) | Para la inserción de pokemones podríamos utilizar la función de inserción del heap binario, se inserta en el primer espacio libre del último nivel del heap binario y le aplico sift-up al pokemon. Como necesitamos a que los pokemones estén ordenados de menor salud a mayor salud, una forma sería tener un heap **maximal** para que cuando le aplique **heapsort** al heap quede de menor a mayor, o, otra forma sería tener un heap **minimal** ya que puedo ir quitando pokemones desde la raíz, que en un heap minimal la raíz siempre será el elemento con menor valor. La operación de inserción de un heap tiene complejidad **O(LOG N)** en el peor caso y si tengo N pokemones para insertar, la complejidad de la función **hospital_crear_desde_archivo** será **O(N LOG N)**. | 
| **hospital_cantidad_pokemones** | O(1) | El uso de heap binario para no afecta ya que la estructra del hospital mantiene una variable contador para la cantidad de pokemones |
| **hospital_a_cada_pokemon** | O(N LOG N) | Como **hospital_a_cada_pokemon** debe aplicar la función pasada por parámetro a los pokemones siguiendo la prioridad (primero los pokemones de menor salud) se me ocurre dos maneras de encararlo: **1.** Tener un **heap minimal**. Como la raíz del heap minimal siempre será el pokemón con menor salud dentro de todos los pokemones, podría ir quitando el pokemón de la raíz e aplicarle la función dada y después insertarlos en un heap mininal auxliar vacío. Se debe aplicar a cada pokemón la operación de eliminación de complejidad O(LOG N) y la operación de inserción de complejidad O(LOG N), **s{O(LOG N), O(LOG N)}**, la complejidad sería **O(LOG N)** para las dos operaciones. Como hay N pokemones, la complejidad sería de **O(N LOG N)**  **2.** Tener un **heap maximal** y aplicarle **heapsort** para que quede de menor a mayor y después recorrerlos para aplicarle la función dada. La complejidad de **heapsort** sería **O(N LOG N)** y aplicarle la función a cada pokemon tiene complejidad **O(N)**, las dos operaciones se aplican de manera separada, **S{O(N LOG N), O(N)}**, la operación de mayor complejidad sería **O(N LOG N)** |
| **hospital_aceptar_emergencias** | O(N LOG N) | Se insertan los pokemones que llegan con la ambulacia al hospital. La complejidad de la operación de inserción es de O(LOG N) y como debería insertar N pokemones de la ambulancia, la complejidad sería **O(N LOG N)**. |
| **hospital_obtener_pokemon** | O(N LOG N) | Para el caso de tener un **heap maximal** y aplicarle **heap sort**, de **O(N LOG N)**, para obtener un vector de pokemones de menor a mayor salud, y para acceder al pokemon de prioridad dada sería de complejidad **O(1)**, entonces la complejidad sería **O(N LOG N)**. Para el caso de tener un **heap minimal** debería quitar el pokemón de la raíz la cantidad de veces que indique la prioridad, que en el peor de los casos sería N, la operación de eliminación tiene complejidad **O(LOG N)** por lo que la complejidad para este caso sería **O(N LOG N)**. |
| **hospital_destruir** | O(N LOG N) | La operación de eliminación de un pokemón de un heap tiene complejidad O(LOG N), como debería eliminar todos los pokemones del heap, la complejidad sería de **O(N LOG N)**. |



 