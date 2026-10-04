#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "Repositorio.h"
#include "Commit.h"
#include "Notificacion.h"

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
            cout << " [OK] Historial de Commits guardado en 'commits.txt'.\n";
        }
        else {
            cout << " [!] Error al crear commits.txt\n";
        }

    
        ofstream archNoti("notificaciones.txt");
        if (archNoti.is_open()) {
            Cola<Notificacion*>* notificaciones = repo->getNotificaciones();
            int iteraciones = notificaciones->getTamanio();

            for (int i = 0; i < iteraciones; i++) {
                Notificacion* n = notificaciones->desencolar();
                archNoti << n->getIdEntidad() << ";"
                    << n->getFechaCreacion() << ";"
                    << n->getMensaje() << ";"
                    << n->getTipo() << "\n";

                notificaciones->enqueue(n); 
            }
            archNoti.close();
            cout << " [OK] Bandeja de Notificaciones guardada en 'notificaciones.txt'.\n";
        }
    }

    static void cargarDatos(Repositorio* repo) {
        cout << ">>> Buscando archivos locales...\n";

        ifstream archCommits("commits.txt");
        string linea;

        if (archCommits.is_open()) {
            int contadorC = 0;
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
                    Usuario* autorGuardado = new Usuario(1, fecha, user, "correo@upc.edu.pe", user, fecha);
                    Commit* c = new Commit(stoi(idStr), fecha, hash, msg, autorGuardado, nullptr, archivos);
                    repo->agregarCommit(c);
                    contadorC++;
                }
            }
            archCommits.close();
            cout << " [OK] Se restauraron " << contadorC << " commits.\n";
        }
        else {
            cout << " [!] No se encontro 'commits.txt' (Pila vacia).\n";
        }

        ifstream archNoti("notificaciones.txt");
        if (archNoti.is_open()) {
            int contadorN = 0;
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
                    contadorN++;
                }
            }
            archNoti.close();
            cout << " [OK] Se restauraron " << contadorN << " notificaciones.\n";
        }
        else {
            cout << " [!] No se encontro 'notificaciones.txt' (Cola vacia).\n";
        }
        cout << endl;
    }
};