#pragma once
#include <iostream>
#include <string>
#include "Entidad.h"
#include "Usuario.h"

using namespace std;

class Issue : public Entidad {
private:
    string titulo;
    string descripcion;
    bool estado; 
    string etiqueta;
    int prioridad;
    Usuario asignado;

public:
    Issue();
    Issue(int id, string fechaCreacion, string titulo, string descripcion, string etiqueta, int prioridad);

    string getTitulo();
    string getDescripcion();
    bool getEstado();
    string getEtiqueta();
    int getPrioridad();
    Usuario getAsignado();

    void setTitulo(string t);
    void setDescripcion(string d);
    void setEtiqueta(string e);
    void setPrioridad(int p);

    void cerrar();
    void reabrir();
    void asignarA(Usuario u);

    string toString() override;
};


Issue::Issue() : Entidad() {
    this->titulo = "";
    this->descripcion = "";
    this->estado = true; 
    this->etiqueta = "";
    this->prioridad = 1;
}

Issue::Issue(int id, string fechaCreacion, string titulo, string descripcion, string etiqueta, int prioridad)
    : Entidad(id, fechaCreacion) {
    this->titulo = titulo;
    this->descripcion = descripcion;
    this->estado = true;
    this->etiqueta = etiqueta;
    this->prioridad = prioridad;
}

string Issue::getTitulo() { return titulo; }
string Issue::getDescripcion() { return descripcion; }
bool Issue::getEstado() { return estado; }
string Issue::getEtiqueta() { return etiqueta; }
int Issue::getPrioridad() { return prioridad; }
Usuario Issue::getAsignado() { return asignado; }

void Issue::setTitulo(string t) { this->titulo = t; }
void Issue::setDescripcion(string d) { this->descripcion = d; }
void Issue::setEtiqueta(string e) { this->etiqueta = e; }
void Issue::setPrioridad(int p) { this->prioridad = p; }

void Issue::cerrar() {
    this->estado = false;
}

void Issue::reabrir() {
    this->estado = true;
}

void Issue::asignarA(Usuario u) {
    this->asignado = u;
}

string Issue::toString() {
    string estadoStr = estado ? "Abierto" : "Cerrado";
    return "Issue [ID: " + to_string(getIdEntidad()) +
        ", Titulo: " + titulo +
        ", Estado: " + estadoStr +
        ", Prioridad: " + to_string(prioridad) +
        ", Etiqueta: " + etiqueta +
        ", Asignado a: " + asignado.getNombre() + "]";
}