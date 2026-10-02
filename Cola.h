#pragma once
#include <iostream>
#include <functional> 
#include "Nodo.h"

using namespace std;

template <class T>
class Cola {
private:
    Nodo<T>* frenteNodo;
    Nodo<T>* finNodo;
    int tamanio;

public:
    Cola() {
        this->frenteNodo = nullptr;
        this->finNodo = nullptr;
        this->tamanio = 0;
    }

    ~Cola() {
        vaciar();
    }

    void enqueue(T dato);
    T desencolar();
    T frente();
    bool estaVacia();
    int getTamanio();
    void vaciar();

    int contarSi(function<bool(T)> condicion);
    void listarSi(function<bool(T)> condicion);
    void eliminarSi(function<bool(T)> condicion);
};



template <class T>
void Cola<T>::enqueue(T dato) {
    Nodo<T>* nuevoNodo = new Nodo<T>(dato);
    if (estaVacia()) {
        this->frenteNodo = nuevoNodo;
        this->finNodo = nuevoNodo;
    }
    else {
        this->finNodo->setSiguiente(nuevoNodo);
        this->finNodo = nuevoNodo;
    }
    this->tamanio++;
}

template <class T>
T Cola<T>::desencolar() {
    if (estaVacia()) {
        cout << "[!] La cola esta vacia, no se puede desencolar.\n";
        return T();
    }

    Nodo<T>* nodoAEliminar = this->frenteNodo;
    T dato = nodoAEliminar->getDato();

    this->frenteNodo = this->frenteNodo->getSiguiente();

    if (this->frenteNodo == nullptr) {
        this->finNodo = nullptr;
    }

    delete nodoAEliminar;
    this->tamanio--;

    return dato;
}

template <class T>
T Cola<T>::frente() {
    if (estaVacia()) {
        cout << "[!] La cola esta vacia.\n";
        return T();
    }
    return this->frenteNodo->getDato();
}

template <class T>
bool Cola<T>::estaVacia() { return this->tamanio == 0; }

template <class T>
int Cola<T>::getTamanio() { return this->tamanio; }

template <class T>
void Cola<T>::vaciar() {
    while (!estaVacia()) {
        desencolar();
    }
}
template <class T>
int Cola<T>::contarSi(function<bool(T)> condicion) {
    int contador = 0;
    Nodo<T>* actual = frenteNodo;
    while (actual != nullptr) {
        if (condicion(actual->getDato())) {
            contador++;
        }
        actual = actual->getSiguiente();
    }
    return contador;
}

template <class T>
void Cola<T>::listarSi(function<bool(T)> condicion) {
    Nodo<T>* actual = frenteNodo;
    bool encontrado = false;
    while (actual != nullptr) {
        if (condicion(actual->getDato())) {
            cout << actual->getDato()->toString() << endl;
            encontrado = true;
        }
        actual = actual->getSiguiente();
    }
    if (!encontrado) {
        cout << "[!] No se encontraron elementos que cumplan la condicion en la cola.\n";
    }
}

template <class T>
void Cola<T>::eliminarSi(function<bool(T)> condicion) {
    int iteraciones = this->tamanio;
    for (int i = 0; i < iteraciones; i++) {
        T datoActual = desencolar();
        if (!condicion(datoActual)) {
            enqueue(datoActual);
        }
    }
}