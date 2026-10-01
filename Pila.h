#pragma once
#include <iostream>
#include <functional> 
#include "Nodo.h"

using namespace std;

template<typename T>
class Pila {
private:
    Nodo<T>* tope;
    int longitud;
    void insertarEnFondo(T dato);

public:
    Pila();
    void push(T v);
    void pop();
    T peek();
    bool estaVacia();
    int getLongitud();

    int contarSi(function<bool(T)> condicion);
    T buscarSi(function<bool(T)> condicion);
    void invertirPila();
};


template<class T>
Pila<T>::Pila() {
    this->tope = nullptr;
    this->longitud = 0;
}

template<class T>
void Pila<T>::push(T valor) {
    Nodo<T>* nuevo = new Nodo<T>(valor);
    nuevo->setSiguiente(tope);
    tope = nuevo;
    longitud++;
}

template<typename T>
void Pila<T>::pop() {
    if (estaVacia()) return;

    Nodo<T>* temp = tope;
    tope = tope->getSiguiente();
    delete temp;
    longitud--;
}

template<class T>
T Pila<T>::peek() {
    return tope ? tope->getDato() : T();
}

template<class T>
bool Pila<T>::estaVacia() {
    return tope == nullptr;
}

template<class T>
int Pila<T>::getLongitud() {
    return longitud;
}


template<class T>
int Pila<T>::contarSi(function<bool(T)> condicion) {
    int contador = 0;
    Nodo<T>* actual = tope;
    while (actual != nullptr) {
        if (condicion(actual->getDato())) {
            contador++;
        }
        actual = actual->getSiguiente();
    }
    return contador;
}

template<class T>
T Pila<T>::buscarSi(function<bool(T)> condicion) {
    Nodo<T>* actual = tope;
    while (actual != nullptr) {
        if (condicion(actual->getDato())) {
            return actual->getDato();
        }
        actual = actual->getSiguiente();
    }
    return T(); 
}

template<class T>
void Pila<T>::invertirPila() {
    if (!estaVacia()) {
        T datoTope = peek();
        pop();
        invertirPila();
        insertarEnFondo(datoTope);
    }
}

template<class T>
void Pila<T>::insertarEnFondo(T dato) {
    if (estaVacia()) {
        push(dato);
    }
    else {
        T datoTope = peek();
        pop();
        insertarEnFondo(dato);
        push(datoTope);
    }
}