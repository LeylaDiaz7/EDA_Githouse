#pragma once
#include <iostream>

using namespace std;
class Entidad {
private : 
	int idEntidad;
	string fechaCreacion;
public : 
	Entidad() {
		this->idEntidad = 0;
		this->fechaCreacion = " ";
	}
	Entidad(int idEntidad, string fechaCreacion) {
		this->idEntidad = idEntidad;
		this->fechaCreacion = fechaCreacion;
	}
	virtual ~Entidad() {}
	int getIdEntidad() {
		return this->idEntidad;
	}
	string getFechaCreacion() {
		return this->fechaCreacion;
	}
	void setIdEntidad(int idEntidad) {
		this->idEntidad = idEntidad;
	}
	void setFechaCreacion(string fechaCreacion) {
		this->fechaCreacion = fechaCreacion;
	}
	virtual string toString() {
		return "ID: " + to_string(this->idEntidad) + " | Fecha de creacion: " + this->fechaCreacion;
	} 
};