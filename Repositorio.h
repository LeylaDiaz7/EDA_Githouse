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
#include "GrafoDAG.h"
#include "Utils.h"
#include "ArbolAVL.h"
#include "Archivo.h"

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
    HashTable<string, Commit*>* tablaCommits;
    GrafoDAG<Commit*>* grafoCommits;
    ListaDoble<PullRequest*>* pullRequests;
    Cola<Notificacion*>* notificaciones;
    ListaCircular<Rama*>* ramas;
    ArbolAVL<Archivo>* arbolArchivos;
    ArbolAVL<Issue>* arbolIssues;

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
        this->tablaCommits = new HashTable<string, Commit*>(100);
        this->grafoCommits = new GrafoDAG<Commit*>();
        this->pullRequests = new ListaDoble<PullRequest*>();
        this->notificaciones = new Cola<Notificacion*>();
        this->ramas = new ListaCircular<Rama*>();
        this->arbolArchivos = new ArbolAVL<Archivo>();
        this->arbolIssues = new ArbolAVL<Issue>();
    }

    ~Repositorio() {
        delete issues;
        delete commits;
        delete tablaCommits;
        delete grafoCommits;
        delete pullRequests;
        delete notificaciones;
        delete ramas;
        delete arbolArchivos;
        delete arbolIssues;
    }

    Usuario* getDueno() { return dueno; }
    ListaCircular<Rama*>* getRamas() { return ramas; }
    Pila<Commit*>* getCommits() { return commits; }
    HashTable<string, Commit*>* getTablaCommits() { return tablaCommits; }
    GrafoDAG<Commit*>* getGrafoCommits() { return grafoCommits; }
    Cola<Notificacion*>* getNotificaciones() { return notificaciones; }
    ListaSimple<Issue*>* getIssues() { return issues; }
    ListaDoble<PullRequest*>* getPullRequests() { return pullRequests; }
    ArbolAVL<Issue>* getArbolIssues() { return arbolIssues; }
    ArbolAVL<Archivo>* getArbolArchivos() { return arbolArchivos; }

    void agregarIssue(Issue* i) {
        issues->insertar(i);
        arbolIssues->insertar(i, [](Issue* x, Issue* y) {
            return x->getPrioridad() > y->getPrioridad();
            });
        cout << "Issue agregado correctamente.\n";
    }

    void agregarCommit(Commit* c) {
        Commit* anterior = commits->estaVacia() ? nullptr : commits->peek();
        commits->push(c);
        tablaCommits->insertar(c->getHash(), c);
        grafoCommits->agregarVertice(c);
        if (anterior != nullptr) {
            grafoCommits->agregarArista(anterior, c);
        }
        cout << "Commit apilado, guardado en Hash Table y enlazado en Grafo DAG.\n";
    }

    bool registrarMerge(string hashPadre1, string hashPadre2, Commit* commitMerge) {
        Commit* p1 = tablaCommits->buscar(hashPadre1);
        Commit* p2 = tablaCommits->buscar(hashPadre2);
        if (p1 == nullptr || p2 == nullptr || p1 == p2) return false;

        commits->push(commitMerge);
        tablaCommits->insertar(commitMerge->getHash(), commitMerge);
        grafoCommits->agregarVertice(commitMerge);
        bool ok1 = grafoCommits->agregarArista(p1, commitMerge);
        bool ok2 = grafoCommits->agregarArista(p2, commitMerge);
        return ok1 && ok2;
    }

    bool conectarCommits(string hashOrigen, string hashDestino) {
        Commit* origen = tablaCommits->buscar(hashOrigen);
        Commit* destino = tablaCommits->buscar(hashDestino);
        if (origen == nullptr || destino == nullptr) return false;
        return grafoCommits->agregarArista(origen, destino);
    }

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

    bool agregarArchivo(Archivo* a) {
        bool ok = arbolArchivos->insertar(a, [](Archivo* x, Archivo* y) {
            return x->getNombre() < y->getNombre();
            });
        if (ok) cout << "Archivo '" << a->getNombre() << "' insertado en el Arbol AVL.\n";
        else    cout << "[!] Ya existe un archivo con ese nombre.\n";
        return ok;
    }

    Archivo* buscarArchivo(string nombre) {
        Archivo temp(nombre, "");
        return arbolArchivos->buscar(&temp, [](Archivo* x, Archivo* y) {
            return x->getNombre() < y->getNombre();
            });
    }

    bool eliminarArchivo(string nombre) {
        Archivo temp(nombre, "");
        Archivo* eliminado = arbolArchivos->eliminar(&temp, [](Archivo* x, Archivo* y) {
            return x->getNombre() < y->getNombre();
            });
        if (eliminado) {
            delete eliminado;
            return true;
        }
        return false;
    }
};