#pragma once
#include <iostream>
#include <string>
#include <cstdlib>
#include "Usuario.h"
#include "Rama.h"
#include "Entidad.h"

using namespace std;

class Commit : public Entidad {
private:
    string hash;
    string mensaje;
    Usuario* autor;
    Rama* rama;
    string archivosModificados;

public:
    Commit();
    Commit(int idEntidad, string fechaCreacion, string hash, string mensaje, Usuario* autor, Rama* rama, string archivosModificados);
    ~Commit() override {}

    string getHash();
    string getMensaje();
    Usuario* getAutor();
    Rama* getRama();
    string getArchivosModificados();

    void setHash(string hash);
    void setMensaje(string mensaje);
    void setAutor(Usuario* autor);
    void setRama(Rama* rama);
    void setArchivosModificados(string archivos);
    string getUsernameAutor();
	string getNombreRama();

    string toString() override;

    string generarHash();

};

Commit::Commit() : Entidad() {
    this->hash = "";
    this->mensaje = "";
    this->autor = nullptr;
    this->rama = nullptr;
    this->archivosModificados = "";
}

Commit::Commit(int idEntidad, string fechaCreacion, string hash, string mensaje, Usuario* autor, Rama* rama, string archivosModificados)
    : Entidad(idEntidad, fechaCreacion)
{
    this->hash = hash;
    this->mensaje = mensaje;
    this->autor = autor;
    this->rama = rama;
    this->archivosModificados = archivosModificados;

    if (this->hash.empty()) {
        this->hash = generarHash();
    }
}

string Commit::getHash() { return hash; }
string Commit::getMensaje() { return mensaje; }
Usuario* Commit::getAutor() { return autor; }
Rama* Commit::getRama() { return rama; }
string Commit::getArchivosModificados() { return archivosModificados; }
string Commit::getUsernameAutor() { return autor ? autor->getUsername() : "-"; }
string Commit::getNombreRama() { return rama ? rama->getNombre() : "-"; }

void Commit::setHash(string hash) { this->hash = hash; }
void Commit::setMensaje(string mensaje) { this->mensaje = mensaje; }
void Commit::setAutor(Usuario* autor) { this->autor = autor; }
void Commit::setRama(Rama* rama) { this->rama = rama; }
void Commit::setArchivosModificados(string archivos) { this->archivosModificados = archivos; }

string Commit::toString() {
    string nombreAutor = autor ? autor->getNombre() : "Sin autor";
    string nombreRama = rama ? rama->getNombre() : "Sin rama";

    return Entidad::toString() +
        " | Commit [Hash: " + hash +
        ", Mensaje: " + mensaje +
        ", Autor: " + nombreAutor +
        ", Rama: " + nombreRama +
        ", Archivos: " + archivosModificados + "]";
}

string Commit::generarHash() {
    string caracteresHex = "0123456789abcdef";
    string hashGenerado = "";

    for (int i = 0; i < 7; i++) {
        hashGenerado += caracteresHex[rand() % 16];
    }

    return hashGenerado;
}