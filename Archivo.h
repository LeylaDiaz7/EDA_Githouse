#pragma once
#include <iostream>
#include <string>
using namespace std;

class Archivo {
private:
    string nombre;
    string contenido;
    int tamanio;

public:
    Archivo() : nombre(""), contenido(""), tamanio(0) {}

    Archivo(string nombre, string contenido) {
        this->nombre = nombre;
        this->contenido = contenido;
        this->tamanio = (int)contenido.length();
    }

    string getNombre() { return nombre; }
    string getContenido() { return contenido; }
    int getTamanio() { return tamanio; }

    void setNombre(string n) { this->nombre = n; }
    void setContenido(string c) {
        this->contenido = c;
        this->tamanio = (int)c.length();
    }

    string toString() {
        return "Archivo [Nombre: " + nombre +
            " | Tamanio: " + to_string(tamanio) + " bytes]";
    }
};