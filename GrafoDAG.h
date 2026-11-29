#pragma once
#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <functional>

using namespace std;

template <class T>
class GrafoDAG {
private:
    struct Vertice {
        T dato;
        vector<int> adyacentes;
    };

    vector<Vertice> vertices;

    int obtenerIndice(T dato) {
        for (int i = 0; i < (int)vertices.size(); i++) {
            if (vertices[i].dato == dato) return i;
        }
        return -1;
    }

    bool existeCaminoDFS(int actual, int destino, vector<bool>& visitado) {
        if (actual == destino) return true;
        visitado[actual] = true;
        for (int vecino : vertices[actual].adyacentes) {
            if (!visitado[vecino]) {
                if (existeCaminoDFS(vecino, destino, visitado)) return true;
            }
        }
        return false;
    }

    void dfsAux(int indice, vector<bool>& visitado, function<void(T)> accion) {
        visitado[indice] = true;
        accion(vertices[indice].dato);
        for (int vecino : vertices[indice].adyacentes) {
            if (!visitado[vecino]) {
                dfsAux(vecino, visitado, accion);
            }
        }
    }

    void topologicoAux(int indice, vector<bool>& visitado, stack<T>& pila) {
        visitado[indice] = true;
        for (int vecino : vertices[indice].adyacentes) {
            if (!visitado[vecino]) {
                topologicoAux(vecino, visitado, pila);
            }
        }
        pila.push(vertices[indice].dato);
    }

public:
    GrafoDAG() {}

    bool agregarVertice(T dato) {
        if (obtenerIndice(dato) != -1) return false;
        Vertice v;
        v.dato = dato;
        vertices.push_back(v);
        return true;
    }

    bool agregarArista(T origen, T destino) {
        int idxOrigen = obtenerIndice(origen);
        int idxDestino = obtenerIndice(destino);

        if (idxOrigen == -1 || idxDestino == -1) return false;
        if (idxOrigen == idxDestino) return false;

        for (int v : vertices[idxOrigen].adyacentes) {
            if (v == idxDestino) return false;
        }

        vector<bool> visitado(vertices.size(), false);
        if (existeCaminoDFS(idxDestino, idxOrigen, visitado)) {
            return false;
        }

        vertices[idxOrigen].adyacentes.push_back(idxDestino);
        return true;
    }

    void recorrerBFS(T inicio, function<void(T)> accion) {
        int idxInicio = obtenerIndice(inicio);
        if (idxInicio == -1) return;

        vector<bool> visitado(vertices.size(), false);
        queue<int> cola;

        visitado[idxInicio] = true;
        cola.push(idxInicio);

        while (!cola.empty()) {
            int actual = cola.front();
            cola.pop();
            accion(vertices[actual].dato);

            for (int vecino : vertices[actual].adyacentes) {
                if (!visitado[vecino]) {
                    visitado[vecino] = true;
                    cola.push(vecino);
                }
            }
        }
    }

    void recorrerDFS(T inicio, function<void(T)> accion) {
        int idxInicio = obtenerIndice(inicio);
        if (idxInicio == -1) return;

        vector<bool> visitado(vertices.size(), false);
        dfsAux(idxInicio, visitado, accion);
    }

    vector<T> ordenamientoTopologico() {
        vector<bool> visitado(vertices.size(), false);
        stack<T> pila;

        for (int i = 0; i < (int)vertices.size(); i++) {
            if (!visitado[i]) {
                topologicoAux(i, visitado, pila);
            }
        }

        vector<T> resultado;
        while (!pila.empty()) {
            resultado.push_back(pila.top());
            pila.pop();
        }
        return resultado;
    }

    int gradoEntrada(T dato) {
        int idx = obtenerIndice(dato);
        if (idx == -1) return 0;

        int grado = 0;
        for (int i = 0; i < (int)vertices.size(); i++) {
            for (int vecino : vertices[i].adyacentes) {
                if (vecino == idx) grado++;
            }
        }
        return grado;
    }

    vector<T> obtenerMerges() {
        vector<T> merges;
        for (int i = 0; i < (int)vertices.size(); i++) {
            if (gradoEntrada(vertices[i].dato) >= 2) {
                merges.push_back(vertices[i].dato);
            }
        }
        return merges;
    }

    vector<T> obtenerHijos(T dato) {
        vector<T> hijos;
        int idx = obtenerIndice(dato);
        if (idx == -1) return hijos;
        for (int vecino : vertices[idx].adyacentes) {
            hijos.push_back(vertices[vecino].dato);
        }
        return hijos;
    }

    T buscarSi(function<bool(T)> condicion) {
        for (int i = 0; i < (int)vertices.size(); i++) {
            if (condicion(vertices[i].dato)) return vertices[i].dato;
        }
        return T();
    }

    int getCantidadVertices() { return (int)vertices.size(); }

    int getCantidadAristas() {
        int total = 0;
        for (const auto& v : vertices) total += (int)v.adyacentes.size();
        return total;
    }

    bool estaVacio() { return vertices.empty(); }

    vector<T> obtenerTodos() {
        vector<T> todos;
        for (const auto& v : vertices) todos.push_back(v.dato);
        return todos;
    }
};