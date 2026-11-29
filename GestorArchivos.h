#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "Repositorio.h"
#include "Commit.h"
#include "Notificacion.h"
#include "Issue.h"
#include "PullRequest.h"
#include "Rama.h"

using namespace std;

class GestorArchivos {
public:
    static void guardarDatos(Repositorio* repo) {
        cout << "\n>>> Guardando datos en archivos locales...\n";

        ofstream archCommits("commits.txt");
        if (archCommits.is_open()) {
            Pila<Commit*> auxiliar;
            Pila<Commit*>* commits = repo->getCommits();
            while (!commits->estaVacia()) {
                auxiliar.push(commits->peek());
                commits->pop();
            }
            while (!auxiliar.estaVacia()) {
                Commit* c = auxiliar.peek();
                archCommits << c->getIdEntidad() << ";"
                    << c->getFechaCreacion() << ";"
                    << c->getHash() << ";"
                    << c->getMensaje() << ";"
                    << c->getArchivosModificados() << ";"
                    << c->getUsernameAutor() << "\n";
                commits->push(c);
                auxiliar.pop();
            }
            archCommits.close();
            cout << " [OK] commits.txt guardado.\n";
        }

        ofstream archNoti("notificaciones.txt");
        if (archNoti.is_open()) {
            Cola<Notificacion*>* noti = repo->getNotificaciones();
            int iter = noti->getTamanio();
            for (int i = 0; i < iter; i++) {
                Notificacion* n = noti->desencolar();
                archNoti << n->getIdEntidad() << ";"
                    << n->getFechaCreacion() << ";"
                    << n->getMensaje() << ";"
                    << n->getTipo() << "\n";
                noti->enqueue(n);
            }
            archNoti.close();
            cout << " [OK] notificaciones.txt guardado.\n";
        }

        ofstream archIssues("issues.txt");
        if (archIssues.is_open()) {
            ListaSimple<Issue*>* issues = repo->getIssues();
            Nodo<Issue*>* aux = issues->getCabeza();
            while (aux != nullptr) {
                Issue* i = aux->getDato();
                archIssues << i->getIdEntidad() << ";"
                    << i->getFechaCreacion() << ";"
                    << i->getTitulo() << ";"
                    << i->getDescripcion() << ";"
                    << i->getEtiqueta() << ";"
                    << i->getPrioridad() << "\n";
                aux = aux->getSiguiente();
            }
            archIssues.close();
            cout << " [OK] issues.txt guardado.\n";
        }

        ofstream archPR("pullrequests.txt");
        if (archPR.is_open()) {
            ListaDoble<PullRequest*>* prs = repo->getPullRequests();
            NodoDoble<PullRequest*>* aux = prs->getCabeza();
            while (aux != nullptr) {
                PullRequest* pr = aux->getDato();
                archPR << pr->getIdEntidad() << ";"
                    << pr->getFechaCreacion() << ";"
                    << pr->getTitulo() << ";"
                    << pr->getRamaOrigen() << ";"
                    << pr->getRamaDestino() << ";"
                    << pr->getEstado() << ";"
                    << pr->getPrioridad() << "\n";
                aux = aux->getSiguiente();
            }
            archPR.close();
            cout << " [OK] pullrequests.txt guardado.\n";
        }

        ofstream archRamas("ramas.txt");
        if (archRamas.is_open()) {
            ListaCircular<Rama*>* ramas = repo->getRamas();
            if (!ramas->estaVacia()) {
                archRamas << "total;" << ramas->getTamanio() << "\n";
            }
            archRamas.close();
            cout << " [OK] ramas.txt guardado.\n";
        }

        ofstream archArchivos("archivos.txt");
        if (archArchivos.is_open()) {
            Archivo* lista[100];
            int n = repo->getArbolArchivos()->obtenerArchivosInOrden(lista, 100);
            for (int i = 0; i < n; i++) {
                archArchivos << lista[i]->getNombre() << ";"
                    << lista[i]->getContenido() << "\n";
            }
            archArchivos.close();
            cout << " [OK] archivos.txt guardado (" << n << " archivos).\n";
        }

        cout << endl;

    }

    static void cargarDatos(Repositorio* repo) {
        cout << ">>> Buscando archivos locales...\n";
        string linea;

        ifstream archCommits("commits.txt");
        if (archCommits.is_open()) {
            int cont = 0;
            while (getline(archCommits, linea)) {
                stringstream ss(linea);
                string idStr, fecha, hash, msg, archivos, user;
                getline(ss, idStr, ';');
                getline(ss, fecha, ';');
                getline(ss, hash, ';');
                getline(ss, msg, ';');
                getline(ss, archivos, ';');
                getline(ss, user, ';');
                if (!idStr.empty()) {
                    Usuario* autor = new Usuario(1, fecha, user, "correo@upc.edu.pe", user, fecha);
                    Commit* c = new Commit(stoi(idStr), fecha, hash, msg, autor, nullptr, archivos);
                    repo->agregarCommit(c);
                    cont++;
                }
            }
            archCommits.close();
            cout << " [OK] " << cont << " commits restaurados.\n";
        }

        ifstream archNoti("notificaciones.txt");
        if (archNoti.is_open()) {
            int cont = 0;
            while (getline(archNoti, linea)) {
                stringstream ss(linea);
                string idStr, fecha, msg, tipo;
                getline(ss, idStr, ';');
                getline(ss, fecha, ';');
                getline(ss, msg, ';');
                getline(ss, tipo, ';');
                if (!idStr.empty()) {
                    Notificacion* n = new Notificacion(stoi(idStr), fecha, msg, tipo, false, fecha);
                    repo->agregarNotificacion(n);
                    cont++;
                }
            }
            archNoti.close();
            cout << " [OK] " << cont << " notificaciones restauradas.\n";
        }

        ifstream archIssues("issues.txt");
        if (archIssues.is_open()) {
            int cont = 0;
            while (getline(archIssues, linea)) {
                stringstream ss(linea);
                string idStr, fecha, titulo, desc, etiqueta, prioStr;
                getline(ss, idStr, ';');
                getline(ss, fecha, ';');
                getline(ss, titulo, ';');
                getline(ss, desc, ';');
                getline(ss, etiqueta, ';');
                getline(ss, prioStr, ';');
                if (!idStr.empty()) {
                    Issue* i = new Issue(stoi(idStr), fecha, titulo, desc, etiqueta, stoi(prioStr));
                    repo->agregarIssue(i);
                    cont++;
                }
            }
            archIssues.close();
            cout << " [OK] " << cont << " issues restaurados.\n";
        }

        ifstream archPR("pullrequests.txt");
        if (archPR.is_open()) {
            int cont = 0;
            while (getline(archPR, linea)) {
                stringstream ss(linea);
                string idStr, fecha, titulo, ro, rd, estado, prioStr;
                getline(ss, idStr, ';');
                getline(ss, fecha, ';');
                getline(ss, titulo, ';');
                getline(ss, ro, ';');
                getline(ss, rd, ';');
                getline(ss, estado, ';');
                getline(ss, prioStr, ';');
                if (!idStr.empty()) {
                    Usuario dummy;
                    PullRequest* pr = new PullRequest(stoi(idStr), fecha, titulo, ro, rd, estado, stoi(prioStr), dummy, dummy);
                    repo->agregarPullRequest(pr);
                    cont++;
                }
            }
            archPR.close();
            cout << " [OK] " << cont << " pull requests restaurados.\n";
        }

        ifstream archRamas("ramas.txt");
        if (archRamas.is_open()) {
            int cont = 0;
            while (getline(archRamas, linea)) {
                stringstream ss(linea);
                string tipo, valor;
                getline(ss, tipo, ';');
                getline(ss, valor, ';');
                if (tipo == "total") cont = stoi(valor);
            }
            archRamas.close();
            cout << " [OK] " << cont << " ramas detectadas (no se restauran objetos complejos).\n";
        }

        ifstream archArchivos("archivos.txt");
        if (archArchivos.is_open()) {
            int cont = 0;
            while (getline(archArchivos, linea)) {
                stringstream ss(linea);
                string nombre, contenido;
                getline(ss, nombre, ';');
                getline(ss, contenido, ';');
                if (!nombre.empty()) {
                    repo->agregarArchivo(new Archivo(nombre, contenido));
                    cont++;
                }
            }
            archArchivos.close();
            cout << " [OK] " << cont << " archivos restaurados en AVL.\n";
        }

        cout << endl;
    }
};