#pragma once
#include <iostream>
#include <string>
#include "Repositorio.h"

using namespace std;

class GestorRepositorio {
private:
    Repositorio* repo;

    void menuIssues();
    void menuCommits();
    void menuPullRequests();
    void menuNotificaciones();

public:
    GestorRepositorio() {
        Usuario admin(1, "29/09/2026", "admin_root", "admin@empresa.com", "Administrador Principal", "29/09/2026");
        repo = new Repositorio(100, "29/09/2026", 1, "Proyecto_EDA", "Repositorio Central", true, admin);
    }

    ~GestorRepositorio() {
        delete repo;
    }

    void mostrarLogo();
    void mostrarMenuGeneral();
    void ejecutar();
};

void GestorRepositorio::mostrarLogo() {
    cout << "\n";
    cout << "\t" << "  " << string(82, '=') << endl;
    cout << "\t" << "||      /$$$$$$  /$$   /$$     /$$   /$$                                          ||" << endl;
    cout << "\t" << "||     /$$__  $$|__/  | $$    | $$  | $$                                          ||" << endl;
    cout << "\t" << "||    | $$  \\__/ /$$ /$$$$$$  | $$  | $$  /$$$$$$  /$$   /$$  /$$$$$$$  /$$$$$$   ||" << endl;
    cout << "\t" << "||    | $$ /$$$$| $$|_  $$_/  | $$$$$$$$ /$$__  $$| $$  | $$ /$$_____/ /$$__  $$  ||" << endl;
    cout << "\t" << "||    | $$|_  $$| $$  | $$    | $$__  $$| $$  \\ $$| $$  | $$|  $$$$$$ | $$$$$$$$  ||" << endl;
    cout << "\t" << "||    | $$  \\ $$| $$  | $$ /$$| $$  | $$| $$  | $$| $$  | $$ \\____  $$| $$_____/  ||" << endl;
    cout << "\t" << "||    |  $$$$$$/| $$  |  $$$$/| $$  | $$|  $$$$$$/|  $$$$$$/ /$$$$$$$/|  $$$$$$$  ||" << endl;
    cout << "\t" << "||     \\______/ |__/   \\___/  |__/  |__/ \\______/  \\______/ |_______/  \\_______/  ||" << endl;
    cout << "\t" << "  " << string(82, '=') << endl;
}

void GestorRepositorio::mostrarMenuGeneral() {
    cout << string(10, ' ') << " MENU PRINCIPAL" << endl;
    cout << endl;
    cout << "\t 1. Gestion de Issues " << endl;
    cout << "\t 2. Gestion de Commits " << endl;
    cout << "\t 3. Gestion de Pull Requests " << endl;
    cout << "\t 4. Gestion de Notificaciones " << endl;
    cout << "\t 5. Gestion de Ramas " << endl;
    cout << "\t 6. Persistencia (Archivos) " << endl;
    cout << "\t 0. Salir del sistema " << endl;
    cout << endl;
    cout << string(10, ' ') << " Ingrese una opcion: ";
}

void GestorRepositorio::ejecutar() {
    int opcion = -1;

    do {
        system("cls");
        mostrarLogo();
        mostrarMenuGeneral();

        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Entrada invalida. Por favor, ingrese un numero.\n";
            system("pause");
            continue;
        }

        switch (opcion) {
        case 1:
            menuIssues();
            break;
        case 2:
            menuCommits();
            break;
        case 3:
            menuPullRequests();
            break;
        case 4:
            menuNotificaciones();
            break;
        case 5:
            cout << "\n>> Modulo de Ramas (En construccion por el equipo)...\n";
            system("pause");
            break;
        case 6:
            cout << "\n>> Guardando datos en archivos .txt y .bin...\n";
            system("pause");
            break;
        case 0:
            cout << "\nSaliendo del sistema... ¡bye bye!\n";
            break;
        default:
            cout << "\nOpcion no valida. Intente de nuevo.\n";
            system("pause");
            break;
        }
    } while (opcion != 0);
}

void GestorRepositorio::menuIssues() {
    int opc = -1;
    do {
        system("cls");
        cout << "\n--- GESTION DE ISSUES ---\n";
        cout << "1. Reportar nuevo Issue\n";
        cout << "2. Ver todos los Issues\n";
        cout << "0. Volver al menu principal\n";
        cout << "Opcion: ";
        cin >> opc;

        if (opc == 1) {
            string titulo, desc, etiqueta;
            int prioridad;

            cout << "Ingrese titulo: ";
            cin.ignore();
            getline(cin, titulo);
            cout << "Ingrese descripcion: ";
            getline(cin, desc);
            cout << "Ingrese etiqueta (ej. Bug, Mejora): ";
            getline(cin, etiqueta);
            cout << "Ingrese prioridad (1-Alta, 2-Media, 3-Baja): ";
            cin >> prioridad;

            Issue* nuevoIssue = new Issue(1, "29/09/2026", titulo, desc, etiqueta, prioridad);
            repo->agregarIssue(nuevoIssue);
            system("pause");
        }
        else if (opc == 2) {
            repo->listarIssues();
            system("pause");
        }
    } while (opc != 0);
}

void GestorRepositorio::menuCommits() {
    int opc = -1;
    do {
        system("cls");
        cout << "\n--- GESTION DE COMMITS (PILA) ---\n";
        cout << "1. Hacer un nuevo Commit (Push)\n";
        cout << "2. Deshacer ultimo Commit (Pop)\n";
        cout << "3. Ver historial de Commits\n";
        cout << "4. Invertir historial (Recursividad)\n";
        cout << "0. Volver\n";
        cout << "Opcion: ";
        cin >> opc;

        if (opc == 1) {
            string hash, msg, archivos;
            cout << "Hash del commit (ej. a1b2c3d): ";
            cin >> hash;
            cout << "Mensaje del commit: ";
            cin.ignore();
            getline(cin, msg);
            cout << "Archivos modificados: ";
            getline(cin, archivos);

            Commit* c = new Commit(1, "29/09/2026", hash, msg, "29/09/2026", archivos);
            repo->agregarCommit(c);
            system("pause");
        }
        else if (opc == 2) {
            cout << "\nFuncion para extraer el ultimo commit de la pila...\n";
            system("pause");
        }
        else if (opc == 3) {
            repo->listarCommits();
            system("pause");
        }
        else if (opc == 4) {
            repo->invertirHistorialCommits();
            system("pause");
        }
    } while (opc != 0);
}

void GestorRepositorio::menuPullRequests() {
    int opc = -1;
    do {
        system("cls");
        cout << "\n--- GESTION DE PULL REQUESTS (LISTA DOBLE) ---\n";
        cout << "1. Crear Pull Request\n";
        cout << "2. Ver todos los Pull Requests\n";
        cout << "3. Ordenar PRs por Prioridad (HeapSort)\n";
        cout << "0. Volver\n";
        cout << "Opcion: ";
        cin >> opc;

        if (opc == 1) {
            string titulo, ramaOrigen, ramaDestino;
            int prioridad;

            cout << "Titulo del PR: ";
            cin.ignore();
            getline(cin, titulo);
            cout << "Rama origen: ";
            getline(cin, ramaOrigen);
            cout << "Rama destino: ";
            getline(cin, ramaDestino);
            cout << "Prioridad (3-Alta, 2-Media, 1-Baja): ";
            cin >> prioridad;

            Usuario autor(1, "29/09/2026", "dev_user", "dev@upc.edu.pe", "Desarrollador", "29/09/2026");
            Usuario revisor(2, "29/09/2026", "rev_user", "rev@upc.edu.pe", "Revisor", "29/09/2026");

            PullRequest* pr = new PullRequest(1, "29/09/2026", titulo, ramaOrigen, ramaDestino, "abierto", prioridad, autor, revisor);
            repo->agregarPullRequest(pr);
            system("pause");
        }
        else if (opc == 2) {
            repo->listarPullRequests();
            system("pause");
        }
        else if (opc == 3) {
            repo->ordenarPullRequestsPorPrioridad();
            system("pause");
        }
    } while (opc != 0);
}

void GestorRepositorio::menuNotificaciones() {
    int opc = -1;
    do {
        system("cls");
        cout << "\n--- BANDEJA DE NOTIFICACIONES (COLA) ---\n";
        cout << "1. Generar notificacion de prueba (Enqueue)\n";
        cout << "2. Leer y borrar notificacion mas antigua (Dequeue)\n";
        cout << "0. Volver\n";
        cout << "Opcion: ";
        cin >> opc;

        if (opc == 1) {
            Notificacion* n = new Notificacion(1, "29/09/2026", "Alguien comento tu PR", "PullRequest", false, "29/09/2026");
            repo->agregarNotificacion(n);
            system("pause");
        }
        else if (opc == 2) {
            cout << "\nExtrayendo la notificacion del frente de la cola...\n";
            system("pause");
        }
    } while (opc != 0);
}