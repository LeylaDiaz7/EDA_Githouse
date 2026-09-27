#pragma once
#include <string>
#include <iostream>
#include "Usuario.h"
using namespace std;
class PullRequest;
class Revisor : public Usuario {
private:
    string especialidad;
    int prsRevisados;

public:
    Revisor() : Usuario() {
        this->especialidad = " ";
        this->prsRevisados = 0;
    }
    Revisor(int idEntidad, string fechaCreacion, string username, string email, string nombreCompleto, string fechaRegistro, string especialidad)
        : Usuario(idEntidad, fechaCreacion, username, email, nombreCompleto, fechaRegistro) {
        this->especialidad = especialidad;
        this->prsRevisados = 0;
    }
    string getRol() override {
        return "Revisor";
    }
    void revisarPullRequest(PullRequest* pr) {
        cout << "Revisando el Pull Request..." << endl;
    }

    void aprobarPullRequest(PullRequest* pr) {
        this->prsRevisados++;
        cout << "Pull Request aprobado. Total revisados: " << this->prsRevisados << endl;
    }

    string getEspecialidad() {
        return this->especialidad;
    }

    void setEspecialidad(string especialidad) {
        this->especialidad = especialidad;
    }

    int getPrsRevisados() {
        return this->prsRevisados;
    }

    string toString() override {
        return Usuario::toString() + " | Especialidad: " + this->especialidad + " | PRs Revisados: " + to_string(this->prsRevisados);
    }
};