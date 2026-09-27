#pragma once
#include <iostream>
#include "NodoDoble.h"

using namespace std;

template <class T>
class ListaDoble {
private:
    NodoDoble<T>* cabeza;
    NodoDoble<T>* cola;
    int tamanio;

public:
    ListaDoble() {
        this->cabeza = nullptr;
        this->cola = nullptr;
        this->tamanio = 0;
    }

    void insertar(T dato) {
        NodoDoble<T>* nuevoNodo = new NodoDoble<T>(dato);
        if (this->cabeza == nullptr) {
            this->cabeza = nuevoNodo;
            this->cola = nuevoNodo;
        }
        else {
            this->cola->setSiguiente(nuevoNodo);
            nuevoNodo->setAnterior(this->cola);
            this->cola = nuevoNodo;
        }
        this->tamanio++;
    }

    void recorrerHaciaAdelante() {
        NodoDoble<T>* auxiliar = this->cabeza;
        while (auxiliar != nullptr) {
            cout << auxiliar->getDato()->toString() << endl;
            auxiliar = auxiliar->getSiguiente();
        }
    }

    void recorrerHaciaAtras() {
        NodoDoble<T>* auxiliar = this->cola;
        while (auxiliar != nullptr) {
            cout << auxiliar->getDato()->toString() << endl;
            auxiliar = auxiliar->getAnterior();
        }
    }

    int getTamanio() {
        return this->tamanio;
    }

    ~ListaDoble() {
        NodoDoble<T>* actual = this->cabeza;
        while (actual != nullptr) {
            NodoDoble<T>* siguiente = actual->getSiguiente();
            delete actual;
            actual = siguiente;
        }
    }
};