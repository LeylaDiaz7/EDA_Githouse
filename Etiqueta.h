#pragma once
#include <string>

using namespace std;

class Etiqueta {
private:
    string nombre;
    string color;
public:
    Etiqueta() {
        this->nombre = " ";
        this->color = " ";
    }

    Etiqueta(string nombre, string color) {
        this->nombre = nombre;
        this->color = color;
    }

    string getNombre() {
        return this->nombre;
    }

    string getColor() {
        return this->color;
    }

    void setNombre(string n) {
        this->nombre = n;
    }

    void setColor(string s) {
        this->color = s;
    }

    string toString() {
        return "Etiqueta: [" + this->nombre + "] - Color: " + this->color;
    }
};