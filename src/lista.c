#include "lista.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct nodo {
	void *elemento;
	struct nodo *siguiente;
} nodo_t;

struct lista {
	nodo_t *nodo_inicio;
	nodo_t *nodo_ultimo;
	size_t cantidad_nodos;
};

struct lista_iterador {
	nodo_t *nodo_corriente;
	lista_t *lista_iterador;
};

lista_t *lista_crear()
{
	lista_t *lista = calloc(1, sizeof(struct lista));

	if (lista == NULL)
		return NULL;

	lista->nodo_inicio = NULL;
	lista->nodo_ultimo = lista->nodo_inicio;
	return lista;
}

lista_t *lista_insertar(lista_t *lista, void *elemento)
{
	if (lista == NULL)
		return NULL;

	nodo_t *nuevo_nodo = malloc(1 * sizeof(nodo_t));

	if (nuevo_nodo == NULL)
		return NULL;

	nuevo_nodo->elemento = elemento;
	nuevo_nodo->siguiente = NULL;

	if (lista->nodo_inicio == NULL) {
		lista->nodo_inicio = nuevo_nodo;
		lista->nodo_ultimo = nuevo_nodo;
		lista->cantidad_nodos++;
		return lista;
	}

	lista->nodo_ultimo->siguiente = nuevo_nodo;
	lista->nodo_ultimo = nuevo_nodo;
	lista->cantidad_nodos++;
	return lista;
}

lista_t *lista_insertar_en_posicion(lista_t *lista, void *elemento,
				    size_t posicion)
{
	if (lista == NULL)
		return NULL;

	if (posicion >= lista->cantidad_nodos) {
		lista = lista_insertar(lista, elemento);
		return lista;
	}

	nodo_t *nuevo_nodo = malloc(1 * sizeof(nodo_t));

	if (nuevo_nodo == NULL)
		return NULL;

	nuevo_nodo->elemento = elemento;
	nuevo_nodo->siguiente = NULL;

	if (posicion == 0) {
		nuevo_nodo->siguiente = lista->nodo_inicio;
		lista->nodo_inicio = nuevo_nodo;
		lista->cantidad_nodos++;
		return lista;
	}

	nodo_t *nodo_actual = lista->nodo_inicio;
	while (posicion > 1) {
		nodo_actual = nodo_actual->siguiente;
		posicion--;
	}

	nuevo_nodo->siguiente = nodo_actual->siguiente;
	nodo_actual->siguiente = nuevo_nodo;
	lista->cantidad_nodos++;
	return lista;
}

void *lista_quitar(lista_t *lista)
{
	if (lista == NULL || lista->nodo_inicio == NULL)
		return NULL;

	nodo_t *nodo_removido = NULL;
	void *elemento_nodo_removido = NULL;

	if (lista->cantidad_nodos == 1) {
		elemento_nodo_removido = lista->nodo_inicio->elemento;
		free(lista->nodo_inicio);
		lista->nodo_inicio = NULL;
		lista->cantidad_nodos = 0;
		return elemento_nodo_removido;
	}

	nodo_t *anteultimo_nodo = lista->nodo_inicio;
	size_t contador_posicion_anteultimo = lista->cantidad_nodos - 2;

	while (contador_posicion_anteultimo > 0) {
		anteultimo_nodo = anteultimo_nodo->siguiente;
		contador_posicion_anteultimo--;
	}

	nodo_removido = lista->nodo_ultimo;
	lista->nodo_ultimo = anteultimo_nodo;
	anteultimo_nodo->siguiente = NULL;

	elemento_nodo_removido = nodo_removido->elemento;
	free(nodo_removido);
	lista->cantidad_nodos--;
	return elemento_nodo_removido;
}

void *lista_quitar_de_posicion(lista_t *lista, size_t posicion)
{
	if (lista == NULL || lista->nodo_inicio == NULL)
		return NULL;

	nodo_t *nodo_removido = NULL;
	void *elemento_nodo_removido = NULL;

	if (posicion >= (lista->cantidad_nodos - 1)) {
		elemento_nodo_removido = lista_quitar(lista);
		return elemento_nodo_removido;
	}

	if (posicion == 0) {
		nodo_removido = lista->nodo_inicio;
		lista->nodo_inicio = nodo_removido->siguiente;
		nodo_removido->siguiente = NULL;
		elemento_nodo_removido = nodo_removido->elemento;
		free(nodo_removido);
		lista->cantidad_nodos--;
		return elemento_nodo_removido;
	}

	nodo_t *nodo_anterior_al_removido = lista->nodo_inicio;
	while (posicion > 1) {
		nodo_anterior_al_removido =
			nodo_anterior_al_removido->siguiente;
		posicion--;
	}
	nodo_removido = nodo_anterior_al_removido->siguiente;
	nodo_anterior_al_removido->siguiente = nodo_removido->siguiente;
	nodo_removido->siguiente = NULL;
	elemento_nodo_removido = nodo_removido->elemento;
	free(nodo_removido);
	lista->cantidad_nodos--;
	return elemento_nodo_removido;
}

void *lista_elemento_en_posicion(lista_t *lista, size_t posicion)
{
	if (lista == NULL || posicion >= lista->cantidad_nodos)
		return NULL;

	nodo_t *nodo_buscado = lista->nodo_inicio;
	while (posicion > 0) {
		nodo_buscado = nodo_buscado->siguiente;
		posicion--;
	}
	return nodo_buscado->elemento;
}

void *lista_buscar_elemento(lista_t *lista, int (*comparador)(void *, void *),
			    void *contexto)
{
	if (lista == NULL || comparador == NULL)
		return NULL;

	nodo_t *recorrer_lista = lista->nodo_inicio;
	while (recorrer_lista) {
		if (comparador(recorrer_lista->elemento, contexto) == 0)
			return recorrer_lista->elemento;
		recorrer_lista = recorrer_lista->siguiente;
	}
	return NULL;
}

void *lista_primero(lista_t *lista)
{
	if (lista == NULL || lista->nodo_inicio == NULL)
		return NULL;
	return lista->nodo_inicio->elemento;
}

void *lista_ultimo(lista_t *lista)
{
	if (lista == NULL || lista->nodo_inicio == NULL)
		return NULL;
	return lista->nodo_ultimo->elemento;
}

bool lista_vacia(lista_t *lista)
{
	if (lista == NULL || lista->cantidad_nodos == 0)
		return true;
	return false;
}

size_t lista_tamanio(lista_t *lista)
{
	if (lista == NULL)
		return 0;
	return lista->cantidad_nodos;
}

void lista_destruir(lista_t *lista)
{
	if (lista == NULL)
		return;

	if (lista->nodo_inicio == NULL) {
		free(lista);
		return;
	}

	nodo_t *nodo_siguiente_al_actual = lista->nodo_inicio->siguiente;
	while (nodo_siguiente_al_actual) {
		free(lista->nodo_inicio);
		lista->nodo_inicio = nodo_siguiente_al_actual;
		nodo_siguiente_al_actual = nodo_siguiente_al_actual->siguiente;
	}

	free(lista->nodo_inicio);
	free(lista);
}

void lista_destruir_todo(lista_t *lista, void (*funcion)(void *))
{
	if (lista == NULL)
		return;

	if (funcion == NULL) {
		lista_destruir(lista);
		return;
	}

	if (lista->nodo_inicio == NULL) {
		free(lista);
		return;
	}

	nodo_t *nodo_siguiente_al_actual = lista->nodo_inicio->siguiente;
	while (nodo_siguiente_al_actual) {
		funcion(lista->nodo_inicio->elemento);
		free(lista->nodo_inicio);
		lista->nodo_inicio = nodo_siguiente_al_actual;
		nodo_siguiente_al_actual = nodo_siguiente_al_actual->siguiente;
	}

	funcion(lista->nodo_inicio->elemento);
	free(lista->nodo_inicio);
	free(lista);
}

lista_iterador_t *lista_iterador_crear(lista_t *lista)
{
	if (lista == NULL)
		return NULL;

	lista_iterador_t *lista_iterador = malloc(1 * sizeof(lista_iterador_t));

	if (lista_iterador == NULL)
		return NULL;

	lista_iterador->nodo_corriente = lista->nodo_inicio;
	lista_iterador->lista_iterador = lista;
	return lista_iterador;
}

bool lista_iterador_tiene_siguiente(lista_iterador_t *iterador)
{
	if (iterador == NULL || lista_vacia(iterador->lista_iterador) ||
	    iterador->nodo_corriente == NULL)
		return false;
	return true;
}

bool lista_iterador_avanzar(lista_iterador_t *iterador)
{
	if (iterador == NULL || lista_vacia(iterador->lista_iterador))
		return false;

	if (iterador->nodo_corriente->siguiente == NULL) {
		iterador->nodo_corriente = NULL;
		return false;
	}

	iterador->nodo_corriente = iterador->nodo_corriente->siguiente;
	return true;
}

void *lista_iterador_elemento_actual(lista_iterador_t *iterador)
{
	if (iterador == NULL || lista_vacia(iterador->lista_iterador) ||
	    iterador->nodo_corriente == NULL)
		return NULL;

	return iterador->nodo_corriente->elemento;
}

void lista_iterador_destruir(lista_iterador_t *iterador)
{
	free(iterador);
}

size_t lista_con_cada_elemento(lista_t *lista, bool (*funcion)(void *, void *),
			       void *contexto)
{
	if (lista == NULL || lista_vacia(lista) || funcion == NULL)
		return 0;

	size_t cantidad_elementos_iterados = 0;
	nodo_t *nodo_actual = lista->nodo_inicio;

	while (nodo_actual) {
		cantidad_elementos_iterados++;

		if (!funcion(nodo_actual->elemento, contexto))
			return cantidad_elementos_iterados;

		nodo_actual = nodo_actual->siguiente;
	}
	return cantidad_elementos_iterados;
}
