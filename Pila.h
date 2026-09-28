#pragma once
#include <iostream>
#include "Nodo.h"

using namespace std;
typedef unsigned int uint;

template<typename T>
class Pila {
	private:
		Nodo<T>* tope;
		uint longitud;

	public:
		Pila() {
			this->tope = nullptr;
			this->longitud = 0;
		}

		void push(T v);
		void pop();
		T peek();
		bool estaVacia();
		int getLongitud();
};

template<class T>
void Pila<T>::push(T valor) {
	Nodo<T>* nuevo = new Nodo<T>(valor);
	nuevo->siguiente = tope;
	tope = nuevo;
	longitud++;
}

template<typename T>
void Pila<T>::pop() {
	if (estaVacia()) return;

	Nodo<T>* temp = tope;
	tope = tope->siguiente;
	delete temp;
	longitud--;
}

template<class T>
T Pila<T>::peek() {
	return tope ? tope->dato : T();
}

template<class T>
bool Pila<T>::estaVacia() {
	return tope == nullptr;
}

template<class T>
int Pila<T>::getLongitud() {
	return longitud;
}

/* 
* contarCommitsConPalabra(string p)
* obtenerUltimoCommitPorAutor(string aut)
* invertirPila()
*/