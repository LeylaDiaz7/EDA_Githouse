#pragma once
#include <iostream>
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

    void enqueue(T dato) {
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

    T desencolar() {
        if (estaVacia()) {
            throw runtime_error("La cola esta vacia, no se puede desencolar.");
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

    T frente() {
        if (estaVacia()) {
            throw runtime_error("La cola esta vacia.");
        }
        return this->frenteNodo->getDato();
    }

    bool estaVacia() {
        return this->tamanio == 0;
    }

    ~Cola() {
        while (!estaVacia()) {
            desencolar();
        }
    }
};