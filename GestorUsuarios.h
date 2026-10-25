#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "ListaSimple.h"
#include "Usuario.h"
#include "Desarrollador.h"
#include "Revisor.h"
#include "Administrador.h"

using namespace std;

class GestorUsuarios {
private:
    ListaSimple<Usuario*> usuarios;
    string archivo;

    Usuario* crearUsuario(int id, const string& fecha, const string& username, const string& email,
        const string& nombre, const string& rol, const string& lp) {
        if (rol == "Desarrollador") return new Desarrollador(id, fecha, username, email, nombre, fecha, lp);
        if (rol == "Revisor")       return new Revisor(id, fecha, username, email, nombre, fecha, lp);
        if (rol == "Administrador") return new Administrador(id, fecha, username, email, nombre, fecha, lp);
        return nullptr;
    }

    string extraDe(Usuario* u) {
        if (Desarrollador* d = dynamic_cast<Desarrollador*>(u)) return d->getLenguajePrincipal();
        if (Revisor* r = dynamic_cast<Revisor*>(u))             return r->getEspecialidad();
        if (Administrador* a = dynamic_cast<Administrador*>(u)) return a->getNivelAcceso();
        return "";
    }

    void agregar(Usuario* u, const string& clavePlana) {
        u->setClave(clavePlana);
        usuarios.insertar(u);
    }

    void sembrarPorDefecto() {
        const string f = "04/10/2026";
        agregar(new Administrador(1, f, "admin_root", "admin@gmail.com", "Administrador Principal", f, "Total"), "admin123");
        agregar(new Desarrollador(2, f, "michael", "michael@gmail.com", "Michael Ustua", f, "C++"), "dev123");
        agregar(new Desarrollador(3, f, "leyla", "leyla@gmail.com", "Leyla Diaz", f, "C++"), "dev123");
        agregar(new Revisor(4, f, "valeria", "valeria@gmail.com", "Valeria Villa", f, "Backend"), "rev123");
    }

    void cargar() {
        ifstream arch(archivo);
        if (!arch.is_open()) return;
        string linea;
        while (getline(arch, linea)) {
            if (!linea.empty() && linea.back() == '\r') linea.pop_back();
            stringstream ss(linea);
            string id, fecha, user, email, nombre, rol, hash, extra;
            getline(ss, id, ';');
            getline(ss, fecha, ';');
            getline(ss, user, ';');
            getline(ss, email, ';');
            getline(ss, nombre, ';');
            getline(ss, rol, ';');
            getline(ss, hash, ';');
            getline(ss, extra, ';');

            if (id.empty()) continue;
            try {
                Usuario* u = crearUsuario(stoi(id), fecha, user, email, nombre, rol, extra);
                if (u != nullptr) {
                    u->setClaveHash(hash);
                    usuarios.insertar(u);
                }
            }
            catch (...) {

            }
        }
    }

public:
    GestorUsuarios(const string& archivo = "usuarios.txt") : archivo(archivo) {
        cargar();
        if (usuarios.getTamanio() == 0) {
            sembrarPorDefecto();
            guardar();
        }
    }

    ~GestorUsuarios() {
        Nodo<Usuario*>* aux = usuarios.getCabeza();
        while (aux != nullptr) {
            delete aux->getDato();
            aux = aux->getSiguiente();
        }
    }

    void guardar() {
        ofstream arch(archivo);
        if (!arch.is_open()) return;
        Nodo<Usuario*>* aux = usuarios.getCabeza();
        while (aux != nullptr) {
            Usuario* u = aux->getDato();
            arch << u->getIdEntidad() << ";" << u->getFechaCreacion() << ";"
                << u->getUsername() << ";" << u->getEmail() << ";"
                << u->getNombre() << ";" << u->getRol() << ";"
                << u->getClaveHash() << ";" << extraDe(u) << "\n";
            aux = aux->getSiguiente();
        }
    }

    Usuario* buscarPorUsername(const string& username) {
        return usuarios.buscarSi([&username](Usuario* u) {
            return u->getUsername() == username;
        });
    }

    Usuario* autenticar(const string& username, const string& clave) {
        return usuarios.buscarSi([&username, &clave](Usuario* u) {
            return u->getUsername() == username && u->validarClave(clave);
        });
    }

    void listarPorRol(const string& rol) {
        usuarios.listarSi([&rol](Usuario* u) {
            return u->getRol() == rol;
        });
    }
};