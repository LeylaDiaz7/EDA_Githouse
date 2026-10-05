#pragma once
#include <iostream>
#include <string>
#include "Entidad.h"

using namespace std;

class Notificacion : public Entidad {
private:
    string mensaje;
    string tipo; //Commit, PullRequest o Issue
    bool leido;
    string fecha;

public:

    Notificacion() : Entidad() {
        this->mensaje = "";
        this->tipo = "";
        this->leido = false;
        this->fecha = "";
    }

    Notificacion(int id, string fechaCreacion, string mensaje, string tipo, bool leido, string fecha)
        : Entidad(id, fechaCreacion) {
        this->mensaje = mensaje;
        this->tipo = tipo;
        this->leido = leido;
        this->fecha = fecha;
    }

    string getMensaje();
    string getTipo();
    bool estaLeido();
    string getFecha();

    void setMensaje(string m);
    void setTipo(string t);
    void setLeido(bool l);
    void setFecha(string f);
    void marcarLeido();
    string toString();
};

string Notificacion::getMensaje() {
    return mensaje; 
}
string Notificacion::getTipo() { 
    return tipo; 
}
bool Notificacion:: estaLeido() { 
    return leido; 
}
string Notificacion::getFecha() { 
    return fecha; 
}

void Notificacion::setMensaje(string m) { 
    this->mensaje = m; 
}
void Notificacion::setTipo(string t) { 
    this->tipo = t; 
}
void Notificacion::setLeido(bool l) { 
    this->leido = l; 
}
void Notificacion::setFecha(string f) { this->fecha = f; }

void Notificacion::marcarLeido() { this->leido = true; }

string Notificacion::toString() {
    return "Notificacion [ ID: " + to_string(getIdEntidad()) +
        ", Tipo: " + tipo +
        ", Mensaje: " + mensaje +
        ", Leido: " + (leido ? "Si" : "No") +
        ", Fecha: " + fecha + "]";
}