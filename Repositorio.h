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
#include "ListaCircular.h"
#include "Pila.h"
#include "Cola.h"
#include "HashTable.h" 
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
    HashTable<string, Commit*>* tablaCommits; // <-- Atributo añadido para búsquedas O(1) de commits[cite: 2]
    ListaDoble<PullRequest*>* pullRequests;
    Cola<Notificacion*>* notificaciones;
    ListaCircular<Rama*>* ramas;

public:
    Repositorio(int idEntidad, string fechaCreacion, int idRepo, string nombre,
        string descripcion, bool visibilidad, Usuario* dueno)
        : Entidad(idEntidad, fechaCreacion) {
        this->idRepo = idRepo;
        this->nombre = nombre;
        this->descripcion = descripcion;
        this->visibilidad = visibilidad;
        this->dueno = dueno;
        this->issues = new ListaSimple<Issue*>();
        this->commits = new Pila<Commit*>();
        this->tablaCommits = new HashTable<string, Commit*>(100); // <-- Inicializado
        this->pullRequests = new ListaDoble<PullRequest*>();
        this->notificaciones = new Cola<Notificacion*>();
        this->ramas = new ListaCircular<Rama*>();
    }

    ~Repositorio() {
        delete issues;
        delete commits;
        delete tablaCommits; // <-- Liberación de memoria añadida
        delete pullRequests;
        delete notificaciones;
        delete ramas;
    }

    Usuario* getDueno() { return dueno; }
    ListaCircular<Rama*>* getRamas() { return ramas; }
    Pila<Commit*>* getCommits() { return commits; }
    HashTable<string, Commit*>* getTablaCommits() { return tablaCommits; } // <-- Getter añadido
    Cola<Notificacion*>* getNotificaciones() { return notificaciones; }
    ListaSimple<Issue*>* getIssues() { return issues; }
    ListaDoble<PullRequest*>* getPullRequests() { return pullRequests; }

    void agregarIssue(Issue* i) {
        issues->insertar(i);
        cout << "Issue agregado correctamente.\n";
    }

    void agregarCommit(Commit* c) {
        commits->push(c);
        tablaCommits->insertar(c->getHash(), c); // <-- Se guarda simultáneamente en la tabla hash[cite: 2]
        cout << "Commit apilado y guardado en Hash Table correctamente.\n";
    }

    // Nuevo método para aprovechar la estructura Hash[cite: 2, 4]
    Commit* buscarCommitPorHash(string hash) {
        return tablaCommits->buscar(hash);
    }

    void agregarPullRequest(PullRequest* pr) {
        pullRequests->insertar(pr);
        cout << "Pull Request agregado correctamente.\n";
    }

    void agregarNotificacion(Notificacion* n) {
        notificaciones->enqueue(n);
        cout << "Notificacion encolada.\n";
    }

    void ordenarPullRequestsPorPrioridad() {
        pullRequests->heapSort([](PullRequest* a, PullRequest* b) -> bool {
            return a->getPrioridad() < b->getPrioridad();
            });
        cout << "Pull Requests ordenados por prioridad (HeapSort).\n";
    }

    void ordenarIssuesPorPrioridad() {
        issues->quickSort([](Issue* a, Issue* b) -> bool {
            return a->getPrioridad() < b->getPrioridad();
            });
        cout << "Issues ordenados por prioridad (QuickSort).\n";
    }

    void ordenarCommitsPorMensaje() {
        if (commits->estaVacia()) {
            cout << " [!] No hay commits para ordenar.\n";
            return;
        }

        ListaDoble<Commit*> aux;
        while (!commits->estaVacia()) {
            aux.insertar(commits->peek());
            commits->pop();
        }

        aux.mergeSort([](Commit* a, Commit* b) -> bool {
            return a->getMensaje() < b->getMensaje();
            });

        int n = aux.getTamanio();
        Commit** arr = new Commit * [n];
        NodoDoble<Commit*>* actual = aux.getCabeza();
        for (int i = 0; i < n && actual != nullptr; i++) {
            arr[i] = actual->getDato();
            actual = actual->getSiguiente();
        }
        for (int i = n - 1; i >= 0; i--) {
            commits->push(arr[i]);
        }

        delete[] arr;

        cout << " [OK] Commits ordenados por mensaje (MergeSort aplicado).\n";
        cout << " Total: " << commits->getLongitud() << " commits.\n";
    }

    void recorrerRamas() {
        if (ramas->estaVacia()) {
            cout << " [!] No hay ramas registradas.\n";
            return;
        }
        cout << "\n--- ESTRUCTURA DE RAMAS ---\n";
        ramas->recorrerRecursivo();
    }

    void listarPullRequests() {
        cout << "\n--- LISTA DE PULL REQUESTS ---\n";
        if (pullRequests->getTamanio() == 0) {
            cout << "No hay Pull Requests registrados.\n";
            return;
        }
        pullRequests->recorrerHaciaAdelante();
    }

    void listarIssues() {
        cout << "\n--- LISTA DE ISSUES (Recursiva) ---\n";
        if (issues->estaVacia()) {
            cout << "[!] No hay issues registrados.\n";
            return;
        }
        issues->recorrerRecursivo();
    }

    void listarCommits() {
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
};