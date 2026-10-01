#pragma once
#include <string>
#include "Entidad.h" 

using namespace std;
class Usuario : public Entidad {
protected: 
    string username;
    string email;
    string nombreCompleto;
    string fechaRegistro; 

public:
    Usuario() : Entidad() {
        this->username = " ";
        this->email = " ";
        this->nombreCompleto = " ";
        this->fechaRegistro = " ";
    }
    Usuario(int idEntidad, string fechaCreacion, string username, string email, string nombreCompleto, string fechaRegistro)
        : Entidad(idEntidad, fechaCreacion) {
        this->username = username;
        this->email = email;
        this->nombreCompleto = nombreCompleto;
        this->fechaRegistro = fechaRegistro;
    }
    virtual string getRol() {
        return "Usuario General";
    }

    string getNombre() {
        return this->nombreCompleto;
    }

    string getEmail() {
        return this->email;
    }

	string getUsername() {
		return this->username;
	}

    void setNombre(string nombreCompleto) {
        this->nombreCompleto = nombreCompleto;
    }

    void setEmail(string email) {
        this->email = email;
    }

    string toString() override {
        return Entidad::toString() + " | Username: " + this->username + " | Nombre: " + this->nombreCompleto;
    }
};