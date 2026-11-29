#pragma once
#include <iostream>
#include <string>
#include <algorithm>
#include <functional>
#include "Archivo.h"
#include "Pantalla.h"
#include "Colores.h"

using namespace std;

template <class T>
class NodoAVL {
public:
    T* dato;
    NodoAVL<T>* izquierdo;
    NodoAVL<T>* derecho;
    int altura;

    NodoAVL(T* d) {
        this->dato = d;
        this->izquierdo = nullptr;
        this->derecho = nullptr;
        this->altura = 1;
    }
};

template <class T>
class ArbolAVL {
private:
    NodoAVL<T>* raiz;
    int cantidadNodos;

    // --- Utilidades de altura y balance ---
    int altura(NodoAVL<T>* n) { return n ? n->altura : 0; }
    int factorBalance(NodoAVL<T>* n) { return n ? altura(n->izquierdo) - altura(n->derecho) : 0; }

    void actualizarAltura(NodoAVL<T>* n) {
        if (n) n->altura = 1 + max(altura(n->izquierdo), altura(n->derecho));
    }

    // --- Rotaciones ---
    NodoAVL<T>* rotarDerecha(NodoAVL<T>* y) {
        NodoAVL<T>* x = y->izquierdo;
        NodoAVL<T>* T2 = x->derecho;
        x->derecho = y;
        y->izquierdo = T2;
        actualizarAltura(y);
        actualizarAltura(x);
        return x;
    }

    NodoAVL<T>* rotarIzquierda(NodoAVL<T>* x) {
        NodoAVL<T>* y = x->derecho;
        NodoAVL<T>* T2 = y->izquierdo;
        y->izquierdo = x;
        x->derecho = T2;
        actualizarAltura(x);
        actualizarAltura(y);
        return y;
    }

    // --- Insercion balanceada (recibe el comparador) ---
    NodoAVL<T>* insertarRecursivo(NodoAVL<T>* nodo, T* dato, bool& insertado, function<bool(T*, T*)> comparador) {
        if (nodo == nullptr) {
            insertado = true;
            return new NodoAVL<T>(dato);
        }

        if (comparador(dato, nodo->dato)) {
            nodo->izquierdo = insertarRecursivo(nodo->izquierdo, dato, insertado, comparador);
        }
        else if (comparador(nodo->dato, dato)) {
            nodo->derecho = insertarRecursivo(nodo->derecho, dato, insertado, comparador);
        }
        else {
            insertado = false; // Son iguales
            return nodo;
        }

        actualizarAltura(nodo);
        int balance = factorBalance(nodo);

        // Rotaciones
        if (balance > 1 && comparador(dato, nodo->izquierdo->dato))
            return rotarDerecha(nodo);
        if (balance < -1 && comparador(nodo->derecho->dato, dato))
            return rotarIzquierda(nodo);
        if (balance > 1 && comparador(nodo->izquierdo->dato, dato)) {
            nodo->izquierdo = rotarIzquierda(nodo->izquierdo);
            return rotarDerecha(nodo);
        }
        if (balance < -1 && comparador(dato, nodo->derecho->dato)) {
            nodo->derecho = rotarDerecha(nodo->derecho);
            return rotarIzquierda(nodo);
        }
        return nodo;
    }

    // --- Busqueda (recibe comparador) ---
    NodoAVL<T>* buscarRecursivo(NodoAVL<T>* nodo, T* dato, function<bool(T*, T*)> comparador) {
        if (nodo == nullptr) return nullptr;
        if (!comparador(dato, nodo->dato) && !comparador(nodo->dato, dato)) return nodo; // Son iguales
        if (comparador(dato, nodo->dato))
            return buscarRecursivo(nodo->izquierdo, dato, comparador);
        return buscarRecursivo(nodo->derecho, dato, comparador);
    }

    // --- Nodo minimo ---
    NodoAVL<T>* nodoMinimo(NodoAVL<T>* nodo) {
        NodoAVL<T>* actual = nodo;
        while (actual && actual->izquierdo != nullptr) {
            actual = actual->izquierdo;
        }
        return actual;
    }

    // --- Rebalancear ---
    NodoAVL<T>* rebalancear(NodoAVL<T>* nodo) {
        if (nodo == nullptr) return nullptr;
        actualizarAltura(nodo);
        int balance = factorBalance(nodo);

        if (balance > 1 && factorBalance(nodo->izquierdo) >= 0) return rotarDerecha(nodo);
        if (balance > 1 && factorBalance(nodo->izquierdo) < 0) {
            nodo->izquierdo = rotarIzquierda(nodo->izquierdo);
            return rotarDerecha(nodo);
        }
        if (balance < -1 && factorBalance(nodo->derecho) <= 0) return rotarIzquierda(nodo);
        if (balance < -1 && factorBalance(nodo->derecho) > 0) {
            nodo->derecho = rotarDerecha(nodo->derecho);
            return rotarIzquierda(nodo);
        }
        return nodo;
    }

    // --- Eliminacion (recibe comparador) ---
    NodoAVL<T>* eliminarRecursivo(NodoAVL<T>* nodo, T* dato, bool& eliminado, T*& datoEliminado, function<bool(T*, T*)> comparador) {
        if (nodo == nullptr) return nullptr;

        if (comparador(dato, nodo->dato)) {
            nodo->izquierdo = eliminarRecursivo(nodo->izquierdo, dato, eliminado, datoEliminado, comparador);
        }
        else if (comparador(nodo->dato, dato)) {
            nodo->derecho = eliminarRecursivo(nodo->derecho, dato, eliminado, datoEliminado, comparador);
        }
        else {
            eliminado = true;
            datoEliminado = nodo->dato;

            if (nodo->izquierdo == nullptr || nodo->derecho == nullptr) {
                NodoAVL<T>* temp = nodo->izquierdo ? nodo->izquierdo : nodo->derecho;
                if (temp == nullptr) { delete nodo; return nullptr; }
                else {
                    NodoAVL<T>* aBorrar = nodo;
                    aBorrar->dato = temp->dato;
                    aBorrar->izquierdo = temp->izquierdo;
                    aBorrar->derecho = temp->derecho;
                    aBorrar->altura = temp->altura;
                    delete temp;
                    return aBorrar;
                }
            }
            else {
                NodoAVL<T>* sucesor = nodoMinimo(nodo->derecho);
                T* datoTemp = nodo->dato;
                nodo->dato = sucesor->dato;
                sucesor->dato = datoTemp;

                bool dummy = false;
                T* dummyDato = nullptr;
                nodo->derecho = eliminarRecursivo(nodo->derecho, sucesor->dato, dummy, dummyDato, comparador);
            }
        }
        return rebalancear(nodo);
    }

    // --- Recorridos para consola ---
    void inOrdenRecursivo(NodoAVL<T>* nodo) {
        if (nodo == nullptr) return;
        inOrdenRecursivo(nodo->izquierdo);
        cout << "  " << nodo->dato->toString() << endl;
        inOrdenRecursivo(nodo->derecho);
    }

    // --- Llenar arreglo para la UI ---
    void llenarArreglo(NodoAVL<T>* nodo, T** arreglo, int& contador, int maximo) {
        if (nodo == nullptr || contador >= maximo) return;
        llenarArreglo(nodo->izquierdo, arreglo, contador, maximo);
        if (contador < maximo) arreglo[contador++] = nodo->dato;
        llenarArreglo(nodo->derecho, arreglo, contador, maximo);
    }

    // --- Destruir ---
    void destruirRecursivo(NodoAVL<T>* nodo) {
        if (nodo == nullptr) return;
        destruirRecursivo(nodo->izquierdo);
        destruirRecursivo(nodo->derecho);
        if (nodo->dato != nullptr) {
            delete nodo->dato;
            nodo->dato = nullptr;
        }
        delete nodo;
    }

    void contarExtensiones(NodoAVL<T>* nodo, string extension, int& contador) {
        if (nodo == nullptr) return;
        contarExtensiones(nodo->izquierdo, extension, contador);
        string nombre = nodo->dato->toString();
        if (nombre.find(extension) != string::npos) contador++;
        contarExtensiones(nodo->derecho, extension, contador);
    }

    void buscarEnContenido(NodoAVL<T>* nodo, string palabra, T** resultados, int& encontrados) {
        if (nodo == nullptr) return;
        buscarEnContenido(nodo->izquierdo, palabra, resultados, encontrados);
        if (nodo->dato->toString().find(palabra) != string::npos) {
            resultados[encontrados++] = nodo->dato;
        }
        buscarEnContenido(nodo->derecho, palabra, resultados, encontrados);
    }

public:
    ArbolAVL() { this->raiz = nullptr; this->cantidadNodos = 0; }
    ~ArbolAVL() { destruirRecursivo(raiz); }

    bool insertar(T* dato, function<bool(T*, T*)> comparador) {
        bool insertado = false;
        raiz = insertarRecursivo(raiz, dato, insertado, comparador);
        if (insertado) cantidadNodos++;
        return insertado;
    }

    T* buscar(T* dato, function<bool(T*, T*)> comparador) {
        NodoAVL<T>* encontrado = buscarRecursivo(raiz, dato, comparador);
        return encontrado ? encontrado->dato : nullptr;
    }

    T* eliminar(T* dato, function<bool(T*, T*)> comparador) {
        bool eliminado = false;
        T* datoEliminado = nullptr;
        raiz = eliminarRecursivo(raiz, dato, eliminado, datoEliminado, comparador);
        if (eliminado) { cantidadNodos--; return datoEliminado; }
        return nullptr;
    }

    void listarDatos() {
        if (raiz == nullptr) { cout << "[!] El arbol esta vacio.\n"; return; }
        inOrdenRecursivo(raiz);
    }

    int obtenerDatosInOrden(T** arreglo, int maximo) {
        int contador = 0;
        llenarArreglo(raiz, arreglo, contador, maximo);
        return contador;
    }

    int obtenerArchivosInOrden(T** arreglo, int maximo) {
        return obtenerDatosInOrden(arreglo, maximo);
    }

    bool estaVacio() { return raiz == nullptr; }
    int getCantidadNodos() { return cantidadNodos; }
    int getAltura() { return altura(raiz); }

    int contarArchivosPorExtension(string ext) {
        int cont = 0; contarExtensiones(raiz, ext, cont); return cont;
    }

    int buscarArchivosConPalabra(string palabra, T** resultados) {
        int encontrados = 0; buscarEnContenido(raiz, palabra, resultados, encontrados); return encontrados;
    }

    void dibujarArbolEnPantalla(int x, int y, int espacioX) {
        dibujarNodos(raiz, x, y, espacioX);
    }

    void dibujarNodos(NodoAVL<T>* nodo, int x, int y, int espacioX) {
        if (nodo == nullptr) return;
        string nombre = nodo->dato->getNombre();
        if (nombre.length() > 12) nombre = nombre.substr(0, 10) + "..";

        Pantalla::escribirEn(x, y, "[" + nombre + "]", Amarillo, ColorFondo1);
        int nuevoEspacio = espacioX / 2;
        if (nuevoEspacio < 12) nuevoEspacio = 12;

        if (nodo->izquierdo != nullptr) {
            Pantalla::escribirEn(x - (nuevoEspacio / 2), y + 1, "/", ColorFondo3, ColorFondo1);
            dibujarNodos(nodo->izquierdo, x - nuevoEspacio, y + 2, nuevoEspacio);
        }
        if (nodo->derecho != nullptr) {
            Pantalla::escribirEn(x + (nuevoEspacio / 2), y + 1, "\\", ColorFondo3, ColorFondo1);
            dibujarNodos(nodo->derecho, x + nuevoEspacio, y + 2, nuevoEspacio);
        }
    }
};