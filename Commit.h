#pragma once
#include <iostream>
#include <string>
#include "Entidad.h" 

using namespace std;

class Commit : public Entidad {
private:
    string hash;
    string mensaje;
    string fecha;
    string archivosModificados;

public:
    Commit() : Entidad() {
        this->hash = "";
        this->mensaje = "";
        this->fecha = "";
        this->archivosModificados = "";
    }

    Commit(int id, string fechaCreacion, string hash, string mensaje, string fecha, string archivosModificados)
        : Entidad(id, fechaCreacion) {
        this->hash = hash;
        this->mensaje = mensaje;
        this->fecha = fecha;
        this->archivosModificados = archivosModificados;
    }
    string getHash() { return hash; }
    string getMensaje() { return mensaje; }
    string getFecha() { return fecha; }
    string getArchivosModificados() { return archivosModificados; }
    void setHash(string h) { hash = h; }
    void setMensaje(string m) { mensaje = m; }
    void setFecha(string f) { fecha = f; }
    void setArchivosModificados(string a) { archivosModificados = a; }
    string toString() override {
        return "Commit [ID: " + to_string(getIdEntidad()) + " | Hash: " + hash + "] - " + mensaje + " (" + fecha + ") | Archivos: " + archivosModificados;
    }
};