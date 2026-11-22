#pragma once
#include <iostream>
#include <string>
#include <conio.h>
#include "ConsoleHelpers.h"
#include "Repositorio.h"
#include "Utils.h"
#include "GestorArchivos.h"
#include "GestorUsuarios.h"
#include "VistaLogin.h"
#include "GeneradorDataset.h"
#include "VistaMenu.h"

using namespace Utils;
using namespace std;

// =========================================================
// FUNCIONES AUXILIARES
// =========================================================

// Función auxiliar para pedir datos sin usar cin >>
string leerTextoEn(int x, int y, const string& placeholder, int maxCaracteres = 30) {
    string texto = "";
    ConsoleHelpers::mostrarCursor(true);

    while (true) {
        string visible = texto.empty() ? placeholder : texto;
        Color colorTexto = texto.empty() ? ColorFondo3 : Blanco;

        Pantalla::escribirEn(x, y, Pantalla::rellenar(visible, maxCaracteres), colorTexto, ColorFondo1);
        ConsoleHelpers::goToXY(x + texto.size(), y);

        int tecla = _getch();
        if (tecla == 13) break; // Enter
        if (tecla == 27) { texto = ""; break; } // ESC cancela
        if (tecla == 8) { if (!texto.empty()) texto.pop_back(); continue; } // Backspace
        if (tecla >= 32 && tecla < 127 && texto.size() < maxCaracteres) {
            texto.push_back((char)tecla);
        }
    }

    ConsoleHelpers::mostrarCursor(false);
    return texto;
}

// Función que dibuja el Dashboard de Issues en la parte derecha
void dibujarDashboardIssues(Repositorio* repo) {
    VistaMenu::dibujarTituloPanel("ISSUES", "Lista simple: reportar, listar, ordenar");

    int cantIssues = repo->getIssues()->getTamanio();
    int cantCommits = repo->getCommits()->getLongitud();
    int cantPRs = repo->getPullRequests()->getTamanio();
    int cantNotis = repo->getNotificaciones()->getTamanio();

    // Tarjetas superiores (repartidas en el nuevo ancho)
    VistaMenu::dibujarTarjeta(45, 5, "Issues", to_string(cantIssues), "ListaSimple");
    VistaMenu::dibujarTarjeta(75, 5, "Commits", to_string(cantCommits), "Pila");
    VistaMenu::dibujarTarjeta(105, 5, "Pull requests", to_string(cantPRs), "ListaDoble");
    VistaMenu::dibujarTarjeta(135, 5, "Notificaciones", to_string(cantNotis), "Cola");

    // Línea divisoria para la lista
    Pantalla::escribirEn(45, 10, string(85, '-'), ColorFondo3, ColorFondo1); // Un poco más corta para no chocar con el formulario
    int y = 12;
    int contador = 0;

    Nodo<Issue*>* actual = repo->getIssues()->getCabeza();
    while (actual != nullptr && contador < 5) {
        Issue* i = actual->getDato();
        string titulo = " #" + to_string(i->getIdEntidad()) + "  " + i->getTitulo();
        Pantalla::escribirEn(45, y, Pantalla::rellenar(titulo, 55), Blanco, ColorFondo1);

        Pantalla::escribirEn(105, y, " " + i->getEtiqueta() + " ", Cian, ColorFondo2);
        Pantalla::escribirEn(120, y, " PRIORIDAD " + to_string(i->getPrioridad()) + " ", Rosa, ColorFondo2);

        actual = actual->getSiguiente();
        y += 2;
        contador++;
    }

    if (repo->getIssues()->estaVacia()) {
        Pantalla::escribirEn(45, 12, "No hay issues registrados.", Lila, ColorFondo1);
    }
    Pantalla::escribirEn(45, 10, string(85, '-'), ColorFondo3, ColorFondo1);
}

void dibujarFormularioIssue() {
    int xInicio = 140;
    int ancho = 45;
    int yBase = 20;

    Pantalla::escribirEn(xInicio, yBase - 2, "NUEVO ISSUE", Amarillo, ColorFondo1);

    for (int i = 0; i < 20; i++) {
        Pantalla::escribirEn(xInicio, yBase + i, string(ancho, ' '), Blanco, ColorFondo2);
    }

    Pantalla::escribirEn(xInicio + 2, yBase + 1, "Titulo", Blanco, ColorFondo2);

    Pantalla::escribirEn(xInicio + 2, yBase + 4, "Descripcion", Blanco, ColorFondo2);

    Pantalla::escribirEn(xInicio + 2, yBase + 7, "Etiqueta", Blanco, ColorFondo2);
    Pantalla::escribirEn(xInicio + 25, yBase + 7, "Prioridad (1-3)", Blanco, ColorFondo2);

    Pantalla::escribirEn(xInicio + 2, yBase + 11, "      [ GUARDAR ISSUE ]      ", ColorFondo1, Rosa);
}

// Función que dibuja el Dashboard de Commits (Lista en el centro)
void dibujarDashboardCommits(Repositorio* repo) {
    VistaMenu::dibujarTituloPanel("COMMITS", "Pila LIFO: el mas reciente queda arriba");

    int cantCommits = repo->getCommits()->getLongitud();

    Pantalla::escribirEn(45, 5, "Total:", ColorFondo3, ColorFondo1);
    Pantalla::escribirEn(52, 5, to_string(cantCommits) + " commits", Amarillo, ColorFondo1);

    Pantalla::escribirEn(45, 7, string(105, '-'), ColorFondo3, ColorFondo1);

    Pila<Commit*>* pila = repo->getCommits();
    if (pila->estaVacia()) {
        Pantalla::escribirEn(45, 9, "No hay commits en el repositorio.", Lila, ColorFondo1);
        return;
    }

    Pila<Commit*> aux;
    int y = 9;
    int contador = 0;

    while (!pila->estaVacia() && contador < 5) {
        Commit* c = pila->peek();

        Pantalla::escribirEn(45, y, Pantalla::rellenar(" " + c->getHash(), 10), Cian, ColorFondo2);
        Pantalla::escribirEn(56, y, Pantalla::rellenar(" " + c->getMensaje(), 50), Blanco, ColorFondo1);

        Pantalla::escribirEn(108, y, Pantalla::rellenar(" " + c->getUsernameAutor(), 12), Lila, ColorFondo2);

        if (contador == 0) {
            Pantalla::escribirEn(122, y, " [ TOP ] ", ColorFondo1, Amarillo);
        }

        aux.push(c);
        pila->pop();
        y += 2;
        contador++;
    }

    while (!aux.estaVacia()) {
        pila->push(aux.peek());
        aux.pop();
    }

    Pantalla::escribirEn(45, 7, string(105, '-'), ColorFondo3, ColorFondo1);
}


void dibujarAccionesCommits() {
    int xInicio = 135;
    int ancho = 50;

    Pantalla::escribirEn(xInicio, 2, "PUSH (Nuevo Commit)", Amarillo, ColorFondo1);
    for (int i = 0; i < 11; i++) Pantalla::escribirEn(xInicio, 4 + i, string(ancho, ' '), Blanco, ColorFondo2);

    Pantalla::escribirEn(xInicio + 2, 5, "Mensaje:", Blanco, ColorFondo2);
    Pantalla::escribirEn(xInicio + 2, 7, string(ancho - 4, '_'), ColorFondo3, ColorFondo2);

    Pantalla::escribirEn(xInicio + 2, 9, "Archivos modificados:", Blanco, ColorFondo2);
    Pantalla::escribirEn(xInicio + 2, 11, string(ancho - 4, '_'), ColorFondo3, ColorFondo2);

    Pantalla::escribirEn(xInicio + 2, 13, "      [ HACER COMMIT ]      ", ColorFondo1, Rosa);

    Pantalla::escribirEn(xInicio, 17, "FILTROS DE BUSQUEDA", Amarillo, ColorFondo1);
    for (int i = 0; i < 10; i++) Pantalla::escribirEn(xInicio, 19 + i, string(ancho, ' '), Blanco, ColorFondo2);

    Pantalla::escribirEn(xInicio + 2, 20, "Palabra en mensaje:", Blanco, ColorFondo2);
    Pantalla::escribirEn(xInicio + 2, 22, string(ancho - 4, '_'), ColorFondo3, ColorFondo2);

    Pantalla::escribirEn(xInicio + 2, 24, "Autor (username):", Blanco, ColorFondo2);
    Pantalla::escribirEn(xInicio + 2, 26, string(ancho - 4, '_'), ColorFondo3, ColorFondo2);
}


// =========================================================
// CLASE GESTOR REPOSITORIO
// =========================================================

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

        int accion = -1;
        do {
            accion = VistaMenu::ejecutarMenu(
                usuarioActual->getUsername(),
                usuarioActual->getRol(),
                {
                    { "Issues",              1 },
                    { "Commits",             2 },
                    { "Pull Requests",       3 },
                    { "Notificaciones",      4 },
                    { "Ramas",               5 },
                    { "Guardar Datos",       6 },
                    { "Generar Dataset",     7, usuarioActual->getRol() == "Administrador" },
                    { "Cerrar Sesion",       8 },
                    { "Salir del sistema",   0 }
                }
            );

            if (accion == -1) accion = 8; // ESC cierra sesión

            switch (accion) {
            case 1: menuIssues(); break;
            case 2: menuCommits(); break;
            case 3: menuPullRequests(); break;
            case 4: menuNotificaciones(); break;
            case 5: menuRamas(); break;
            case 6:
                GestorArchivos::guardarDatos(repo);
                usuarios.guardar();
                system("pause");
                break;
            case 7:
                GeneradorDataset::poblarRepositorio(repo, 500, 200, 150);
                break;
            case 8: cerrarSesion = true; break;
            case 0:
                cout << "\nSaliendo del sistema... bye bye!\n";
                salir = true;
                break;
            }

            if (!cerrarSesion && !salir) {
                ConsoleHelpers::fillBackgroundRGB(ColorFondo1);
            }

        } while (accion != 0 && !cerrarSesion);
    }
}

void GestorRepositorio::menuIssues() {
    int accion = -1;
    do {
        accion = VistaMenu::ejecutarSubMenu(
            usuarioActual->getUsername(),
            usuarioActual->getRol(),
            {
                { "Ver Dashboard",  1 },
                { "Reportar Issue", 2 },
                { "Ordenar Issues", 3 },
                { "Volver al Menu", 0 }
            },
            [this]() { dibujarDashboardIssues(this->repo); }
        );

        switch (accion) {
        case 1:
            dibujarDashboardIssues(repo);
            break;

        case 2: {

            dibujarDashboardIssues(repo);

            dibujarFormularioIssue();

            int xForm = 142;
            int yForm = 20;

            Pantalla::escribirEn(xForm, yForm + 2, string(40, '_'), ColorFondo3, ColorFondo2);
            string titulo = leerTextoEn(xForm + 1, yForm + 2, "Ingrese titulo", 38);
            if (titulo.empty()) break;


            Pantalla::escribirEn(xForm, yForm + 5, string(40, '_'), ColorFondo3, ColorFondo2);
            string desc = leerTextoEn(xForm + 1, yForm + 5, "Ingrese descripcion", 38);

            Pantalla::escribirEn(xForm, yForm + 8, string(20, '_'), ColorFondo3, ColorFondo2);
            string etiqueta = leerTextoEn(xForm + 1, yForm + 8, "Ej. Bug", 18);

            Pantalla::escribirEn(xForm + 23, yForm + 8, string(10, '_'), ColorFondo3, ColorFondo2);
            string prioridadStr = leerTextoEn(xForm + 24, yForm + 8, "1", 2);

            int prioridad = 1;
            try { prioridad = stoi(prioridadStr); }
            catch (...) {}

            int nuevoId = repo->getIssues()->getTamanio() + 1;
            Issue* nuevoIssue = new Issue(nuevoId, "29/09/2026", titulo, desc, etiqueta, prioridad);
            repo->agregarIssue(nuevoIssue);

            Pantalla::escribirEn(xForm, yForm + 13, ">>> Issue creado exitosamente!", Verde, ColorFondo1);
            Pantalla::escribirEn(xForm, yForm + 14, "Presione una tecla para volver...", Lila, ColorFondo1);
            _getch();

            dibujarDashboardIssues(repo);
            break;
        }
        case 3: {
            repo->ordenarIssuesPorPrioridad();
            dibujarDashboardIssues(repo);
            Pantalla::escribirEn(45, 25, ">>> Issues ordenados por prioridad.", Amarillo, ColorFondo1);
            _getch();
            dibujarDashboardIssues(repo);
            break;
        }
        }
    } while (accion != 0);
}

void GestorRepositorio::menuCommits() {
    int accion = -1;
    do {
        accion = VistaMenu::ejecutarSubMenu(
            usuarioActual->getUsername(),
            usuarioActual->getRol(),
            {
                { "Ver Historial",      1 },
                { "Hacer Commit (Push)", 2 },
                { "Deshacer Commit",    3 },
                { "Ver Tope (Peek)",    4 },
                { "Invertir Pila",      5 },
                { "Ordenar (MergeSort)",6 },
                { "Buscar por Hash",    7 },
                { "Filtrar Palabra",    8 },
                { "Filtrar Autor",      9 },
                { "Volver al Menu",     0 }
            },
            [this]() {
                dibujarDashboardCommits(this->repo);
                dibujarAccionesCommits();
            }
        );

        Pantalla::escribirEn(45, 25, string(100, ' '), Blanco, ColorFondo1);

        switch (accion) {
        case 1:
            break;

        case 2: {
            int xForm = 137;
            int yForm = 4;

            string msg = leerTextoEn(xForm, yForm + 3, "feat: describe el cambio", 44);
            if (msg.empty()) break;

            string arch = leerTextoEn(xForm, yForm + 7, "main.cpp, pila.h", 44);

            Usuario* autorCommit = new Usuario(1, "04/10/2026", usuarioActual->getUsername(), "mail@mail.com", usuarioActual->getNombre(), "04/10/2026");
            Commit* c = new Commit(1, "04/10/2026", "", msg, autorCommit, nullptr, arch);
            repo->agregarCommit(c);

            Pantalla::escribirEn(45, 25, ">>> Commit guardado: " + c->getHash(), Verde, ColorFondo1);
            _getch();
            break;
        }
        case 3: {
            if (repo->getCommits()->estaVacia()) {
                Pantalla::escribirEn(45, 25, "[!] La pila esta vacia.", Rosa, ColorFondo1);
            }
            else {
                Commit* c = repo->getCommits()->peek();
                repo->getCommits()->pop();
                Pantalla::escribirEn(45, 25, ">>> Commit deshecho: " + c->getMensaje(), Amarillo, ColorFondo1);
            }
            _getch();
            break;
        }
        case 4: {
            if (!repo->getCommits()->estaVacia()) {
                Commit* c = repo->getCommits()->peek();
                Pantalla::escribirEn(45, 25, ">>> TOPE: " + c->getHash() + " - " + c->getMensaje(), Cian, ColorFondo1);
            }
            _getch();
            break;
        }
        case 5: {
            repo->getCommits()->invertir();
            Pantalla::escribirEn(45, 25, ">>> Pila invertida correctamente.", Verde, ColorFondo1);
            _getch();
            break;
        }
        case 6: {
            repo->ordenarCommitsPorMensaje();
            Pantalla::escribirEn(45, 25, ">>> Pila ordenada por mensaje.", Verde, ColorFondo1);
            _getch();
            break;
        }
        case 7: {
            int xForm = 137;
            int yForm = 19;
            string hash = leerTextoEn(xForm, yForm + 8, "Ingrese Hash a buscar...", 44); // Ajustado
            if (hash.empty()) break;

            Commit* c = repo->buscarCommitPorHash(hash);
            if (c != nullptr) {
                Pantalla::escribirEn(45, 25, ">>> [OK] Hash encontrado: " + c->getMensaje(), Verde, ColorFondo1);
            }
            else {
                Pantalla::escribirEn(45, 25, ">>> [!] No existe el hash: " + hash, Rosa, ColorFondo1);
            }
            _getch();
            break;
        }
        case 8: {
            int xForm = 137;
            int yForm = 19;
            string palabra = leerTextoEn(xForm, yForm + 3, "Ej. fix, login...", 44);
            if (palabra.empty()) break;

            for (int i = 9; i < 24; i++) Pantalla::escribirEn(45, i, string(105, ' '), Blanco, ColorFondo1);
            Pantalla::escribirEn(45, 7, string(105, '-'), ColorFondo3, ColorFondo1);

            int y = 9;
            int contador = 0;
            Pila<Commit*>* pila = repo->getCommits();
            Pila<Commit*> aux;

            while (!pila->estaVacia()) {
                Commit* c = pila->peek();

                if (c->getMensaje().find(palabra) != string::npos) {
                    Pantalla::escribirEn(45, y, Pantalla::rellenar(" " + c->getHash(), 10), Cian, ColorFondo2);
                    Pantalla::escribirEn(56, y, Pantalla::rellenar(" " + c->getMensaje(), 50), Blanco, ColorFondo1);
                    Pantalla::escribirEn(108, y, Pantalla::rellenar(" " + c->getUsernameAutor(), 12), Lila, ColorFondo2);

                    if (contador == 0) {
                        Pantalla::escribirEn(122, y, " [ TOP ] ", ColorFondo1, Amarillo);
                    }
                    y += 2;
                    contador++;
                }

                aux.push(c);
                pila->pop();
            }

            while (!aux.estaVacia()) {
                pila->push(aux.peek());
                aux.pop();
            }

            if (contador == 0) {
                Pantalla::escribirEn(45, 9, "No se encontraron commits con la palabra: " + palabra, Lila, ColorFondo1);
            }
            else {
                Pantalla::escribirEn(45, y + 1, ">>> " + to_string(contador) + " commits encontrados con '" + palabra + "'", Verde, ColorFondo1);
            }
            _getch();
            break;
        }
        case 9: {
            int xForm = 137;
            int yForm = 19;
            string autor = leerTextoEn(xForm, yForm + 7, "Ej. michael, admin_root", 44);
            if (autor.empty()) break;

            for (int i = 9; i < 24; i++) Pantalla::escribirEn(45, i, string(105, ' '), Blanco, ColorFondo1);
            Pantalla::escribirEn(45, 7, string(105, '-'), ColorFondo3, ColorFondo1);

            int y = 9;
            int contador = 0;
            Pila<Commit*>* pila = repo->getCommits();
            Pila<Commit*> aux;

            while (!pila->estaVacia()) {
                Commit* c = pila->peek();

                if (c->getUsernameAutor() == autor) {
                    Pantalla::escribirEn(45, y, Pantalla::rellenar(" " + c->getHash(), 10), Cian, ColorFondo2);
                    Pantalla::escribirEn(56, y, Pantalla::rellenar(" " + c->getMensaje(), 50), Blanco, ColorFondo1);
                    Pantalla::escribirEn(108, y, Pantalla::rellenar(" " + c->getUsernameAutor(), 12), Lila, ColorFondo2);

                    if (contador == 0) {
                        Pantalla::escribirEn(122, y, " [ TOP ] ", ColorFondo1, Amarillo);
                    }
                    y += 2;
                    contador++;
                }

                aux.push(c);
                pila->pop();
            }

            while (!aux.estaVacia()) {
                pila->push(aux.peek());
                aux.pop();
            }

            if (contador == 0) {
                Pantalla::escribirEn(45, 9, "No se encontraron commits del autor: " + autor, Lila, ColorFondo1);
            }
            else {
                Pantalla::escribirEn(45, y + 1, ">>> " + to_string(contador) + " commits de '" + autor + "'", Verde, ColorFondo1);
            }
            _getch();
            break;
        }
        }
    } while (accion != 0);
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

void GestorRepositorio::mostrarLogo() {}
void GestorRepositorio::mostrarMenuGeneral() {}
bool GestorRepositorio::tieneRol(const string& rol1, const string& rol2) { return true; }
void GestorRepositorio::accesoDenegado() {}