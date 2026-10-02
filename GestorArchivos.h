#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "Repositorio.h"
#include "Commit.h"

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
            cout << " [OK] Historial de Commits guardado exitosamente.\n";
        }
        else {
            cout << " [!] Error al crear commits.txt\n";
        }

    }

    static void cargarDatos(Repositorio* repo) {
        cout << ">>> Buscando archivos locales...\n";

        ifstream archCommits("commits.txt");
        string linea;

        if (archCommits.is_open()) {
            int contador = 0;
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
                    contador++;
                }
            }
            archCommits.close();
            cout << " [OK] Se restauraron " << contador << " commits desde commits.txt\n";
        }
        else {
            cout << " [!] No se encontro commits.txt (Se iniciara una pila vacia).\n";
        }

    }
};