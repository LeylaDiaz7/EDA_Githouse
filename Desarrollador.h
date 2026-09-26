#pragma once
#include <string>
#include <iostream>
#include "Usuario.h"

using namespace std;
class Commit;
// declaracion adelantada " despues lo borramos cuando creemos el encabezado comit :,v

class Desarrollador : public Usuario {
private:
    string lenguajePrincipal;
    int commitsRealizados;

public:
    Desarrollador() : Usuario() {
        this->lenguajePrincipal = " ";
        this->commitsRealizados = 0;
    }

    Desarrollador(int idEntidad, string fechaCreacion, string username, string email, string nombreCompleto, string fechaRegistro, string lenguajePrincipal)
        : Usuario(idEntidad, fechaCreacion, username, email, nombreCompleto, fechaRegistro) {
        this->lenguajePrincipal = lenguajePrincipal;
        this->commitsRealizados = 0; 
    }
    string getRol() override {
        return "Desarrollador";
    }
    void hacerCommit(Commit* c) {
        this->commitsRealizados++;
        cout << "Commit realizado exitosamente. Total de commits: " << this->commitsRealizados << endl;
    }

    string getLenguajePrincipal() {
        return this->lenguajePrincipal;
    }
    void setLenguajePrincipal(string lenguajePrincipal) {
        this->lenguajePrincipal = lenguajePrincipal;
    }
    int getCommitsRealizados() {
        return this->commitsRealizados;
    }
    string toString() override {
        return Usuario::toString() + " | Lenguaje: " + this->lenguajePrincipal + " | Commits: " + to_string(this->commitsRealizados);
    }
};