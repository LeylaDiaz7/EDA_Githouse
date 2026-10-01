#pragma once
#include <iostream>
#include <functional> 
#include "NodoDoble.h"

using namespace std;

template <class T>
class ListaDoble {
private:
    NodoDoble<T>* cabeza;
    NodoDoble<T>* cola;
    int tamanio;

    void heapify(T* arr, int n, int i, function<bool(T, T)> comparador) {
        int raiz = i;
        int hijoIzquierdo = 2 * i + 1;
        int hijoDerecho = 2 * i + 2;

        if (hijoIzquierdo < n && comparador(arr[hijoIzquierdo], arr[raiz])) {
            raiz = hijoIzquierdo;
        }

        if (hijoDerecho < n && comparador(arr[hijoDerecho], arr[raiz])) {
            raiz = hijoDerecho;
        }

        if (raiz != i) {
            T temp = arr[i];
            arr[i] = arr[raiz];
            arr[raiz] = temp;

            heapify(arr, n, raiz, comparador);
        }
    }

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

    int getTamanio() {
        return this->tamanio;
    }

    void heapSort(function<bool(T, T)> comparador) {
        if (this->tamanio <= 1) return; 
        T* arr = new T[this->tamanio];
        NodoDoble<T>* actual = this->cabeza;
        for (int i = 0; i < this->tamanio; i++) {
            arr[i] = actual->getDato();
            actual = actual->getSiguiente();
        }

        for (int i = this->tamanio / 2 - 1; i >= 0; i--) {
            heapify(arr, this->tamanio, i, comparador);
        }

        for (int i = this->tamanio - 1; i > 0; i--) {
            T temp = arr[0];
            arr[0] = arr[i];
            arr[i] = temp;

            heapify(arr, i, 0, comparador);
        }

        actual = this->cabeza;
        for (int i = 0; i < this->tamanio; i++) {
            actual->setDato(arr[i]);
            actual = actual->getSiguiente();
        }

        delete[] arr;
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