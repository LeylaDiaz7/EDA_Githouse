#pragma once
#include <iostream>
#include <functional> 
#include "Nodo.h"

using namespace std;

template <class T>
class ListaSimple {
private:
    Nodo<T>* cabeza;
    int tamanio;

    void recorrerRecursivoAux(Nodo<T>* nodo) {
        if (nodo == nullptr) return;
        cout << nodo->getDato()->toString() << endl;
        recorrerRecursivoAux(nodo->getSiguiente());
    }

public:
    ListaSimple() {
        this->cabeza = nullptr;
        this->tamanio = 0;
    }

    ~ListaSimple() {
        vaciar();
    }

    void insertar(T dato);
    void eliminar(int posicion);
    void recorrer(); 
    void recorrerRecursivo(); 

    int getTamanio();
    bool estaVacia();
    void vaciar();

    int contarSi(function<bool(T)> condicion);
    T buscarSi(function<bool(T)> condicion);
    void listarSi(function<bool(T)> condicion);
};

template <class T>
void ListaSimple<T>::insertar(T dato) {
    Nodo<T>* nuevoNodo = new Nodo<T>(dato);
    if (this->cabeza == nullptr) {
        this->cabeza = nuevoNodo;
    }
    else {
        Nodo<T>* auxiliar = this->cabeza;
        while (auxiliar->getSiguiente() != nullptr) {
            auxiliar = auxiliar->getSiguiente();
        }
        auxiliar->setSiguiente(nuevoNodo);
    }
    this->tamanio++;
}

template <class T>
void ListaSimple<T>::eliminar(int posicion) {
    if (this->cabeza == nullptr || posicion < 0 || posicion >= this->tamanio) return;

    Nodo<T>* aEliminar = this->cabeza;
    if (posicion == 0) {
        this->cabeza = this->cabeza->getSiguiente();
    }
    else {
        Nodo<T>* anterior = nullptr;
        for (int i = 0; i < posicion; i++) {
            anterior = aEliminar;
            aEliminar = aEliminar->getSiguiente();
        }
        anterior->setSiguiente(aEliminar->getSiguiente());
    }
    delete aEliminar;
    this->tamanio--;
}

template <class T>
void ListaSimple<T>::recorrer() {
    Nodo<T>* auxiliar = this->cabeza;
    while (auxiliar != nullptr) {
        cout << auxiliar->getDato()->toString() << endl;
        auxiliar = auxiliar->getSiguiente();
    }
}

template <class T>
void ListaSimple<T>::recorrerRecursivo() {
    if (estaVacia()) {
        cout << " [!] La lista esta vacia.\n";
        return;
    }
    recorrerRecursivoAux(this->cabeza);
}

template <class T>
int ListaSimple<T>::getTamanio() { return this->tamanio; }

template <class T>
bool ListaSimple<T>::estaVacia() { return this->cabeza == nullptr; }

template <class T>
void ListaSimple<T>::vaciar() {
    while (this->cabeza != nullptr) {
        eliminar(0);
    }
}

template <class T>
int ListaSimple<T>::contarSi(function<bool(T)> condicion) {
    int contador = 0;
    Nodo<T>* actual = cabeza;
    while (actual != nullptr) {
        if (condicion(actual->getDato())) {
            contador++;
        }
        actual = actual->getSiguiente();
    }
    return contador;
}

template <class T>
T ListaSimple<T>::buscarSi(function<bool(T)> condicion) {
    Nodo<T>* actual = cabeza;
    while (actual != nullptr) {
        if (condicion(actual->getDato())) {
            return actual->getDato();
        }
        actual = actual->getSiguiente();
    }
    return T();
}

template <class T>
void ListaSimple<T>::listarSi(function<bool(T)> condicion) {
    Nodo<T>* actual = cabeza;
    bool encontrado = false;
    while (actual != nullptr) {
        if (condicion(actual->getDato())) {
            cout << actual->getDato()->toString() << endl;
            encontrado = true;
        }
        actual = actual->getSiguiente();
    }
    if (!encontrado) {
        cout << "[!] No se encontraron elementos que cumplan la condicion.\n";
    }
}