#pragma once
#include <iostream>
#include <string>
#include "Entidad.h"
#include "Usuario.h"
#include "Issue.h"
#include "Commit.h"
#include "PullRequest.h"
#include "Notificacion.h"
#include "Rama.h"
#include "ListaSimple.h"
#include "ListaDoble.h"
#include "Pila.h"
#include "Cola.h"

using namespace std;

class Repositorio : public Entidad {
private:
    int idRepo;
    string nombre;
    string descripcion;
    bool visibilidad;
    Usuario dueno;
    ListaSimple<Issue*>* issues;
    Pila<Commit*>* commits;
    ListaDoble<PullRequest*>* pullRequests;
    Cola<Notificacion*>* notificaciones;
    ListaSimple<Rama*>* ramas;

public:
    Repositorio(int idEntidad, string fechaCreacion, int idRepo, string nombre, string descripcion, bool visibilidad, Usuario dueno)
        : Entidad(idEntidad, fechaCreacion) {
        this->idRepo = idRepo;
        this->nombre = nombre;
        this->descripcion = descripcion;
        this->visibilidad = visibilidad;
        this->dueno = dueno;

        this->issues = new ListaSimple<Issue*>();
        this->commits = new Pila<Commit*>();
        this->pullRequests = new ListaDoble<PullRequest*>();
        this->notificaciones = new Cola<Notificacion*>();
        this->ramas = new ListaSimple<Rama*>();
    }

    void agregarIssue(Issue* i) {
        issues->insertar(i);
        cout << "Issue agregado correctamente.\n";
    }

    void agregarCommit(Commit* c) {
        commits->push(c);
        cout << "Commit apilado correctamente.\n";
    }

    void agregarPullRequest(PullRequest* pr) {
        pullRequests->insertar(pr);
        cout << "Pull Request agregado correctamente.\n";
    }

    void agregarNotificacion(Notificacion* n) {
        notificaciones->enqueue(n);
        cout << "Notificacion encolada.\n";
    }

    void listarIssues() {
        cout << "\n--- LISTA DE ISSUES ---\n";
        issues->recorrer();
    }

    void listarCommits() {
        cout << "\n--- HISTORIAL DE COMMITS ---\n";
        if (commits->estaVacia()) {
            cout << "No hay commits en el repositorio.\n";
            return;
        }
        cout << "Commits registrados: " << commits->getLongitud() << "\n";
    }

    void listarPullRequests() {
        cout << "\n--- LISTA DE PULL REQUESTS ---\n";
        if (pullRequests->getTamanio() == 0) {
            cout << "No hay Pull Requests registrados.\n";
            return;
        }
        pullRequests->recorrerHaciaAdelante();
    }

    int contarCommitsConPalabra(string palabra) {
        return commits->contarSi([palabra](Commit* c) -> bool {
            return c->getMensaje().find(palabra) != string::npos;
            });
    }

    Commit* obtenerUltimoCommitPorAutor(string hashAutor) {
        return commits->buscarSi([hashAutor](Commit* c) -> bool {
            return c->getHash() == hashAutor;
            });
    }

    void invertirHistorialCommits() {
        commits->invertirPila();
        cout << "Historial de commits invertido exitosamente (Recursividad aplicada).\n";
    }

    void ordenarPullRequestsPorPrioridad() {
        pullRequests->heapSort([](PullRequest* a, PullRequest* b) -> bool {
            return a->getPrioridad() < b->getPrioridad();
            });
        cout << "Los Pull Requests han sido ordenados por prioridad (HeapSort aplicado).\n";
    }

    ~Repositorio() {
        delete issues;
        delete commits;
        delete pullRequests;
        delete notificaciones;
        delete ramas;
    }
};