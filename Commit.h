#pragma once
#include <iostream>
#include "Usuario.h"

class Commit
{
private:
	string hash;
	string mensaje;
	Usuario autor;
	string fecha;
	string archivosModificados;

public:
	Commit();
	Commit(string hash, string mensaje, Usuario autor, string fecha, string archivosModificados);
	~Commit() {}

	string getHash();
	string getMensaje();
	Usuario getAutor();
	string getFecha();
	string getArchivosModificados();
	void setHash(string hash);
	void setMensaje(string mensaje);
	void setAutor(Usuario autor);
	void setFecha(string fecha);
	void setArchivosModificados(string archivos);
	string toString();
};

Commit::Commit() {
	this->hash = "";
	this->mensaje = "";
	this->fecha = "";
	this->archivosModificados = "";
}

Commit::Commit(string hash, string mensaje, Usuario autor, string fecha, string archivosModificados) {
	this->hash = hash;
	this->mensaje = mensaje;
	this->autor = autor;
	this->fecha = fecha;
	this->archivosModificados = archivosModificados;
}
string Commit::getHash() { 
	return hash; 
}
string Commit::getMensaje() { 
	return mensaje;
}
Usuario Commit::getAutor() {
	return autor;
}
string Commit::getFecha() { 
	return fecha;
}
string Commit::getArchivosModificados() {
	return archivosModificados;
}
void Commit::setHash(string hash) { 
	this->hash = hash; 
}
void Commit::setMensaje(string mensaje) { 
	this->mensaje = mensaje; 
}
void Commit::setAutor(Usuario autor) { 
	this->autor = autor; 
}
void Commit::setFecha(string fecha) { 
	this->fecha = fecha;
}
void Commit::setArchivosModificados(string archivos) {
	this->archivosModificados = archivos;
}
string Commit::toString() {
	return "Commit [Hash: " + hash +
		", Mensaje: " + mensaje +
		", Autor: " + autor.getNombre() +
		", Fecha: " + fecha +
		", Archivos: " + archivosModificados + "]";
}