#pragma once
#include <iostream>
#include <functional>
#include "Nodo.h"
#include "Utils.h"

using namespace Utils;
using namespace std;

template<typename T>
class Pila {
private:
    Nodo<T>* tope;
    int longitud;
    void insertarEnFondo(T dato);

public:
    Pila() {
        this->tope = nullptr;
        this->longitud = 0;
    }
    ~Pila() {
        vaciar();
    }

    void push(T v);
    void pop();
    T peek();
    bool estaVacia();
    int getLongitud();

    int contarSi(function<bool(T)> condicion);
    T buscarSi(function<bool(T)> condicion);

    void invertir();
    void listarCommitsPorAutor(string username);
    void listarCommitsConPalabra(string palabra);
    void vaciar();
};

template<class T>
void Pila<T>::push(T valor) {
    Nodo<T>* nuevo = new Nodo<T>(valor);
    nuevo->setSiguiente(tope);
    tope = nuevo;
    longitud++;
}

template<typename T>
void Pila<T>::pop() {
    if (estaVacia()) return;
    Nodo<T>* temp = tope;
    tope = tope->getSiguiente();
    delete temp;
    longitud--;
}

template<class T>
T Pila<T>::peek() {
    return tope ? tope->getDato() : T();
}

template<class T>
bool Pila<T>::estaVacia() {
    return tope == nullptr;
}

template<class T>
int Pila<T>::getLongitud() {
    return longitud;
}

template<class T>
int Pila<T>::contarSi(function<bool(T)> condicion) {
    int contador = 0;
    Nodo<T>* actual = tope;
    while (actual != nullptr) {
        if (condicion(actual->getDato())) {
            contador++;
        }
        actual = actual->getSiguiente();
    }
    return contador;
}

template<class T>
T Pila<T>::buscarSi(function<bool(T)> condicion) {
    Nodo<T>* actual = tope;
    while (actual != nullptr) {
        if (condicion(actual->getDato())) {
            return actual->getDato();
        }
        actual = actual->getSiguiente();
    }
    return T();
}

// --- MÉTODO RECURSIVO PRINCIPAL (RÚBRICA) ---
template<class T>
void Pila<T>::invertir() {
    if (!estaVacia()) {
        T datoTope = peek();
        pop();
        invertir(); // Llamada recursiva
        insertarEnFondo(datoTope);
    }
}

// --- MÉTODO RECURSIVO AUXILIAR (RÚBRICA) ---
template<class T>
void Pila<T>::insertarEnFondo(T dato) {
    if (estaVacia()) {
        push(dato);
    }
    else {
        T datoTope = peek();
        pop();
        insertarEnFondo(dato); // Llamada recursiva
        push(datoTope);
    }
}

template<class T>
void Pila<T>::listarCommitsPorAutor(string username) {
    int contador = 0;

    auto esDelAutor = [&username](T commit) {
        if (commit == nullptr) return false;
        if (commit->getAutor() == nullptr) return false;
        return commit->getAutor()->getUsername() == username;
        };

    cout << "\n \t--- COMMITS DEL AUTOR : '" << username << "' ---\n\n";

    if (estaVacia()) {
        cout << "[!] No hay commits en la pila.\n";
        return;
    }

    cout << " " << string(95, '-') << endl;
    cout << "| " << ajustarTexto("HASH", 10)
        << "| " << ajustarTexto("MENSAJE", 34)
        << "| " << ajustarTexto("ARCHIVOS", 20)
        << "|" << endl;
    cout << " " << string(95, '-') << endl;

    Nodo<T>* actual = tope;
    while (actual != nullptr) {
        T commit = actual->getDato();
        if (esDelAutor(commit)) {
            cout << "| " << ajustarTexto(commit->getHash(), 10)
                << "| " << ajustarTexto(commit->getMensaje(), 34)
                << "| " << ajustarTexto(commit->getArchivosModificados(), 20)
                << "|" << endl;
            contador++;
        }
        actual = actual->getSiguiente();
    }

    if (contador == 0) {
        cout << "[!] No se encontraron commits de '" << username << "'.\n";
    }
    else {
        cout << " " << string(95, '-') << endl;
        cout << " Total de commits de '" << username << "': " << contador << endl;
        cout << endl;
    }
}

template<class T>
void Pila<T>::listarCommitsConPalabra(string palabra) {
    int contador = 0;

    auto contienePalabra = [&palabra](T commit) {
        if (commit == nullptr) return false;
        string mensaje = commit->getMensaje();
        return mensaje.find(palabra) != string::npos;
        };

    Nodo<T>* actual = tope;
    while (actual != nullptr) {
        T commit = actual->getDato();
        if (contienePalabra(commit)) {
            cout << commit->toString() << endl;
            cout << endl;
            contador++;
        }
        actual = actual->getSiguiente();
    }

    if (contador == 0) {
        cout << "[!] No se encontraron commits con esa palabra.\n";
    }
    else {
        cout << "\n>>> Total: " << contador << " commit"
            << (contador > 1 ? "s " : " ")
            << "encontrado"
            << (contador > 1 ? "s." : ".") << endl;
    }
}

template<class T>
void Pila<T>::vaciar() {
    while (!estaVacia()) {
        pop();
    }
}