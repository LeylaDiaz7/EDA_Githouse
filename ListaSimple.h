#pragma once
#include <iostream>
#include "Nodo.h"

using namespace std;

template <class T>
class ListaSimple {
private:
    Nodo<T>* cabeza;
    int tamanio;

public:
    ListaSimple() {
        this->cabeza = nullptr;
        this->tamanio = 0;
    }

    void insertar(T dato) {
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

    void eliminar(int posicion) {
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

    void recorrer() {
        Nodo<T>* auxiliar = this->cabeza;
        while (auxiliar != nullptr) {
            cout << auxiliar->getDato()->toString() << endl; 
            auxiliar = auxiliar->getSiguiente();
        }
    }

    int getTamanio() {
        return this->tamanio;
    }

    ~ListaSimple() {
        while (this->cabeza != nullptr) {
            eliminar(0);
        }
    }
};