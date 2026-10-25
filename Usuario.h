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
    string claveHash = ""; // guardado de una la contrasenia encriptada para no mostrarlo en el archivo txt de los usuarios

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

    string hashClave(const string& clave) {
        unsigned long h = 0;
        for (char c : clave) {
            h = (h * 31) + c;
        }
        return to_string(h);
    }

    void setClave(const string& clave) { 
        this->claveHash = hashClave(clave); 
    }

    void setClaveHash(const string& hash) { 
        this->claveHash = hash;
    }
    string getClaveHash() {
        return this->claveHash;
    }

    bool validarClave(const string& clave) {
        return !claveHash.empty() && claveHash == hashClave(clave);
    }

    string toString() override {
        return Entidad::toString() + " | Username: " + this->username + " | Nombre: " + this->nombreCompleto;
    }
};