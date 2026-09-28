#pragma once
#include <iostream>
#include <string>
#include "Entidad.h"
#include "ListaSimple.h"

using namespace std;

class Rama : public Entidad {
private:
    string nombre;
    ListaSimple<Rama*>* subramas;

public:
    Rama();
    Rama(int id, string fechaCreacion, string nombre);
    ~Rama();

    string getNombre();
    ListaSimple<Rama*>* getSubramas();
    void setNombre(string n);
    void agregarSubrama(Rama* subrama);
    string toString();
};

Rama::Rama() : Entidad() {
    this->nombre = "";
    this->subramas = new ListaSimple<Rama*>();
}

Rama::Rama(int id, string fechaCreacion, string nombre)
    : Entidad(id, fechaCreacion) {
    this->nombre = nombre;
    this->subramas = new ListaSimple<Rama*>();
}

Rama::~Rama() {
    delete subramas;
}

string Rama::getNombre() { return nombre; }
ListaSimple<Rama*>* Rama::getSubramas() { return subramas; }

void Rama::setNombre(string n) { this->nombre = n; }

void Rama::agregarSubrama(Rama* subrama) {
    subramas->insertar(subrama);
}

string Rama::toString() {
    return "Rama [ID: " + to_string(getIdEntidad()) +
        ", Nombre: " + nombre +
        ", Subramas: " + to_string(subramas->getTamanio()) + "]";
}