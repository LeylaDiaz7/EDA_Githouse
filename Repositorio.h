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
#include "Utils.h"

using namespace std;
using namespace Utils;

class Repositorio : public Entidad {
private:
    int idRepo;
    string nombre;
    string descripcion;
    bool visibilidad;
    Usuario* dueno;
    ListaSimple<Issue*>* issues;
    Pila<Commit*>* commits;
    ListaDoble<PullRequest*>* pullRequests;
    Cola<Notificacion*>* notificaciones;
    ListaSimple<Rama*>* ramas;

public:
    Repositorio(int idEntidad, string fechaCreacion, int idRepo, string nombre, string descripcion, bool visibilidad, Usuario* dueno)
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

    ~Repositorio() {
        delete issues;
        delete commits;
        delete pullRequests;
        delete notificaciones;
        delete ramas;
    }

    Usuario* getDueno();
    ListaSimple<Rama*>* getRamas();
    Pila<Commit*>* getCommits();
    Cola<Notificacion*>* getNotificaciones();
    ListaSimple<Issue*>* getIssues(); 

    void agregarIssue(Issue* i);
    void agregarCommit(Commit* c);
    void agregarPullRequest(PullRequest* pr);
    void agregarNotificacion(Notificacion* n);
    void listarIssues();
    void listarCommits();
    void listarPullRequests();
    void ordenarPullRequestsPorPrioridad();
};

Usuario* Repositorio::getDueno() { return dueno; }
ListaSimple<Rama*>* Repositorio::getRamas() { return ramas; }
Pila<Commit*>* Repositorio::getCommits() { return commits; }
Cola<Notificacion*>* Repositorio::getNotificaciones() { return notificaciones; }
ListaSimple<Issue*>* Repositorio::getIssues() { return issues; }

void Repositorio::agregarIssue(Issue* i) {
    issues->insertar(i);
    cout << "Issue agregado correctamente.\n";
}

void Repositorio::agregarCommit(Commit* c) {
    commits->push(c);
    cout << "Commit apilado correctamente.\n";
}

void Repositorio::agregarPullRequest(PullRequest* pr) {
    pullRequests->insertar(pr);
    cout << "Pull Request agregado correctamente.\n";
}

void Repositorio::agregarNotificacion(Notificacion* n) {
    notificaciones->enqueue(n);
    cout << "Notificacion encolada.\n";
}

void Repositorio::ordenarPullRequestsPorPrioridad() {
    pullRequests->heapSort([](PullRequest* a, PullRequest* b) -> bool {
        return a->getPrioridad() < b->getPrioridad();
        });
    cout << "Los Pull Requests han sido ordenados por prioridad (HeapSort aplicado).\n";
}

void Repositorio::listarPullRequests() {
    cout << "\n--- LISTA DE PULL REQUESTS ---\n";
    if (pullRequests->getTamanio() == 0) {
        cout << "No hay Pull Requests registrados.\n";
        return;
    }
    pullRequests->recorrerHaciaAdelante();
}

void Repositorio::listarIssues() {
    cout << "\n--- LISTA DE ISSUES (Recursiva) ---\n";
    issues->recorrerRecursivo(); 
}

void Repositorio::listarCommits() {
    cout << "\n \t--- HISTORIAL DE COMMITS ---\n";

    if (commits->estaVacia()) {
        cout << " [!] No hay commits en el repositorio.\n";
        return;
    }

    cout << " " << string(100, '-') << endl;
    cout << "| "
        << ajustarTexto("HASH", 10) << "| "
        << ajustarTexto("MENSAJE", 35) << "| "
        << ajustarTexto("AUTOR", 20) << "| "
        << ajustarTexto("ARCHIVOS", 20) << "|"
        << endl;
    cout << " " << string(100, '-') << endl;

    Pila<Commit*> auxiliar;
    while (!commits->estaVacia()) {
        Commit* c = commits->peek();
        cout << "| " << ajustarTexto(c->getHash(), 10)
            << "| " << ajustarTexto(c->getMensaje(), 35)
            << "| " << ajustarTexto(c->getUsernameAutor(), 20)
            << "| " << ajustarTexto(c->getArchivosModificados(), 20)
            << "|" << endl;
        auxiliar.push(c);
        commits->pop();
    }

    while (!auxiliar.estaVacia()) {
        commits->push(auxiliar.peek());
        auxiliar.pop();
    }

    cout << " " << string(100, '-') << endl;
    cout << " Total de commits: " << commits->getLongitud() << endl;
    cout << " " << string(100, '-') << endl;
}