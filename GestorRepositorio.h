#pragma once
#include <iostream>
#include <string>
#include "ConsoleHelpers.h"
#include "Repositorio.h"
#include "Utils.h"
#include "GestorArchivos.h"
#include "GestorUsuarios.h"
#include "VistaLogin.h"
#include "GeneradorDataset.h"

using namespace Utils;
using namespace std;

class GestorRepositorio {
private:
    Repositorio* repo;
    GestorUsuarios usuarios;
    Usuario* usuarioActual = nullptr;
    bool cerrarSesion = false;

    bool tieneRol(const string& rol1, const string& rol2 = "");
    void accesoDenegado();

    void menuIssues();
    void menuCommits();
    void menuPullRequests();
    void menuNotificaciones();
    void menuRamas();

    PullRequest* obtenerPRPorIndice(int indice);

public:
    GestorRepositorio() {
        Usuario* admin = new Usuario(1, "29/09/2026", "admin_root", "admin@gmail.com", "Administrador Principal", "29/09/2026");
        repo = new Repositorio(100, "29/09/2026", 1, "Proyecto_EDA", "Repositorio Central", true, admin);

        GestorArchivos::cargarDatos(repo);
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
    cout << endl;
    cout << string(10, ' ') << " MENU PRINCIPAL" << endl;
    cout << string(10, ' ') << " Sesion: " << usuarioActual->getUsername()
        << "  [" << usuarioActual->getRol() << "]" << endl;
    cout << endl;
    cout << "\t 1. Gestion de Issues " << endl;
    cout << "\t 2. Gestion de Commits " << endl;
    cout << "\t 3. Gestion de Pull Requests " << endl;
    cout << "\t 4. Gestion de Notificaciones " << endl;
    cout << "\t 5. Gestion de Ramas " << endl;
    cout << "\t 6. Guardar Datos (Persistencia) " << endl;
    cout << "\t 7. Generar Dataset Masivo (Pruebas de Estres) " << endl; // <-- Nueva opcion
    cout << "\t 8. Cerrar sesion " << endl;
    cout << "\t 0. Salir del sistema " << endl;
    cout << endl;
    cout << string(10, ' ') << " Ingrese una opcion: ";
}

void GestorRepositorio::ejecutar() {
    bool salir = false;

    while (!salir) {

        cin.clear();
        cin.ignore(1000, '\n');
        system("cls");

        usuarioActual = VistaLogin::pedirCredenciales(usuarios);
        if (usuarioActual == nullptr) break;

        ConsoleHelpers::restaurarConsolaClasica();
        cerrarSesion = false;
        int opcion = -1;

        do {
            system("cls");
            mostrarLogo();
            mostrarMenuGeneral();

            if (!(cin >> opcion)) {
                cin.clear();
                cin.ignore(1000, '\n');
                opcion = -1;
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
                menuRamas();
                break;
            case 6:
                GestorArchivos::guardarDatos(repo);
                usuarios.guardar();
                system("pause");
                break;
            case 7:
               
                GeneradorDataset::poblarRepositorio(repo, 500, 200, 150);
                break;
            case 8:
                cerrarSesion = true;
                break;
            case 0:
                cout << "\nSaliendo del sistema... bye bye!\n";
                salir = true;
                break;
            default:
                cout << "\nOpcion no valida. Intente de nuevo.\n";
                system("pause");
                break;
            }
        } while (opcion != 0 && !cerrarSesion);
    }
}

bool GestorRepositorio::tieneRol(const string& rol1, const string& rol2) {
    string rolActual = usuarioActual->getRol();
    return rolActual == rol1 || rolActual == rol2;
}

void GestorRepositorio::accesoDenegado() {
    cout << "\n[x] Acceso denegado: tu rol (" << usuarioActual->getRol()
        << ") no permite esta accion.\n";
    system("pause");
}

void GestorRepositorio::menuIssues() {
    int opc = -1;
    do {
        system("cls");
        mostrarTituloSubmenu("GESTION DE ISSUES");
        cout << "\n\t1. Reportar nuevo Issue\n";
        cout << "\t2. Ver todos los Issues\n";
        cout << "\t3. Ordenar Issues por Prioridad (QuickSort)\n";
        cout << "\t0. Volver\n\n Opcion: ";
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
        else if (opc == 3) {
            repo->ordenarIssuesPorPrioridad();
            system("pause");
        }
    } while (opc != 0);
}

void GestorRepositorio::menuCommits() {
    int opc = -1;
    do {
        system("cls");
        mostrarTituloSubmenu("GESTION DE COMMITS (PILA)");
        cout << endl;
        cout << "\t1. Hacer un nuevo Commit (Push)\n";
        cout << "\t2. Deshacer ultimo Commit (Pop)\n";
        cout << "\t3. Ver commit mas reciente (Peek)\n";
        cout << "\t4. Ver historial completo de Commits\n";
        cout << "\t5. Invertir el orden de la Pila (Recursivo)\n";
        cout << "\t6. Contar commits con una palabra\n";
        cout << "\t7. Listar commits del autor\n";
        cout << "\t8. Ordenar commits por mensaje (MergeSort)\n";
        cout << "\t9. Buscar commit por Hash (HashTable O(1))\n"; // <-- Nueva opcion
        cout << "\t0. Volver\n";
        cout << endl;
        cout << " Opcion: ";
        cin >> opc;

        switch (opc) {
        case 1: {
            string msg, archivos, usernameAutor;
            cout << "Mensaje del commit: ";
            cin.ignore();
            getline(cin, msg);
            cout << "Archivos modificados: ";
            getline(cin, archivos);
            cout << "Username del autor: ";
            getline(cin, usernameAutor);

            Usuario* autorCommit = new Usuario(1, "04/10/2026", usernameAutor, usernameAutor + "@mail.com", usernameAutor, "04/10/2026");

            Commit* c = new Commit(1, "04/10/2026", "", msg, autorCommit, nullptr, archivos);
            repo->agregarCommit(c);

            cout << "\n>>> Hash generado: " << c->getHash() << endl;
            system("pause");
            break;
        }
        case 2:
            if (repo->getCommits()->estaVacia()) {
                cout << "\n[x] La pila esta vacia. No hay commits que deshacer.\n";
            }
            else {
                Commit* c = repo->getCommits()->peek();
                cout << "\n Commit deshecho: " << c->getMensaje() << endl;
                repo->getCommits()->pop();
            }
            system("pause");
            break;
        case 3:
            if (repo->getCommits()->estaVacia()) {
                cout << "\n[!] La pila esta vacia.\n";
            }
            else {
                cout << repo->getCommits()->peek()->toString();
                cout << endl;
            }
            system("pause");
            break;
        case 4:
            repo->listarCommits();
            system("pause");
            break;
        case 5:
            repo->getCommits()->invertir();
            cout << "\n Pila invertida correctamente mediante recursividad.\n";
            system("pause");
            break;
        case 6: {
            string palabra;
            cout << " Ingrese la palabra a buscar: ";
            cin >> palabra;
            repo->getCommits()->listarCommitsConPalabra(palabra);
            system("pause");
            break;
        }
        case 7: {
            string username;
            cout << " Ingrese el username del autor: ";
            cin >> username;
            repo->getCommits()->listarCommitsPorAutor(username);
            system("pause");
            break;
        }
        case 8:
            repo->ordenarCommitsPorMensaje();
            system("pause");
            break;
        case 9: { 
            string hashBuscado;
            cout << " Ingrese el Hash del commit a buscar: ";
            cin >> hashBuscado;
            Commit* c = repo->buscarCommitPorHash(hashBuscado);
            if (c != nullptr) {
                cout << "\n [OK] Commit encontrado (O(1)):\n " << c->toString() << endl;
            }
            else {
                cout << "\n [!] No se encontro ningun commit con el hash: " << hashBuscado << endl;
            }
            system("pause");
            break;
        }
        }
    } while (opc != 0);
}

void GestorRepositorio::menuPullRequests() {
    int opc = -1;
    do {
        system("cls");
        mostrarTituloSubmenu("GESTION DE PULL REQUESTS");
        cout << endl;
        cout << "\t1. Crear Pull Request\n";
        cout << "\t2. Ver todos los Pull Requests\n";
        cout << "\t3. Ordenar PRs por Prioridad (HeapSort)\n";
        cout << "\t4. Aprobar PR\n";
        cout << "\t5. Rechazar PR\n";
        cout << "\t6. Mergear PR\n";
        cout << "\t0. Volver\n";
        cout << endl;
        cout << " Opcion: ";
        cin >> opc;

        if (opc == 1) {
            string titulo, ramaOrigen, ramaDestino, usernameAutor, usernameRevisor;
            int prioridad;

            cout << "Titulo del PR: ";
            cin.ignore();
            getline(cin, titulo);
            cout << "Rama origen: ";
            getline(cin, ramaOrigen);
            cout << "Rama destino: ";
            getline(cin, ramaDestino);
            cout << "Username del autor: ";
            getline(cin, usernameAutor);
            cout << "Username del revisor asignado: ";
            getline(cin, usernameRevisor);
            cout << "Prioridad (3-Alta, 2-Media, 1-Baja): ";
            cin >> prioridad;
            Usuario autorPR(1, "04/10/2026", usernameAutor, usernameAutor + "@mail.com", usernameAutor, "04/10/2026");
            Usuario revisorPR(2, "04/10/2026", usernameRevisor, usernameRevisor + "@mail.com", usernameRevisor, "04/10/2026");
            PullRequest* pr = new PullRequest(1, "04/10/2026", titulo, ramaOrigen,
                ramaDestino, "abierto", prioridad, autorPR, revisorPR);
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
        else if (opc == 4 || opc == 5 || opc == 6) {
            ListaDoble<PullRequest*>* prs = repo->getPullRequests();
            if (prs->getTamanio() == 0) {
                cout << "\n[!] No hay Pull Requests registrados.\n";
                system("pause");
                continue;
            }

            cout << "\n--- PRs DISPONIBLES ---\n";
            NodoDoble<PullRequest*>* aux = prs->getCabeza();
            int idx = 0;
            while (aux != nullptr) {
                cout << " [" << idx << "] " << aux->getDato()->toString() << endl;
                aux = aux->getSiguiente();
                idx++;
            }

            int seleccion;
            cout << "\nSeleccione el indice del PR: ";
            cin >> seleccion;

            PullRequest* pr = obtenerPRPorIndice(seleccion);
            if (pr == nullptr) {
                cout << "[!] Indice invalido.\n";
                system("pause");
                continue;
            }

            if (opc == 4) {
                pr->aprobar();
            }
            else if (opc == 5) {
                pr->rechazar();
            }
            else if (opc == 6) {
                pr->mergear();
            }
            system("pause");
        }
    } while (opc != 0);
}

void GestorRepositorio::menuNotificaciones() {
    int opc = -1;
    do {
        system("cls");
        mostrarTituloSubmenu("GESTION DE NOTIFICACIONES (COLA)");
        cout << endl;
        cout << "\t1. Generar notificacion de prueba (Enqueue)\n";
        cout << "\t2. Leer y borrar notificacion mas antigua (Dequeue)\n";
        cout << "\t3. Marcar la primera notificacion como leida\n";
        cout << "\t0. Volver\n";
        cout << " Opcion: ";
        cin >> opc;

        if (opc == 1) {
            Notificacion* n = new Notificacion(1, "29/09/2026",
                "Alguien comento tu PR", "PullRequest", false, "29/09/2026");
            repo->agregarNotificacion(n);
            system("pause");
        }
        else if (opc == 2) {
            if (repo->getNotificaciones()->estaVacia()) {
                cout << "\n[!] No hay notificaciones pendientes.\n";
            }
            else {
                Notificacion* extraida = repo->getNotificaciones()->desencolar();
                cout << "\nNotificacion extraida: " << extraida->toString() << endl;
                delete extraida;
            }
            system("pause");
        }
        else if (opc == 3) {
            if (repo->getNotificaciones()->estaVacia()) {
                cout << "\n[!] No hay notificaciones.\n";
            }
            else {
                Notificacion* n = repo->getNotificaciones()->frente();
                n->marcarLeido();
                cout << "\nNotificacion marcada como leida:\n " << n->toString() << endl;
            }
            system("pause");
        }
    } while (opc != 0);
}

void GestorRepositorio::menuRamas() {
    int opc = -1;
    do {
        system("cls");
        mostrarTituloSubmenu("GESTION DE RAMAS (LISTA CIRCULAR)");
        cout << "\n\t1. Crear nueva Rama\n";
        cout << "\t2. Ver todas las Ramas\n";
        cout << "\t3. Recorrido recursivo de Ramas\n";
        cout << "\t4. Contar subramas de una rama\n";
        cout << "\t5. Buscar rama por nombre\n";
        cout << "\t0. Volver\n\n Opcion: ";
        cin >> opc;

        if (opc == 1) {
            string nombreRama;
            cout << "Ingrese el nombre de la nueva rama: ";
            cin >> nombreRama;
            Rama* nuevaRama = new Rama(1, "04/10/2026", nombreRama);
            repo->getRamas()->insertar(nuevaRama);
            cout << "\nRama '" << nombreRama << "' creada.\n";
            system("pause");
        }
        else if (opc == 2) {
            cout << "\n--- LISTA DE RAMAS ---\n";
            if (repo->getRamas()->estaVacia()) {
                cout << "No hay ramas registradas.\n";
            }
            else {
                repo->getRamas()->recorrer();
            }
            system("pause");
        }
        else if (opc == 3) {
            repo->recorrerRamas();
            system("pause");
        }
        else if (opc == 4) {
            string nombre;
            cout << "Nombre de la rama: ";
            cin >> nombre;

            ListaCircular<Rama*>* ramas = repo->getRamas();
            if (ramas->estaVacia()) {
                cout << "[!] No hay ramas registradas.\n";
            }
            else {
                Rama* encontrada = ramas->buscarSi([&nombre](Rama* r) {
                    return r->getNombre() == nombre;
                    });

                if (encontrada != nullptr) {
                    cout << "\nRama '" << nombre << "' tiene "
                        << encontrada->contarSubramas() << " subramas.\n";
                }
                else {
                    cout << "[!] No se encontro la rama '" << nombre << "'.\n";
                }
            }
            system("pause");
        }
        else if (opc == 5) {
            string nombre;
            cout << "Nombre a buscar: ";
            cin >> nombre;

            ListaCircular<Rama*>* ramas = repo->getRamas();
            if (ramas->estaVacia()) {
                cout << "[!] No hay ramas.\n";
            }
            else {
                Rama* encontrada = ramas->buscarSi([&nombre](Rama* r) {
                    return r->getNombre() == nombre;
                    });

                if (encontrada != nullptr) {
                    cout << "\n" << encontrada->toString() << endl;
                }
                else {
                    cout << "[!] No se encontro.\n";
                }
            }
            system("pause");
        }
    } while (opc != 0);
}

PullRequest* GestorRepositorio::obtenerPRPorIndice(int indice) {
    ListaDoble<PullRequest*>* prs = repo->getPullRequests();
    if (indice < 0 || indice >= prs->getTamanio()) return nullptr;
    NodoDoble<PullRequest*>* aux = prs->getCabeza();
    for (int i = 0; i < indice && aux != nullptr; i++) {
        aux = aux->getSiguiente();
    }
    return aux ? aux->getDato() : nullptr;
}