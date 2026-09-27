#pragma once

template <class T>
class NodoDoble {
private:
    T dato;
    NodoDoble<T>* siguiente;
    NodoDoble<T>* anterior;

public:
    NodoDoble(T dato) {
        this->dato = dato;
        this->siguiente = nullptr;
        this->anterior = nullptr;
    }

    T getDato() {
        return this->dato;
    }

    NodoDoble<T>* getSiguiente() {
        return this->siguiente;
    }

    NodoDoble<T>* getAnterior() {
        return this->anterior;
    }

    void setDato(T dato) {
        this->dato = dato;
    }

    void setSiguiente(NodoDoble<T>* siguiente) {
        this->siguiente = siguiente;
    }

    void setAnterior(NodoDoble<T>* anterior) {
        this->anterior = anterior;
    }
};