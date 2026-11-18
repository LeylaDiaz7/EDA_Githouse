#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include <functional>

using namespace std;
template <class K, class V>
class HashNodo {
private:
    K clave;
    V valor;
    HashNodo<K, V>* siguiente;

public:
    HashNodo(K clave, V valor) {
        this->clave = clave;
        this->valor = valor;
        this->siguiente = nullptr;
    }

    K getClave() { return clave; }
    V getValor() { return valor; }
    HashNodo<K, V>* getSiguiente() { return siguiente; }

    void setValor(V valor) { this->valor = valor; }
    void setSiguiente(HashNodo<K, V>* siguiente) { this->siguiente = siguiente; }
};

template <class K, class V>
class HashTable {
private:
    HashNodo<K, V>** tabla;
    int capacidad;
    int cantidadElementos;

    int funcionHashPropia(K clave) {
        stringstream ss;
        ss << clave;
        string strClave = ss.str();

        long long valorHash = 0;
        const int p = 53;
        const int m = 1e9 + 9; 
        long long p_pow = 1;

        for (char c : strClave) {
            valorHash = (valorHash + c * p_pow) % m;
            p_pow = (p_pow * p) % m;
        }

        return (valorHash % capacidad + capacidad) % capacidad;
    }

public:
    HashTable(int capacidad = 100) {
        this->capacidad = capacidad;
        this->cantidadElementos = 0;
        this->tabla = new HashNodo<K, V>* [capacidad];
        for (int i = 0; i < capacidad; i++) {
            this->tabla[i] = nullptr;
        }
    }

    ~HashTable() {
        vaciar();
        delete[] tabla;
    }

    void insertar(K clave, V valor) {
        int indice = funcionHashPropia(clave);
        HashNodo<K, V>* actual = tabla[indice];

        while (actual != nullptr) {
            if (actual->getClave() == clave) {
                actual->setValor(valor);
                return;
            }
            actual = actual->getSiguiente();
        }

        HashNodo<K, V>* nuevoNodo = new HashNodo<K, V>(clave, valor);
        nuevoNodo->setSiguiente(tabla[indice]);
        tabla[indice] = nuevoNodo;
        cantidadElementos++;
    }

    V buscar(K clave) {
        int indice = funcionHashPropia(clave);
        HashNodo<K, V>* actual = tabla[indice];

        while (actual != nullptr) {
            if (actual->getClave() == clave) {
                return actual->getValor();
            }
            actual = actual->getSiguiente();
        }
        return V();
    }

    void eliminar(K clave) {
        int indice = funcionHashPropia(clave);
        HashNodo<K, V>* actual = tabla[indice];
        HashNodo<K, V>* anterior = nullptr;

        while (actual != nullptr && actual->getClave() != clave) {
            anterior = actual;
            actual = actual->getSiguiente();
        }

        if (actual == nullptr) return; 

        if (anterior == nullptr) {
            tabla[indice] = actual->getSiguiente();
        }
        else {
            anterior->setSiguiente(actual->getSiguiente());
        }

        delete actual;
        cantidadElementos--;
    }

    void recorrerSi(function<void(K, V)> accion) {
        for (int i = 0; i < capacidad; i++) {
            HashNodo<K, V>* actual = tabla[i];
            while (actual != nullptr) {
                accion(actual->getClave(), actual->getValor());
                actual = actual->getSiguiente();
            }
        }
    }

    bool estaVacia() {
        return cantidadElementos == 0;
    }

    int getCantidadElementos() {
        return cantidadElementos;
    }

    void vaciar() {
        for (int i = 0; i < capacidad; i++) {
            HashNodo<K, V>* actual = tabla[i];
            while (actual != nullptr) {
                HashNodo<K, V>* aEliminar = actual;
                actual = actual->getSiguiente();
                delete aEliminar;
            }
            tabla[i] = nullptr;
        }
        cantidadElementos = 0;
    }
};