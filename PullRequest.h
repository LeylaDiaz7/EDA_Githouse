#pragma once
#include <iostream>
#include <string>
#include "Entidad.h"
#include "Usuario.h"

using namespace std;

class PullRequest : public Entidad {
private:
    string titulo;
    string ramaOrigen;
    string ramaDestino;
	string estado; // abierto, cerrado, fusionado
    int prioridad; // 1 = Baja, 2 = Media, 3 = Alta
    Usuario autor;
    Usuario revisor;

public:

    PullRequest();

    PullRequest(int id, string fechaCreacion, string titulo, string ramaOrigen, string ramaDestino, string estado, int prioridad, Usuario autor, Usuario revisor);

    string getTitulo();
    string getRamaOrigen();
    string getRamaDestino();
    string getEstado();
    int getPrioridad();
    Usuario getAutor();
    Usuario getRevisor();

    void setTitulo(string t);
    void setRamaOrigen(string r);
    void setRamaDestino(string r);
    void setEstado(string e);
    void setPrioridad(int p);
    void setAutor(Usuario a);
    void setRevisor(Usuario r);
    void aprobar();
    void rechazar();
    void mergear();

    string toString();
};

PullRequest::PullRequest() : Entidad() {
    this->titulo = "";
    this->ramaOrigen = "";
    this->ramaDestino = "";
    this->estado = "abierto";
    this->prioridad = 1;
}

PullRequest::PullRequest(int id, string fechaCreacion, string titulo, string ramaOrigen,
    string ramaDestino, string estado, int prioridad, Usuario autor, Usuario revisor)
    : Entidad(id, fechaCreacion) {
    this->titulo = titulo;
    this->ramaOrigen = ramaOrigen;
    this->ramaDestino = ramaDestino;
    this->estado = estado;
    this->prioridad = prioridad;
    this->autor = autor;
    this->revisor = revisor;
}

string PullRequest::getTitulo() {
    return titulo;
}
string PullRequest::getRamaOrigen() {
    return ramaOrigen;
}
string PullRequest::getRamaDestino() { 
    return ramaDestino; 
}
string PullRequest::getEstado() { 
    return estado; 
}
int PullRequest::getPrioridad() { 
    return prioridad; 
}
Usuario PullRequest::getAutor() { 
    return autor; 
}
Usuario PullRequest::getRevisor() { 
    return revisor; 
}
void PullRequest::setTitulo(string t) {
    this->titulo = t; 
}
void PullRequest::setRamaOrigen(string r) { 
    this->ramaOrigen = r; 
}
void PullRequest::setRamaDestino(string r) { 
    this->ramaDestino = r; 
}
void PullRequest::setEstado(string e) { 
    this->estado = e; 
}
void PullRequest::setPrioridad(int p) { 
    this->prioridad = p; 
}
void PullRequest::setAutor(Usuario a) { 
    this->autor = a; 
}
void PullRequest::setRevisor(Usuario r) { 
    this->revisor = r; 
}
void PullRequest::aprobar() { 
    this->estado = "aprobado";
}
void PullRequest::rechazar() { 
    this->estado = "rechazado"; 
}
void PullRequest::mergear() { 
    this->estado = "fusionado"; 
}

string PullRequest::toString() {
    return "PullRequest [ID: " + to_string(getIdEntidad()) +
        ", Titulo: " + titulo +
        ", " + ramaOrigen + " -> " + ramaDestino +
        ", Estado: " + estado +
        ", Prioridad: " + to_string(prioridad) +
        ", Autor: " + autor.getNombre() +
        ", Revisor: " + revisor.getNombre() + "]";
}