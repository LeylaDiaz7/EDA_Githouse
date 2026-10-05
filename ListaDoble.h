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

    void mergeSortAux(T* arr, int izq, int der, function<bool(T, T)> comp) {
        if (izq >= der) return;
        int medio = (izq + der) / 2;
        mergeSortAux(arr, izq, medio, comp);
        mergeSortAux(arr, medio + 1, der, comp);
        merge(arr, izq, medio, der, comp);
    }

    void merge(T* arr, int izq, int medio, int der, function<bool(T, T)> comp) {
        int n1 = medio - izq + 1;
        int n2 = der - medio;
        T* L = new T[n1];
        T* R = new T[n2];

        for (int i = 0; i < n1; i++) L[i] = arr[izq + i];
        for (int j = 0; j < n2; j++) R[j] = arr[medio + 1 + j];

        int i = 0, j = 0, k = izq;
        while (i < n1 && j < n2) {
            if (comp(L[i], R[j])) arr[k++] = L[i++];
            else arr[k++] = R[j++];
        }
        while (i < n1) arr[k++] = L[i++];
        while (j < n2) arr[k++] = R[j++];

        delete[] L;
        delete[] R;
    }

public:
    ListaDoble() {
        this->cabeza = nullptr;
        this->cola = nullptr;
        this->tamanio = 0;
    }

    ~ListaDoble() {
        NodoDoble<T>* actual = this->cabeza;
        while (actual != nullptr) {
            NodoDoble<T>* siguiente = actual->getSiguiente();
            delete actual;
            actual = siguiente;
        }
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

    bool estaVacia() {
        return this->cabeza == nullptr;
    }

    NodoDoble<T>* getCabeza() { return this->cabeza; }
    NodoDoble<T>* getCola() { return this->cola; }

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

    void mergeSort(function<bool(T, T)> comparador) {
        if (tamanio <= 1) return;

        T* arr = new T[tamanio];
        NodoDoble<T>* act = cabeza;
        for (int i = 0; i < tamanio; i++) {
            arr[i] = act->getDato();
            act = act->getSiguiente();
        }

        mergeSortAux(arr, 0, tamanio - 1, comparador);

        act = cabeza;
        for (int i = 0; i < tamanio; i++) {
            act->setDato(arr[i]);
            act = act->getSiguiente();
        }

        delete[] arr;
    }

    int contarSi(function<bool(T)> condicion) {
        int contador = 0;
        NodoDoble<T>* actual = cabeza;
        while (actual != nullptr) {
            if (condicion(actual->getDato())) contador++;
            actual = actual->getSiguiente();
        }
        return contador;
    }

    T buscarSi(function<bool(T)> condicion) {
        NodoDoble<T>* actual = cabeza;
        while (actual != nullptr) {
            if (condicion(actual->getDato())) return actual->getDato();
            actual = actual->getSiguiente();
        }
        return T();
    }

    void listarSi(function<bool(T)> condicion) {
        NodoDoble<T>* actual = cabeza;
        bool encontrado = false;
        while (actual != nullptr) {
            if (condicion(actual->getDato())) {
                cout << actual->getDato()->toString() << endl;
                encontrado = true;
            }
            actual = actual->getSiguiente();
        }
        if (!encontrado)
            cout << "[!] No se encontraron elementos que cumplan la condicion.\n";
    }
};