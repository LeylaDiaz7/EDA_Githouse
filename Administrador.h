#pragma once
#include <string>
#include <iostream>
#include "Usuario.h"
using namespace std;
class Repositorio;
class Issue;

class Administrador : public Usuario {
private:
    string nivelAcceso;

public:
    Administrador() : Usuario() {
        this->nivelAcceso = " ";
    }

    Administrador(int idEntidad, string fechaCreacion, string username, string email, string nombreCompleto, string fechaRegistro, string nivelAcceso)
        : Usuario(idEntidad, fechaCreacion, username, email, nombreCompleto, fechaRegistro) {
        this->nivelAcceso = nivelAcceso;
    }

    string getRol() override {
        return "Administrador";
    }
    void gestionarRepositorio(Repositorio* r) {
        cout << "Gestionando configuraciones del repositorio..." << endl;
    }
    void eliminarIssue(Issue* i) {
        cout << "Issue eliminado del sistema." << endl;
    }

    string getNivelAcceso() {
        return this->nivelAcceso;
    }

    void setNivelAcceso(string nivelAcceso) {
        this->nivelAcceso = nivelAcceso;
    }

    string toString() override {
        return Usuario::toString() + " | Nivel de Acceso: " + this->nivelAcceso;
    }
};