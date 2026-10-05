#pragma once
#include <iostream>
#include <functional>
#include "Nodo.h"

using namespace std;

template <class T>
class ListaCircular {
private:
    Nodo<T>* cabeza;
    Nodo<T>* cola;
    int tamanio;

    void recorrerRecursivoAux(Nodo<T>* actual, Nodo<T>* inicio) {
        if (actual == nullptr) return;
        cout << actual->getDato()->toString() << endl;
        if (actual->getSiguiente() == inicio) return;
        recorrerRecursivoAux(actual->getSiguiente(), inicio);
    }

public:
    ListaCircular() {
        this->cabeza = nullptr;
        this->cola = nullptr;
        this->tamanio = 0;
    }

    ~ListaCircular() { vaciar(); }

    void insertar(T dato) {
        Nodo<T>* nuevo = new Nodo<T>(dato);
        if (cabeza == nullptr) {
            cabeza = nuevo;
            cola = nuevo;
            nuevo->setSiguiente(nuevo); 
        }
        else {
            nuevo->setSiguiente(cabeza);
            cola->setSiguiente(nuevo);
            cola = nuevo;
        }
        tamanio++;
    }

    void eliminar(int posicion) {
        if (cabeza == nullptr || posicion < 0 || posicion >= tamanio) return;

        Nodo<T>* aEliminar = cabeza;
        Nodo<T>* anterior = cola;

        for (int i = 0; i < posicion; i++) {
            anterior = aEliminar;
            aEliminar = aEliminar->getSiguiente();
        }

        if (tamanio == 1) {
            cabeza = nullptr;
            cola = nullptr;
        }
        else {
            anterior->setSiguiente(aEliminar->getSiguiente());
            if (aEliminar == cabeza) cabeza = aEliminar->getSiguiente();
            if (aEliminar == cola) cola = anterior;
        }
        delete aEliminar;
        tamanio--;
    }

    void recorrer() {
        if (cabeza == nullptr) {
            cout << "[!] La lista circular esta vacia.\n";
            return;
        }
        Nodo<T>* actual = cabeza;
        do {
            cout << actual->getDato()->toString() << endl;
            actual = actual->getSiguiente();
        } while (actual != cabeza);
    }

    void rotar() {
        if (cabeza == nullptr || tamanio <= 1) return;
        cabeza = cabeza->getSiguiente();
        cola = cola->getSiguiente();
    }

    void recorrerRecursivo() {
        if (estaVacia()) {
            cout << "[!] La lista circular esta vacia.\n";
            return;
        }
        recorrerRecursivoAux(cabeza, cabeza);
    }

    T buscarSi(function<bool(T)> condicion) {
        if (cabeza == nullptr) return T();
        Nodo<T>* actual = cabeza;
        do {
            if (condicion(actual->getDato())) return actual->getDato();
            actual = actual->getSiguiente();
        } while (actual != cabeza);
        return T();
    }

    int contarSi(function<bool(T)> condicion) {
        if (cabeza == nullptr) return 0;
        int contador = 0;
        Nodo<T>* actual = cabeza;
        do {
            if (condicion(actual->getDato())) contador++;
            actual = actual->getSiguiente();
        } while (actual != cabeza);
        return contador;
    }

    void listarSi(function<bool(T)> condicion) {
        if (cabeza == nullptr) return;
        bool encontrado = false;
        Nodo<T>* actual = cabeza;
        do {
            if (condicion(actual->getDato())) {
                cout << actual->getDato()->toString() << endl;
                encontrado = true;
            }
            actual = actual->getSiguiente();
        } while (actual != cabeza);
        if (!encontrado)
            cout << "[!] No se encontraron elementos con esa condicion.\n";
    }

    int getTamanio() { return tamanio; }
    bool estaVacia() { return cabeza == nullptr; }

    void vaciar() {
        while (!estaVacia()) eliminar(0);
    }
};