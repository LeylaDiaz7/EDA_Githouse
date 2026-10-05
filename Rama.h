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

    void recorrer(int nivel);
    int contarSubramas();
    Rama* buscarRama(string nombre);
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

Rama::~Rama() { delete subramas; }

string Rama::getNombre() { return nombre; }
ListaSimple<Rama*>* Rama::getSubramas() { return subramas; }
void Rama::setNombre(string n) { this->nombre = n; }
void Rama::agregarSubrama(Rama* subrama) {
    subramas->insertar(subrama);
}

void Rama::recorrer(int nivel) {
    string indent(nivel * 3, ' ');
    cout << indent << "- " << nombre << endl;

    Nodo<Rama*>* actual = subramas->getCabeza();
    while (actual != nullptr) {
        actual->getDato()->recorrer(nivel + 1);
        actual = actual->getSiguiente();
    }
}

int Rama::contarSubramas() {
    int total = subramas->getTamanio();
    Nodo<Rama*>* actual = subramas->getCabeza();
    while (actual != nullptr) {
        total += actual->getDato()->contarSubramas();
        actual = actual->getSiguiente();
    }
    return total;
}

Rama* Rama::buscarRama(string nombre) {
    if (this->nombre == nombre) return this;
    Nodo<Rama*>* actual = subramas->getCabeza();
    while (actual != nullptr) {
        Rama* encontrada = actual->getDato()->buscarRama(nombre);
        if (encontrada != nullptr) return encontrada;
        actual = actual->getSiguiente();
    }
    return nullptr;
}

string Rama::toString() {
    return "Rama [ID: " + to_string(getIdEntidad()) +
        ", Nombre: " + nombre +
        ", Subramas: " + to_string(subramas->getTamanio()) + "]";
}