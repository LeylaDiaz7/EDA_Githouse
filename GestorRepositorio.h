#pragma once
#include <iostream>
#include <string>
#include <vector>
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

string leerTextoEn(int x, int y, const string& placeholder, int maxCaracteres = 30) {
    string texto = "";
    ConsoleHelpers::mostrarCursor(true);

    while (true) {
        string visible = texto.empty() ? placeholder : texto;
        Color colorTexto = texto.empty() ? ColorFondo3 : Blanco;

        Pantalla::escribirEn(x, y, Pantalla::rellenar(visible, maxCaracteres), colorTexto, ColorFondo1);
        ConsoleHelpers::goToXY(x + texto.size(), y);

        int tecla = _getch();
        if (tecla == 13) break;
        if (tecla == 27) { texto = ""; break; }
        if (tecla == 8) { if (!texto.empty()) texto.pop_back(); continue; }
        if (tecla >= 32 && tecla < 127 && texto.size() < maxCaracteres) {
            texto.push_back((char)tecla);
        }
    }

    ConsoleHelpers::mostrarCursor(false);
    return texto;
}

void dibujarTarjetaMatriz(int x, int y, const string& titulo, const string& valor, const Color& colorValor) {
    Pantalla::dibujarMatriz(Vistas::tarjetaResumen, x, y);
    Pantalla::escribirEn(x + 2, y + 1, Pantalla::rellenar(titulo, 20), Lila, ColorFondo2);
    Pantalla::escribirEn(x + 2, y + 2, Pantalla::rellenar(valor, 20), colorValor, ColorFondo2);
}

void dibujarDashboardIssues(Repositorio* repo) {
    VistaMenu::dibujarTituloPanel("ISSUES", "Lista simple: reportar, listar, ordenar");

    int cantIssues = repo->getIssues()->getTamanio();
    int cantCommits = repo->getCommits()->getLongitud();
    int cantPRs = repo->getPullRequests()->getTamanio();
    int cantNotis = repo->getNotificaciones()->getTamanio();

    dibujarTarjetaMatriz(45, 5, "ISSUES", to_string(cantIssues), Blanco);
    dibujarTarjetaMatriz(71, 5, "COMMITS", to_string(cantCommits), Amarillo);
    dibujarTarjetaMatriz(97, 5, "PULL REQUESTS", to_string(cantPRs), Cian);
    dibujarTarjetaMatriz(123, 5, "NOTIFICACIONES", to_string(cantNotis), Verde);

    Pantalla::dibujarMatriz(Vistas::barraTablaPR, 45, 12);
    Pantalla::escribirEn(47, 13, "ID", Amarillo, ColorFondo2);
    Pantalla::escribirEn(52, 13, "TITULO", Amarillo, ColorFondo2);
    Pantalla::escribirEn(82, 13, "ETIQUETA", Amarillo, ColorFondo2);
    Pantalla::escribirEn(96, 13, "PRIORIDAD", Amarillo, ColorFondo2);

    for (int f = 16; f < 36; f++) {
        Pantalla::escribirEn(45, f, string(64, ' '), Blanco, ColorFondo1);
    }

    if (repo->getIssues()->estaVacia()) {
        Pantalla::escribirEn(47, 17, "No hay issues registrados.", Lila, ColorFondo1);
        return;
    }

    Nodo<Issue*>* actual = repo->getIssues()->getCabeza();
    int y = 16;
    int contador = 0;

    while (actual != nullptr && contador < 9) {
        Issue* i = actual->getDato();
        Pantalla::escribirEn(47, y, "#" + to_string(i->getIdEntidad()), Cian, ColorFondo1);
        Pantalla::escribirEn(52, y, Pantalla::rellenar(i->getTitulo(), 28), Blanco, ColorFondo1);
        Pantalla::escribirEn(82, y, Pantalla::centrar(i->getEtiqueta(), 12), Cian, ColorFondo2);
        Pantalla::escribirEn(96, y, " PRIO " + to_string(i->getPrioridad()) + " ", Rosa, ColorFondo2);

        actual = actual->getSiguiente();
        y += 2;
        contador++;
    }
}

void dibujarFormularioIssue() {
    int x = 111;
    int y = 12;

    Pantalla::dibujarMatriz(Vistas::panelFormularioPR, x, y);
    Pantalla::escribirEn(x + 3, y + 2, "TITULO DEL ISSUE:", Amarillo, ColorFondo2);
    Pantalla::escribirEn(x + 3, y + 5, "DESCRIPCION:", Amarillo, ColorFondo2);
    Pantalla::escribirEn(x + 3, y + 8, "ETIQUETA (Bug / Mejora):", Amarillo, ColorFondo2);
    Pantalla::escribirEn(x + 3, y + 11, "PRIORIDAD (1-Alta, 2-Med, 3-Baja):", Amarillo, ColorFondo2);
    Pantalla::escribirEn(x + 3, y + 18, Pantalla::centrar("GUARDAR ISSUE", 32), ColorFondo1, Rosa);
}

void dibujarDashboardCommits(Repositorio* repo) {
    VistaMenu::dibujarTituloPanel("COMMITS", "Pila LIFO + HashTable O(1): historial de cambios");

    int cantCommits = repo->getCommits()->getLongitud();

    dibujarTarjetaMatriz(45, 5, "TOTAL COMMITS", to_string(cantCommits), Amarillo);
    dibujarTarjetaMatriz(71, 5, "ESTRUCTURA", "Pila + HashTable", Cian);

    Pantalla::dibujarMatriz(Vistas::barraTablaPR, 45, 12);
    Pantalla::escribirEn(47, 13, "HASH", Amarillo, ColorFondo2);
    Pantalla::escribirEn(57, 13, "MENSAJE", Amarillo, ColorFondo2);
    Pantalla::escribirEn(88, 13, "AUTOR", Amarillo, ColorFondo2);
    Pantalla::escribirEn(101, 13, "TAG", Amarillo, ColorFondo2);

    for (int f = 16; f < 36; f++) {
        Pantalla::escribirEn(45, f, string(64, ' '), Blanco, ColorFondo1);
    }

    Pila<Commit*>* pila = repo->getCommits();
    if (pila->estaVacia()) {
        Pantalla::escribirEn(47, 17, "No hay commits en el repositorio.", Lila, ColorFondo1);
        return;
    }

    Pila<Commit*> aux;
    int y = 16;
    int contador = 0;

    while (!pila->estaVacia() && contador < 9) {
        Commit* c = pila->peek();

        Pantalla::escribirEn(47, y, Pantalla::rellenar(c->getHash(), 8), Cian, ColorFondo2);
        Pantalla::escribirEn(57, y, Pantalla::rellenar(c->getMensaje(), 29), Blanco, ColorFondo1);
        Pantalla::escribirEn(88, y, Pantalla::rellenar(c->getUsernameAutor(), 11), Lila, ColorFondo2);

        if (contador == 0) {
            Pantalla::escribirEn(101, y, "[TOP]", ColorFondo1, Amarillo);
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
}

void dibujarAccionesCommits() {
    int x = 111;
    int y = 12;

    Pantalla::dibujarMatriz(Vistas::panelFormularioCorto, x, y);
    Pantalla::escribirEn(x + 3, y + 2, "MENSAJE / BUSQUEDA:", Amarillo, ColorFondo2);
    Pantalla::escribirEn(x + 3, y + 5, "ARCHIVOS MODIFICADOS:", Amarillo, ColorFondo2);
    Pantalla::escribirEn(x + 3, y + 10, Pantalla::centrar("EJECUTAR ACCION", 32), ColorFondo1, Rosa);
}

void dibujarDashboardPR(Repositorio* repo) {
    VistaMenu::dibujarTituloPanel("PULL REQUESTS", "Lista Doble + HeapSort: revision y merge de ramas");

    ListaDoble<PullRequest*>* prs = repo->getPullRequests();
    int total = prs->getTamanio();
    int abiertos = prs->contarSi([](PullRequest* p) { return p->getEstado() == "abierto"; });
    int aprobados = prs->contarSi([](PullRequest* p) { return p->getEstado() == "aprobado"; });
    int fusionados = prs->contarSi([](PullRequest* p) { return p->getEstado() == "fusionado"; });

    dibujarTarjetaMatriz(45, 5, "TOTAL PRs", to_string(total), Blanco);
    dibujarTarjetaMatriz(71, 5, "ABIERTOS", to_string(abiertos), Amarillo);
    dibujarTarjetaMatriz(97, 5, "APROBADOS", to_string(aprobados), Cian);
    dibujarTarjetaMatriz(123, 5, "FUSIONADOS", to_string(fusionados), Verde);

    Pantalla::dibujarMatriz(Vistas::barraTablaPR, 45, 12);
    Pantalla::escribirEn(47, 13, "IDX", Amarillo, ColorFondo2);
    Pantalla::escribirEn(52, 13, "TITULO", Amarillo, ColorFondo2);
    Pantalla::escribirEn(73, 13, "RAMAS", Amarillo, ColorFondo2);
    Pantalla::escribirEn(90, 13, "ESTADO", Amarillo, ColorFondo2);
    Pantalla::escribirEn(102, 13, "PRIO", Amarillo, ColorFondo2);

    for (int f = 16; f < 36; f++) {
        Pantalla::escribirEn(45, f, string(64, ' '), Blanco, ColorFondo1);
    }

    if (prs->estaVacia()) {
        Pantalla::escribirEn(47, 17, "No hay Pull Requests registrados.", Lila, ColorFondo1);
        return;
    }

    NodoDoble<PullRequest*>* actual = prs->getCabeza();
    int y = 16;
    int idx = 0;

    while (actual != nullptr && idx < 9) {
        PullRequest* pr = actual->getDato();
        string ramas = pr->getRamaOrigen() + "->" + pr->getRamaDestino();

        Color colorEstado = Amarillo;
        if (pr->getEstado() == "aprobado") colorEstado = Cian;
        else if (pr->getEstado() == "fusionado") colorEstado = Verde;
        else if (pr->getEstado() == "rechazado") colorEstado = Rosa;

        Pantalla::escribirEn(47, y, "[" + to_string(idx) + "]", Cian, ColorFondo1);
        Pantalla::escribirEn(52, y, Pantalla::rellenar(pr->getTitulo(), 19), Blanco, ColorFondo1);
        Pantalla::escribirEn(73, y, Pantalla::rellenar(ramas, 15), Lila, ColorFondo1);
        Pantalla::escribirEn(90, y, Pantalla::centrar(pr->getEstado(), 10), colorEstado, ColorFondo2);
        Pantalla::escribirEn(102, y, " P" + to_string(pr->getPrioridad()) + " ", Blanco, ColorFondo3);

        actual = actual->getSiguiente();
        y += 2;
        idx++;
    }
}

void dibujarFormularioPR() {
    int x = 111;
    int y = 12;

    Pantalla::dibujarMatriz(Vistas::panelFormularioPR, x, y);
    Pantalla::escribirEn(x + 3, y + 2, "TITULO DEL PR:", Amarillo, ColorFondo2);
    Pantalla::escribirEn(x + 3, y + 5, "RAMA ORIGEN:", Amarillo, ColorFondo2);
    Pantalla::escribirEn(x + 3, y + 8, "RAMA DESTINO:", Amarillo, ColorFondo2);
    Pantalla::escribirEn(x + 3, y + 11, "REVISOR (USERNAME):", Amarillo, ColorFondo2);
    Pantalla::escribirEn(x + 3, y + 14, "PRIORIDAD (1-Baja, 2-Med, 3-Alta):", Amarillo, ColorFondo2);
    Pantalla::escribirEn(x + 3, y + 18, Pantalla::centrar("CREAR PULL REQUEST", 32), ColorFondo1, Rosa);
}

void dibujarDashboardNotificaciones(Repositorio* repo) {
    VistaMenu::dibujarTituloPanel("NOTIFICACIONES", "Cola FIFO: la primera en llegar es la primera en salir");

    Cola<Notificacion*>* noti = repo->getNotificaciones();
    int total = noti->getTamanio();
    int noLeidas = noti->contarSi([](Notificacion* n) { return !n->estaLeido(); });
    int leidas = noti->contarSi([](Notificacion* n) { return n->estaLeido(); });

    dibujarTarjetaMatriz(45, 5, "TOTAL", to_string(total), Blanco);
    dibujarTarjetaMatriz(71, 5, "PENDIENTES", to_string(noLeidas), Amarillo);
    dibujarTarjetaMatriz(97, 5, "LEIDAS", to_string(leidas), Verde);

    Pantalla::dibujarMatriz(Vistas::barraTablaPR, 45, 12);
    Pantalla::escribirEn(47, 13, "ID", Amarillo, ColorFondo2);
    Pantalla::escribirEn(52, 13, "TIPO", Amarillo, ColorFondo2);
    Pantalla::escribirEn(64, 13, "MENSAJE", Amarillo, ColorFondo2);
    Pantalla::escribirEn(90, 13, "ESTADO", Amarillo, ColorFondo2);
    Pantalla::escribirEn(99, 13, "FECHA", Amarillo, ColorFondo2);

    for (int f = 16; f < 36; f++) {
        Pantalla::escribirEn(45, f, string(64, ' '), Blanco, ColorFondo1);
    }

    if (noti->estaVacia()) {
        Pantalla::escribirEn(47, 17, "No hay notificaciones en la cola.", Lila, ColorFondo1);
        return;
    }

    int iter = noti->getTamanio();
    int y = 16;
    for (int i = 0; i < iter; i++) {
        Notificacion* n = noti->desencolar();
        if (i < 9) {
            Color colorEst = n->estaLeido() ? Verde : Amarillo;
            string estTxt = n->estaLeido() ? "LEIDA" : "NUEVA";

            Pantalla::escribirEn(47, y, "#" + to_string(n->getIdEntidad()), Cian, ColorFondo1);
            Pantalla::escribirEn(52, y, Pantalla::rellenar(n->getTipo(), 10), Lila, ColorFondo1);
            Pantalla::escribirEn(64, y, Pantalla::rellenar(n->getMensaje(), 24), Blanco, ColorFondo1);
            Pantalla::escribirEn(90, y, Pantalla::centrar(estTxt, 7), colorEst, ColorFondo2);
            Pantalla::escribirEn(99, y, Pantalla::rellenar(n->getFecha(), 10), Blanco, ColorFondo1);
            y += 2;
        }
        noti->enqueue(n);
    }
}

void dibujarFormularioNotificacion() {
    int x = 111;
    int y = 12;

    Pantalla::dibujarMatriz(Vistas::panelFormularioCorto, x, y);
    Pantalla::escribirEn(x + 3, y + 2, "MENSAJE DE NOTIFICACION:", Amarillo, ColorFondo2);
    Pantalla::escribirEn(x + 3, y + 5, "TIPO (PR / Issue / Info):", Amarillo, ColorFondo2);
    Pantalla::escribirEn(x + 3, y + 10, Pantalla::centrar("ENCOLAR NOTIFICACION", 32), ColorFondo1, Rosa);
}

void dibujarDashboardRamas(Repositorio* repo) {
    VistaMenu::dibujarTituloPanel("RAMAS", "Lista Circular: navegacion ciclica y subramas recursivas");

    ListaCircular<Rama*>* ramas = repo->getRamas();
    int total = ramas->getTamanio();

    dibujarTarjetaMatriz(45, 5, "TOTAL RAMAS", to_string(total), Cian);
    dibujarTarjetaMatriz(71, 5, "ESTRUCTURA", "Lista Circular", Amarillo);

    Pantalla::dibujarMatriz(Vistas::barraTablaPR, 45, 12);
    Pantalla::escribirEn(47, 13, "ID", Amarillo, ColorFondo2);
    Pantalla::escribirEn(53, 13, "NOMBRE DE RAMA", Amarillo, ColorFondo2);
    Pantalla::escribirEn(82, 13, "FECHA", Amarillo, ColorFondo2);
    Pantalla::escribirEn(97, 13, "SUBRAMAS", Amarillo, ColorFondo2);

    for (int f = 16; f < 36; f++) {
        Pantalla::escribirEn(45, f, string(64, ' '), Blanco, ColorFondo1);
    }

    if (ramas->estaVacia()) {
        Pantalla::escribirEn(47, 17, "No hay ramas registradas.", Lila, ColorFondo1);
        return;
    }

    int y = 16;
    int idx = 0;
    ramas->contarSi([&y, &idx](Rama* r) {
        if (idx < 9) {
            Pantalla::escribirEn(47, y, "#" + to_string(r->getIdEntidad()), Cian, ColorFondo1);
            Pantalla::escribirEn(53, y, Pantalla::rellenar(r->getNombre(), 27), Blanco, ColorFondo1);
            Pantalla::escribirEn(82, y, Pantalla::rellenar(r->getFechaCreacion(), 12), Lila, ColorFondo1);
            Pantalla::escribirEn(97, y, Pantalla::centrar(to_string(r->contarSubramas()), 8), Verde, ColorFondo2);
            y += 2;
            idx++;
        }
        return false;
        });
}

void dibujarFormularioRama() {
    int x = 111;
    int y = 12;

    Pantalla::dibujarMatriz(Vistas::panelFormularioCorto, x, y);
    Pantalla::escribirEn(x + 3, y + 2, "NOMBRE DE LA RAMA:", Amarillo, ColorFondo2);
    Pantalla::escribirEn(x + 3, y + 5, "RAMA PADRE (OPCIONAL):", Amarillo, ColorFondo2);
    Pantalla::escribirEn(x + 3, y + 10, Pantalla::centrar("CREAR / BUSCAR RAMA", 32), ColorFondo1, Rosa);
}

void dibujarDashboardGrafo(Repositorio* repo) {
    VistaMenu::dibujarTituloPanel("GRAFO DAG (MERGES)", "Grafo Dirigido Aciclico: historial, BFS, DFS y Merges");

    GrafoDAG<Commit*>* grafo = repo->getGrafoCommits();
    int vertices = grafo->getCantidadVertices();
    int aristas = grafo->getCantidadAristas();
    int merges = (int)grafo->obtenerMerges().size();

    dibujarTarjetaMatriz(45, 5, "VERTICES", to_string(vertices), Blanco);
    dibujarTarjetaMatriz(71, 5, "ARISTAS", to_string(aristas), Cian);
    dibujarTarjetaMatriz(97, 5, "MERGES (>=2)", to_string(merges), Verde);

    Pantalla::dibujarMatriz(Vistas::barraTablaPR, 45, 12);
    Pantalla::escribirEn(47, 13, "HASH", Amarillo, ColorFondo2);
    Pantalla::escribirEn(57, 13, "MENSAJE", Amarillo, ColorFondo2);
    Pantalla::escribirEn(88, 13, "PADRES", Amarillo, ColorFondo2);
    Pantalla::escribirEn(98, 13, "TIPO", Amarillo, ColorFondo2);

    for (int f = 16; f < 36; f++) {
        Pantalla::escribirEn(45, f, string(64, ' '), Blanco, ColorFondo1);
    }

    if (grafo->estaVacio()) {
        Pantalla::escribirEn(47, 17, "No hay commits en el Grafo DAG.", Lila, ColorFondo1);
        return;
    }

    vector<Commit*> orden = grafo->ordenamientoTopologico();
    int y = 16;
    for (int i = 0; i < (int)orden.size() && i < 9; i++) {
        Commit* c = orden[i];
        int padres = grafo->gradoEntrada(c);
        string tipo = padres >= 2 ? "MERGE" : (padres == 0 ? "RAIZ" : "NORMAL");
        Color colorTipo = padres >= 2 ? Verde : (padres == 0 ? Amarillo : Lila);

        Pantalla::escribirEn(47, y, Pantalla::rellenar(c->getHash(), 8), Cian, ColorFondo2);
        Pantalla::escribirEn(57, y, Pantalla::rellenar(c->getMensaje(), 29), Blanco, ColorFondo1);
        Pantalla::escribirEn(88, y, Pantalla::centrar(to_string(padres), 8), Blanco, ColorFondo1);
        Pantalla::escribirEn(98, y, Pantalla::centrar(tipo, 8), colorTipo, ColorFondo2);
        y += 2;
    }
}

void dibujarFormularioGrafo() {
    int x = 111;
    int y = 12;

    Pantalla::dibujarMatriz(Vistas::panelFormularioPR, x, y);
    Pantalla::escribirEn(x + 3, y + 2, "HASH PADRE 1 / ORIGEN:", Amarillo, ColorFondo2);
    Pantalla::escribirEn(x + 3, y + 5, "HASH PADRE 2 / DESTINO:", Amarillo, ColorFondo2);
    Pantalla::escribirEn(x + 3, y + 8, "MENSAJE DEL MERGE:", Amarillo, ColorFondo2);
    Pantalla::escribirEn(x + 3, y + 11, "ARCHIVOS (OPCIONAL):", Amarillo, ColorFondo2);
    Pantalla::escribirEn(x + 3, y + 18, Pantalla::centrar("OPERACION DAG", 32), ColorFondo1, Rosa);
}

void dibujarDashboardArchivos(Repositorio* repo, int paginaActual = 0) {
    VistaMenu::dibujarTituloPanel("ARCHIVOS", "Arbol Binario Balanceado (AVL) - O(log n)");

    Pantalla::dibujarMatriz(Vistas::iconoArbol, 150, 5);

    int cantArchivos = repo->getArbolArchivos()->getCantidadNodos();
    int alturaArbol = repo->getArbolArchivos()->getAltura();

    dibujarTarjetaMatriz(45, 5, "TOTAL ARCHIVOS", to_string(cantArchivos), Cian);
    dibujarTarjetaMatriz(71, 5, "ALTURA DEL ARBOL", to_string(alturaArbol), Amarillo);
    dibujarTarjetaMatriz(97, 5, "BALANCE", "AVL: OK", Verde);

    Pantalla::dibujarMatriz(Vistas::barraTablaPR, 45, 12);
    Pantalla::escribirEn(47, 13, "ARCHIVO", Amarillo, ColorFondo2);
    Pantalla::escribirEn(80, 13, "TAMANIO", Amarillo, ColorFondo2);
    Pantalla::escribirEn(93, 13, "ESTADO", Amarillo, ColorFondo2);

    for (int f = 16; f < 36; f++) {
        Pantalla::escribirEn(45, f, string(64, ' '), Blanco, ColorFondo1);
    }

    if (repo->getArbolArchivos()->estaVacio()) {
        Pantalla::escribirEn(47, 17, "No hay archivos en el repositorio.", Lila, ColorFondo1);
        Pantalla::escribirEn(47, 19, "Presione 'Crear Nuevo Archivo' para empezar.", ColorFondo3, ColorFondo1);
        return;
    }

    Archivo* listaCompleta[500];
    int totalN = repo->getArbolArchivos()->obtenerArchivosInOrden(listaCompleta, 500);

    int archivosPorPagina = 9;
    int totalPaginas = (totalN + archivosPorPagina - 1) / archivosPorPagina;

    if (paginaActual >= totalPaginas) paginaActual = totalPaginas - 1;
    if (paginaActual < 0) paginaActual = 0;

    int inicio = paginaActual * archivosPorPagina;
    int fin = min(inicio + archivosPorPagina, totalN);

    int yRow = 16;
    for (int i = inicio; i < fin; i++) {
        Color fondoFila = ((i - inicio) % 2 == 0) ? ColorFondo1 : ColorFondo2;

        Pantalla::escribirEn(47, yRow, Pantalla::rellenar(listaCompleta[i]->getNombre(), 30), Blanco, fondoFila);

        string tamanioStr = to_string(listaCompleta[i]->getTamanio()) + " bytes";
        Pantalla::escribirEn(80, yRow, Pantalla::rellenar(tamanioStr, 10), Cian, fondoFila);
        Pantalla::escribirEn(93, yRow, Pantalla::centrar("OK", 8), Verde, fondoFila);

        yRow += 2;
    }

    string textoPag = "Pagina " + to_string(paginaActual + 1) + " de " + to_string(totalPaginas);
    Pantalla::escribirEn(45, 36, Pantalla::centrar(textoPag, 64), Amarillo, ColorFondo1);

    if (totalPaginas > 1) {
        Pantalla::escribirEn(45, 37, Pantalla::centrar("Usa las flechas ARRIBA/ABAJO para navegar", 64), Lila, ColorFondo1);
    }
}

void dibujarFormularioArchivo() {
    int x = 111;
    int y = 12;

    Pantalla::dibujarMatriz(Vistas::panelFormularioCorto, x, y);
    Pantalla::escribirEn(x + 3, y + 2, "NOMBRE DEL ARCHIVO:", Amarillo, ColorFondo2);
    Pantalla::escribirEn(x + 3, y + 5, "CONTENIDO (opcional):", Amarillo, ColorFondo2);
    Pantalla::escribirEn(x + 3, y + 10, Pantalla::centrar("CREAR ARCHIVO (AVL)", 32), ColorFondo1, Rosa);
}

void dibujarPanelIntegrantes() {
    Pantalla::escribirEn(45, 3, "NUESTRO EQUIPO - Grupo 3", Amarillo, ColorFondo1);
    Pantalla::escribirEn(45, 4, "Curso: Estructura de Datos Avanzados", Lila, ColorFondo1);

    Pantalla::escribirEn(45, 6, string(110, '-'), ColorFondo3, ColorFondo1);

    Pantalla::dibujarMatriz(Vistas::rostroLeyla, 45, 8);
    Pantalla::escribirEn(65, 10, "Leyla Diaz", Blanco, ColorFondo1);
    Pantalla::escribirEn(65, 11, "Codigo : U202521310", Lila, ColorFondo1);

    Pantalla::dibujarMatriz(Vistas::rostroValeria, 110, 8);
    Pantalla::escribirEn(130, 10, "Valeria Villa", Blanco, ColorFondo1);
    Pantalla::escribirEn(130, 11, "Codigo: U20241J331", Lila, ColorFondo1);

    Pantalla::dibujarMatriz(Vistas::rostroMichael, 45, 30);
    Pantalla::escribirEn(65, 32, "Michael Ustua", Blanco, ColorFondo1);
    Pantalla::escribirEn(65, 33, "Codigo: U202524877 ", Lila, ColorFondo1);
}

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
    void menuGrafo();
    void menuArchivos();

    PullRequest* obtenerPRPorIndice(int indice);

public:
    GestorRepositorio() {
        Usuario* admin = new Usuario(1, "29/09/2026", "admin_root", "admin@gmail.com", "Administrador Principal", "29/09/2026");
        repo = new Repositorio(100, "29/09/2026", 1, "Proyecto_EDA", "Repositorio Central", true, admin);
        GestorArchivos::cargarDatos(repo);

        ConsoleHelpers::habilitarANSI();
        ConsoleHelpers::fillBackgroundRGB(ColorFondo1);
    }

    ~GestorRepositorio() {
        delete repo;
    }

    void mostrarMenuGeneral();
    void ejecutar();
};

void GestorRepositorio::ejecutar() {
    bool salir = false;

    while (!salir) {
        cin.clear();

        usuarioActual = VistaLogin::pedirCredenciales(usuarios);
        if (usuarioActual == nullptr) break;

        ConsoleHelpers::restaurarConsolaClasica();
        cerrarSesion = false;

        int accion = -1;
        do {
            accion = VistaMenu::ejecutarSubMenu(
                usuarioActual->getUsername(),
                usuarioActual->getRol(),
                {
                    { "Issues",              1 },
                    { "Commits",             2 },
                    { "Pull Requests",       3 },
                    { "Notificaciones",      4 },
                    { "Ramas",               5 },
                    { "Archivos (AVL)",      10 },
                    { "Guardar Datos",       6 },
                    { "Generar Dataset",     7, usuarioActual->getRol() == "Administrador" },
                    { "Cerrar Sesion",       8 },
                    { "Integrantes",         9 },
                    { "Salir del sistema",   0 }
                },
                [this]() {
                    dibujarPanelIntegrantes();
                }
            );

            Pantalla::escribirEn(45, 38, string(90, ' '), Blanco, ColorFondo1);

            if (accion == -1) accion = 8;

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
            case 9:
                _getch();
                break;
            case 10: menuArchivos(); break;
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
            [this]() {
                dibujarDashboardIssues(this->repo);
                dibujarFormularioIssue();
            }
        );

        Pantalla::escribirEn(45, 38, string(90, ' '), Blanco, ColorFondo1);

        switch (accion) {
        case 1:
            break;

        case 2: {
            int x = 114;
            int y = 12;

            string titulo = leerTextoEn(x, y + 3, "Ingrese titulo", 30);
            if (titulo.empty()) break;

            string desc = leerTextoEn(x, y + 6, "Ingrese descripcion", 30);
            string etiqueta = leerTextoEn(x, y + 9, "Bug", 30);
            string prioridadStr = leerTextoEn(x, y + 12, "1", 2);

            int prioridad = 1;
            try { prioridad = stoi(prioridadStr); }
            catch (...) {}

            int nuevoId = repo->getIssues()->getTamanio() + 1;
            Issue* nuevoIssue = new Issue(nuevoId, "29/09/2026", titulo, desc, etiqueta, prioridad);
            repo->agregarIssue(nuevoIssue);

            Pantalla::escribirEn(45, 38, ">>> Issue #" + to_string(nuevoId) + " creado exitosamente.", Verde, ColorFondo1);
            _getch();
            break;
        }
        case 3: {
            repo->ordenarIssuesPorPrioridad();
            dibujarDashboardIssues(repo);
            Pantalla::escribirEn(45, 38, ">>> Issues ordenados por prioridad (QuickSort).", Amarillo, ColorFondo1);
            _getch();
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
                { "Hacer Commit (Push)", 1 },
                { "Deshacer Commit",     2 },
                { "Ver Tope (Peek)",     3 },
                { "Invertir Pila",       4 },
                { "Ordenar (MergeSort)", 5 },
                { "Buscar por Hash",     6 },
                { "Filtrar Palabra",     7 },
                { "Filtrar Autor",       8 },
                { "Volver al Menu",      0 }
            },
            [this]() {
                dibujarDashboardCommits(this->repo);
                dibujarAccionesCommits();
            }
        );

        Pantalla::escribirEn(45, 38, string(90, ' '), Blanco, ColorFondo1);

        switch (accion) {
        case 1: {
            int x = 114;
            int y = 12;

            string msg = leerTextoEn(x, y + 3, "feat: cambio...", 30);
            if (msg.empty()) break;

            string arch = leerTextoEn(x, y + 6, "main.cpp", 30);

            Usuario* autorCommit = new Usuario(1, "04/10/2026", usuarioActual->getUsername(), "mail@mail.com", usuarioActual->getNombre(), "04/10/2026");
            Commit* c = new Commit(1, "04/10/2026", "", msg, autorCommit, nullptr, arch);
            repo->agregarCommit(c);

            Pantalla::escribirEn(45, 38, ">>> Commit guardado: " + c->getHash(), Verde, ColorFondo1);
            _getch();
            break;
        }
        case 2: {
            if (repo->getCommits()->estaVacia()) {
                Pantalla::escribirEn(45, 38, "[!] La pila esta vacia.", Rosa, ColorFondo1);
            }
            else {
                Commit* c = repo->getCommits()->peek();
                repo->getCommits()->pop();
                Pantalla::escribirEn(45, 38, ">>> Commit deshecho: " + c->getMensaje(), Amarillo, ColorFondo1);
            }
            _getch();
            break;
        }
        case 3: {
            if (!repo->getCommits()->estaVacia()) {
                Commit* c = repo->getCommits()->peek();
                Pantalla::escribirEn(45, 38, ">>> TOPE: " + c->getHash() + " - " + c->getMensaje(), Cian, ColorFondo1);
            }
            else {
                Pantalla::escribirEn(45, 38, "[!] La pila esta vacia.", Rosa, ColorFondo1);
            }
            _getch();
            break;
        }
        case 4: {
            repo->getCommits()->invertir();
            Pantalla::escribirEn(45, 38, ">>> Pila invertida correctamente.", Verde, ColorFondo1);
            _getch();
            break;
        }
        case 5: {
            repo->ordenarCommitsPorMensaje();
            Pantalla::escribirEn(45, 38, ">>> Commits ordenados por mensaje (MergeSort).", Verde, ColorFondo1);
            _getch();
            break;
        }
        case 6: {
            int x = 114;
            int y = 12;
            string hash = leerTextoEn(x, y + 3, "Hash a buscar...", 30);
            if (hash.empty()) break;

            Commit* c = repo->buscarCommitPorHash(hash);
            if (c != nullptr) {
                Pantalla::escribirEn(45, 38, ">>> [OK] Encontrado: " + c->getMensaje(), Verde, ColorFondo1);
            }
            else {
                Pantalla::escribirEn(45, 38, "[!] No existe el hash: " + hash, Rosa, ColorFondo1);
            }
            _getch();
            break;
        }
        case 7: {
            int x = 114;
            int y = 12;
            string palabra = leerTextoEn(x, y + 3, "Palabra en mensaje...", 30);
            if (palabra.empty()) break;

            for (int f = 16; f < 36; f++) Pantalla::escribirEn(45, f, string(64, ' '), Blanco, ColorFondo1);

            int yRow = 16;
            int contador = 0;
            Pila<Commit*>* pila = repo->getCommits();
            Pila<Commit*> aux;

            while (!pila->estaVacia()) {
                Commit* c = pila->peek();
                if (c->getMensaje().find(palabra) != string::npos && contador < 9) {
                    Pantalla::escribirEn(47, yRow, Pantalla::rellenar(c->getHash(), 8), Cian, ColorFondo2);
                    Pantalla::escribirEn(57, yRow, Pantalla::rellenar(c->getMensaje(), 29), Blanco, ColorFondo1);
                    Pantalla::escribirEn(88, yRow, Pantalla::rellenar(c->getUsernameAutor(), 11), Lila, ColorFondo2);
                    yRow += 2;
                    contador++;
                }
                aux.push(c);
                pila->pop();
            }

            while (!aux.estaVacia()) {
                pila->push(aux.peek());
                aux.pop();
            }

            Pantalla::escribirEn(45, 38, ">>> " + to_string(contador) + " commits encontrados con '" + palabra + "'.", Verde, ColorFondo1);
            _getch();
            break;
        }
        case 8: {
            int x = 114;
            int y = 12;
            string autor = leerTextoEn(x, y + 3, "Username del autor...", 30);
            if (autor.empty()) break;

            for (int f = 16; f < 36; f++) Pantalla::escribirEn(45, f, string(64, ' '), Blanco, ColorFondo1);

            int yRow = 16;
            int contador = 0;
            Pila<Commit*>* pila = repo->getCommits();
            Pila<Commit*> aux;

            while (!pila->estaVacia()) {
                Commit* c = pila->peek();
                if (c->getUsernameAutor() == autor && contador < 9) {
                    Pantalla::escribirEn(47, yRow, Pantalla::rellenar(c->getHash(), 8), Cian, ColorFondo2);
                    Pantalla::escribirEn(57, yRow, Pantalla::rellenar(c->getMensaje(), 29), Blanco, ColorFondo1);
                    Pantalla::escribirEn(88, yRow, Pantalla::rellenar(c->getUsernameAutor(), 11), Lila, ColorFondo2);
                    yRow += 2;
                    contador++;
                }
                aux.push(c);
                pila->pop();
            }

            while (!aux.estaVacia()) {
                pila->push(aux.peek());
                aux.pop();
            }

            Pantalla::escribirEn(45, 38, ">>> " + to_string(contador) + " commits de '" + autor + "'.", Verde, ColorFondo1);
            _getch();
            break;
        }
        }
    } while (accion != 0);
}

void GestorRepositorio::menuPullRequests() {
    int accion = -1;
    do {
        accion = VistaMenu::ejecutarSubMenu(
            usuarioActual->getUsername(),
            usuarioActual->getRol(),
            {
                { "Ver Pull Requests",    1 },
                { "Crear Pull Request",   2 },
                { "Ordenar (HeapSort)",   3 },
                { "Aprobar PR",           4 },
                { "Rechazar PR",          5 },
                { "Mergear PR",           6 },
                { "Volver al Menu",       0 }
            },
            [this]() {
                dibujarDashboardPR(this->repo);
                dibujarFormularioPR();
            }
        );

        Pantalla::escribirEn(45, 38, string(90, ' '), Blanco, ColorFondo1);

        switch (accion) {
        case 1:
            break;

        case 2: {
            int x = 114;
            int y = 12;

            string titulo = leerTextoEn(x, y + 3, "feat: nuevo modulo...", 30);
            if (titulo.empty()) break;

            string ramaOrigen = leerTextoEn(x, y + 6, "feature/login", 30);
            string ramaDestino = leerTextoEn(x, y + 9, "develop", 30);
            string usernameRevisor = leerTextoEn(x, y + 12, "valeria", 30);
            string prioStr = leerTextoEn(x, y + 15, "3", 2);

            int prioridad = 1;
            try { prioridad = stoi(prioStr); }
            catch (...) {}

            Usuario autorPR(1, "04/10/2026", usuarioActual->getUsername(), "mail@mail.com", usuarioActual->getNombre(), "04/10/2026");
            Usuario revisorPR(2, "04/10/2026", usernameRevisor, usernameRevisor + "@mail.com", usernameRevisor, "04/10/2026");

            int nuevoId = repo->getPullRequests()->getTamanio() + 1;
            PullRequest* pr = new PullRequest(nuevoId, "04/10/2026", titulo, ramaOrigen,
                ramaDestino, "abierto", prioridad, autorPR, revisorPR);
            repo->agregarPullRequest(pr);

            Pantalla::escribirEn(45, 38, ">>> Pull Request #" + to_string(nuevoId) + " creado correctamente.", Verde, ColorFondo1);
            _getch();
            break;
        }
        case 3: {
            repo->ordenarPullRequestsPorPrioridad();
            dibujarDashboardPR(repo);
            Pantalla::escribirEn(45, 38, ">>> Pull Requests ordenados por prioridad (HeapSort).", Amarillo, ColorFondo1);
            _getch();
            break;
        }
        case 4:
        case 5:
        case 6: {
            if (repo->getPullRequests()->estaVacia()) {
                Pantalla::escribirEn(45, 38, "[!] No hay Pull Requests registrados.", Rosa, ColorFondo1);
                _getch();
                break;
            }

            Pantalla::escribirEn(45, 38, "Ingrese el IDX del PR a modificar: ", Amarillo, ColorFondo1);
            string idxStr = leerTextoEn(80, 38, "0", 4);
            if (idxStr.empty()) break;

            int idx = -1;
            try { idx = stoi(idxStr); }
            catch (...) {}

            PullRequest* pr = obtenerPRPorIndice(idx);
            if (pr == nullptr) {
                Pantalla::escribirEn(45, 38, "[!] Indice invalido. Intente nuevamente.          ", Rosa, ColorFondo1);
                _getch();
                break;
            }

            if (accion == 4) {
                pr->aprobar();
                Pantalla::escribirEn(45, 38, ">>> PR [" + to_string(idx) + "] APROBADO correctamente.              ", Cian, ColorFondo1);
            }
            else if (accion == 5) {
                pr->rechazar();
                Pantalla::escribirEn(45, 38, ">>> PR [" + to_string(idx) + "] RECHAZADO.                           ", Rosa, ColorFondo1);
            }
            else if (accion == 6) {
                pr->mergear();
                Pantalla::escribirEn(45, 38, ">>> PR [" + to_string(idx) + "] FUSIONADO (Merged) correctamente.    ", Verde, ColorFondo1);
            }
            _getch();
            break;
        }
        }
    } while (accion != 0);
}

void GestorRepositorio::menuNotificaciones() {
    int accion = -1;
    do {
        accion = VistaMenu::ejecutarSubMenu(
            usuarioActual->getUsername(),
            usuarioActual->getRol(),
            {
                { "Ver Notificaciones",    1 },
                { "Nueva Notificacion",    2 },
                { "Desencolar (Dequeue)",  3 },
                { "Marcar Frente Leida",   4 },
                { "Eliminar Leidas",       5 },
                { "Volver al Menu",        0 }
            },
            [this]() {
                dibujarDashboardNotificaciones(this->repo);
                dibujarFormularioNotificacion();
            }
        );

        Pantalla::escribirEn(45, 38, string(90, ' '), Blanco, ColorFondo1);

        switch (accion) {
        case 1:
            break;

        case 2: {
            int x = 114;
            int y = 12;

            string msg = leerTextoEn(x, y + 3, "Nuevo comentario...", 30);
            if (msg.empty()) break;

            string tipo = leerTextoEn(x, y + 6, "PullRequest", 30);
            if (tipo.empty()) tipo = "Info";

            int nuevoId = repo->getNotificaciones()->getTamanio() + 1;
            Notificacion* n = new Notificacion(nuevoId, "22/11/2026", msg, tipo, false, "22/11/2026");
            repo->agregarNotificacion(n);

            Pantalla::escribirEn(45, 38, ">>> Notificacion #" + to_string(nuevoId) + " encolada correctamente.", Verde, ColorFondo1);
            _getch();
            break;
        }
        case 3: {
            if (repo->getNotificaciones()->estaVacia()) {
                Pantalla::escribirEn(45, 38, "[!] No hay notificaciones pendientes.", Rosa, ColorFondo1);
            }
            else {
                Notificacion* extraida = repo->getNotificaciones()->desencolar();
                Pantalla::escribirEn(45, 38, ">>> Extraida: " + extraida->getMensaje(), Amarillo, ColorFondo1);
                delete extraida;
            }
            _getch();
            break;
        }
        case 4: {
            if (repo->getNotificaciones()->estaVacia()) {
                Pantalla::escribirEn(45, 38, "[!] No hay notificaciones.", Rosa, ColorFondo1);
            }
            else {
                Notificacion* n = repo->getNotificaciones()->frente();
                n->marcarLeido();
                Pantalla::escribirEn(45, 38, ">>> Notificacion #" + to_string(n->getIdEntidad()) + " marcada como leida.", Cian, ColorFondo1);
            }
            _getch();
            break;
        }
        case 5: {
            if (repo->getNotificaciones()->estaVacia()) {
                Pantalla::escribirEn(45, 38, "[!] La cola esta vacia.", Rosa, ColorFondo1);
            }
            else {
                repo->getNotificaciones()->eliminarSi([](Notificacion* n) {
                    return n->estaLeido();
                    });
                Pantalla::escribirEn(45, 38, ">>> Notificaciones leidas eliminadas de la cola.", Verde, ColorFondo1);
            }
            _getch();
            break;
        }
        }
    } while (accion != 0);
}

void GestorRepositorio::menuRamas() {
    int accion = -1;
    do {
        accion = VistaMenu::ejecutarSubMenu(
            usuarioActual->getUsername(),
            usuarioActual->getRol(),
            {
                { "Ver Ramas",            1 },
                { "Crear Nueva Rama",     2 },
                { "Rotar Lista Circular", 3 },
                { "Contar Subramas",      4 },
                { "Buscar por Nombre",    5 },
                { "Grafo DAG (Merges)",   6 },
                { "Volver al Menu",       0 }
            },
            [this]() {
                dibujarDashboardRamas(this->repo);
                dibujarFormularioRama();
            }
        );

        Pantalla::escribirEn(45, 38, string(90, ' '), Blanco, ColorFondo1);

        switch (accion) {
        case 1:
            break;

        case 2: {
            int x = 114;
            int y = 12;

            string nombreRama = leerTextoEn(x, y + 3, "feature/nueva-rama", 30);
            if (nombreRama.empty()) break;

            string nombrePadre = leerTextoEn(x, y + 6, "(vacio = raiz)", 30);

            int nuevoId = repo->getRamas()->getTamanio() + 1;
            Rama* nuevaRama = new Rama(nuevoId, "22/11/2026", nombreRama);

            if (!nombrePadre.empty()) {
                Rama* padre = repo->getRamas()->buscarSi([&nombrePadre](Rama* r) {
                    return r->getNombre() == nombrePadre;
                    });
                if (padre != nullptr) {
                    padre->agregarSubrama(nuevaRama);
                    Pantalla::escribirEn(45, 38, ">>> Subrama '" + nombreRama + "' agregada a '" + nombrePadre + "'.", Verde, ColorFondo1);
                    _getch();
                    break;
                }
            }

            repo->getRamas()->insertar(nuevaRama);
            Pantalla::escribirEn(45, 38, ">>> Rama '" + nombreRama + "' creada correctamente.", Verde, ColorFondo1);
            _getch();
            break;
        }
        case 3: {
            if (repo->getRamas()->estaVacia()) {
                Pantalla::escribirEn(45, 38, "[!] No hay ramas para rotar.", Rosa, ColorFondo1);
            }
            else {
                repo->getRamas()->rotar();
                Pantalla::escribirEn(45, 38, ">>> Lista circular rotada una posicion.", Cian, ColorFondo1);
            }
            _getch();
            break;
        }
        case 4: {
            int x = 114;
            int y = 12;
            string nombre = leerTextoEn(x, y + 3, "Nombre de rama...", 30);
            if (nombre.empty()) break;

            Rama* encontrada = repo->getRamas()->buscarSi([&nombre](Rama* r) {
                return r->getNombre() == nombre;
                });

            if (encontrada != nullptr) {
                Pantalla::escribirEn(45, 38, ">>> Rama '" + nombre + "' tiene " + to_string(encontrada->contarSubramas()) + " subramas.", Amarillo, ColorFondo1);
            }
            else {
                Pantalla::escribirEn(45, 38, "[!] No se encontro la rama '" + nombre + "'.", Rosa, ColorFondo1);
            }
            _getch();
            break;
        }
        case 5: {
            int x = 114;
            int y = 12;
            string nombre = leerTextoEn(x, y + 3, "Nombre a buscar...", 30);
            if (nombre.empty()) break;

            Rama* encontrada = repo->getRamas()->buscarSi([&nombre](Rama* r) {
                return r->getNombre() == nombre;
                });

            if (encontrada != nullptr) {
                Pantalla::escribirEn(45, 38, ">>> " + encontrada->toString(), Verde, ColorFondo1);
            }
            else {
                Pantalla::escribirEn(45, 38, "[!] No se encontro la rama '" + nombre + "'.", Rosa, ColorFondo1);
            }
            _getch();
            break;
        }
        case 6:
            menuGrafo();
            break;
        }
    } while (accion != 0);
}

void GestorRepositorio::menuGrafo() {
    int accion = -1;
    do {
        accion = VistaMenu::ejecutarSubMenu(
            usuarioActual->getUsername(),
            usuarioActual->getRol(),
            {
                { "Orden Topologico",    1 },
                { "Crear Merge (2->1)",  2 },
                { "Conectar Commits",    3 },
                { "Recorrido BFS",       4 },
                { "Recorrido DFS",       5 },
                { "Ver Solo Merges",     6 },
                { "Volver a Ramas",      0 }
            },
            [this]() {
                dibujarDashboardGrafo(this->repo);
                dibujarFormularioGrafo();
            }
        );

        Pantalla::escribirEn(45, 38, string(90, ' '), Blanco, ColorFondo1);

        switch (accion) {
        case 1:
            break;

        case 2: {
            int x = 114;
            int y = 12;

            string hashP1 = leerTextoEn(x, y + 3, "Hash padre 1...", 30);
            if (hashP1.empty()) break;

            string hashP2 = leerTextoEn(x, y + 6, "Hash padre 2...", 30);
            if (hashP2.empty()) break;

            string msg = leerTextoEn(x, y + 9, "merge: rama a main", 30);
            if (msg.empty()) msg = "Merge commit";

            string arch = leerTextoEn(x, y + 12, "main.cpp", 30);

            Usuario* autorMerge = new Usuario(1, "29/11/2026", usuarioActual->getUsername(), "mail@mail.com", usuarioActual->getNombre(), "29/11/2026");
            int nuevoId = repo->getCommits()->getLongitud() + 1;
            Commit* cMerge = new Commit(nuevoId, "29/11/2026", "", msg, autorMerge, nullptr, arch);

            if (repo->registrarMerge(hashP1, hashP2, cMerge)) {
                Pantalla::escribirEn(45, 38, ">>> Merge creado [" + cMerge->getHash() + "] desde " + hashP1 + " y " + hashP2, Verde, ColorFondo1);
            }
            else {
                delete cMerge;
                delete autorMerge;
                Pantalla::escribirEn(45, 38, "[!] Error: hashes invalidos, iguales o generan ciclo.", Rosa, ColorFondo1);
            }
            _getch();
            break;
        }
        case 3: {
            int x = 114;
            int y = 12;

            string hashOrigen = leerTextoEn(x, y + 3, "Hash origen...", 30);
            if (hashOrigen.empty()) break;

            string hashDestino = leerTextoEn(x, y + 6, "Hash destino...", 30);
            if (hashDestino.empty()) break;

            if (repo->conectarCommits(hashOrigen, hashDestino)) {
                Pantalla::escribirEn(45, 38, ">>> Arista creada: " + hashOrigen + " -> " + hashDestino, Verde, ColorFondo1);
            }
            else {
                Pantalla::escribirEn(45, 38, "[!] Bloqueado: no existe el hash o formaria un ciclo (DAG).", Rosa, ColorFondo1);
            }
            _getch();
            break;
        }
        case 4: {
            int x = 114;
            int y = 12;

            string hashInicio = leerTextoEn(x, y + 3, "Hash inicial BFS...", 30);
            if (hashInicio.empty()) break;

            Commit* inicio = repo->buscarCommitPorHash(hashInicio);
            if (inicio == nullptr) {
                Pantalla::escribirEn(45, 38, "[!] No se encontro el hash: " + hashInicio, Rosa, ColorFondo1);
                _getch();
                break;
            }

            for (int f = 16; f < 36; f++) Pantalla::escribirEn(45, f, string(64, ' '), Blanco, ColorFondo1);

            int yRow = 16;
            int cont = 0;
            repo->getGrafoCommits()->recorrerBFS(inicio, [&](Commit* c) {
                if (cont < 9) {
                    Pantalla::escribirEn(47, yRow, Pantalla::rellenar(c->getHash(), 8), Cian, ColorFondo2);
                    Pantalla::escribirEn(57, yRow, Pantalla::rellenar(c->getMensaje(), 29), Blanco, ColorFondo1);
                    Pantalla::escribirEn(88, yRow, Pantalla::centrar("BFS #" + to_string(cont + 1), 8), Amarillo, ColorFondo1);
                    yRow += 2;
                }
                cont++;
                });

            Pantalla::escribirEn(45, 38, ">>> Recorrido BFS completado (" + to_string(cont) + " nodos alcanzados).", Cian, ColorFondo1);
            _getch();
            break;
        }
        case 5: {
            int x = 114;
            int y = 12;

            string hashInicio = leerTextoEn(x, y + 3, "Hash inicial DFS...", 30);
            if (hashInicio.empty()) break;

            Commit* inicio = repo->buscarCommitPorHash(hashInicio);
            if (inicio == nullptr) {
                Pantalla::escribirEn(45, 38, "[!] No se encontro el hash: " + hashInicio, Rosa, ColorFondo1);
                _getch();
                break;
            }

            for (int f = 16; f < 36; f++) Pantalla::escribirEn(45, f, string(64, ' '), Blanco, ColorFondo1);

            int yRow = 16;
            int cont = 0;
            repo->getGrafoCommits()->recorrerDFS(inicio, [&](Commit* c) {
                if (cont < 9) {
                    Pantalla::escribirEn(47, yRow, Pantalla::rellenar(c->getHash(), 8), Cian, ColorFondo2);
                    Pantalla::escribirEn(57, yRow, Pantalla::rellenar(c->getMensaje(), 29), Blanco, ColorFondo1);
                    Pantalla::escribirEn(88, yRow, Pantalla::centrar("DFS #" + to_string(cont + 1), 8), Verde, ColorFondo1);
                    yRow += 2;
                }
                cont++;
                });

            Pantalla::escribirEn(45, 38, ">>> Recorrido DFS completado (" + to_string(cont) + " nodos alcanzados).", Verde, ColorFondo1);
            _getch();
            break;
        }
        case 6: {
            vector<Commit*> merges = repo->getGrafoCommits()->obtenerMerges();
            for (int f = 16; f < 36; f++) Pantalla::escribirEn(45, f, string(64, ' '), Blanco, ColorFondo1);

            if (merges.empty()) {
                Pantalla::escribirEn(47, 17, "No hay commits de Merge registrados.", Lila, ColorFondo1);
            }
            else {
                int yRow = 16;
                for (int i = 0; i < (int)merges.size() && i < 9; i++) {
                    Commit* c = merges[i];
                    int padres = repo->getGrafoCommits()->gradoEntrada(c);
                    Pantalla::escribirEn(47, yRow, Pantalla::rellenar(c->getHash(), 8), Cian, ColorFondo2);
                    Pantalla::escribirEn(57, yRow, Pantalla::rellenar(c->getMensaje(), 29), Blanco, ColorFondo1);
                    Pantalla::escribirEn(88, yRow, Pantalla::centrar(to_string(padres), 8), Blanco, ColorFondo1);
                    Pantalla::escribirEn(98, yRow, Pantalla::centrar("MERGE", 8), Verde, ColorFondo2);
                    yRow += 2;
                }
            }

            Pantalla::escribirEn(45, 38, ">>> Total de commits de Merge detectados: " + to_string(merges.size()), Verde, ColorFondo1);
            _getch();
            break;
        }
        }
    } while (accion != 0);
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

void GestorRepositorio::menuArchivos() {
    int accion = -1;
    do {
        accion = VistaMenu::ejecutarSubMenu(
            usuarioActual->getUsername(),
            usuarioActual->getRol(),
            {
                { "Listar Archivos (InOrden)", 1 },
                { "Crear Nuevo Archivo",       2 },
                { "Buscar Archivo",            3 },
                { "Eliminar Archivo",          4 },
                { "Ver Estructura del Arbol",  5 },
                { "Contar Archivos por Extension", 6 },
                { "Buscar por Contenido",          7 },
                { "Volver al Menu",            0 }
            },
            [this]() {
                dibujarDashboardArchivos(this->repo);
                dibujarFormularioArchivo();
            }
        );

        Pantalla::escribirEn(45, 38, string(90, ' '), Blanco, ColorFondo1);

        switch (accion) {
        case 1: {
            int pagina = 0;
            bool salirLista = false;

            while (!salirLista) {
                dibujarDashboardArchivos(this->repo, pagina);
                dibujarFormularioArchivo();

                int tecla = _getch();

                if (tecla == 0 || tecla == 224) {
                    tecla = _getch();
                    if (tecla == 72) {
                        if (pagina > 0) pagina--;
                    }
                    else if (tecla == 80) {
                        pagina++;
                    }
                }
                else {
                    salirLista = true;
                }
            }

            Pantalla::escribirEn(45, 36, string(64, ' '), Blanco, ColorFondo1);
            Pantalla::escribirEn(45, 37, string(64, ' '), Blanco, ColorFondo1);
            dibujarDashboardArchivos(this->repo, 0);
            break;
        }
        case 2: {
            int x = 114;
            int y = 12;

            string nombre = leerTextoEn(x, y + 3, "main.cpp", 30);
            if (nombre.empty()) break;

            string contenido = leerTextoEn(x, y + 6, "// codigo...", 30);

            Archivo* a = new Archivo(nombre, contenido);
            if (repo->agregarArchivo(a)) {
                Pantalla::escribirEn(45, 38,
                    ">>> Archivo '" + nombre + "' insertado en el AVL.",
                    Verde, ColorFondo1);
            }
            else {
                delete a;
                Pantalla::escribirEn(45, 38,
                    "[!] Ya existe un archivo con ese nombre.",
                    Rosa, ColorFondo1);
            }
            _getch();
            break;
        }
        case 3: {
            int x = 114;
            int y = 12;
            string nombre = leerTextoEn(x, y + 3, "Nombre a buscar...", 30);
            if (nombre.empty()) break;

            Archivo* a = repo->buscarArchivo(nombre);
            if (a != nullptr) {
                Pantalla::escribirEn(45, 38,
                    ">>> [OK] Encontrado: " + a->toString(),
                    Verde, ColorFondo1);
            }
            else {
                Pantalla::escribirEn(45, 38,
                    "[!] No se encontro '" + nombre + "'.",
                    Rosa, ColorFondo1);
            }
            _getch();
            break;
        }
        case 4: {
            int x = 114;
            int y = 12;
            string nombre = leerTextoEn(x, y + 3, "Nombre a eliminar...", 30);
            if (nombre.empty()) break;

            if (repo->eliminarArchivo(nombre)) {
                Pantalla::escribirEn(45, 38,
                    ">>> Archivo '" + nombre + "' eliminado y AVL re-balanceado.",
                    Verde, ColorFondo1);
            }
            else {
                Pantalla::escribirEn(45, 38,
                    "[!] No se encontro '" + nombre + "'.",
                    Rosa, ColorFondo1);
            }
            _getch();
            break;
        }
        case 5: {
            for (int f = 12; f < 36; f++) {
                Pantalla::escribirEn(45, f, string(110, ' '), Blanco, ColorFondo1);
            }

            Pantalla::escribirEn(45, 12, "ESTRUCTURA VISUAL DEL ARBOL AVL:", Amarillo, ColorFondo1);
            Pantalla::escribirEn(45, 13, "Presiona cualquier tecla para volver...", Lila, ColorFondo1);

            if (repo->getArbolArchivos()->estaVacio()) {
                Pantalla::escribirEn(45, 16, "[!] El arbol esta vacio.", Rosa, ColorFondo1);
            }
            else {
                repo->getArbolArchivos()->dibujarArbolEnPantalla(110, 18, 70);
            }

            _getch();

            dibujarDashboardArchivos(this->repo);
            dibujarFormularioArchivo();
            break;
        }
        case 6: {
            string ext = leerTextoEn(114, 15, ".cpp", 10);
            if (!ext.empty()) {
                int cant = repo->getArbolArchivos()->contarArchivosPorExtension(ext);
                Pantalla::escribirEn(45, 38, ">>> Hay " + to_string(cant) + " archivos con extension " + ext, Verde, ColorFondo1);
            }
            _getch();
            break;
        }
        case 7: {
            string palabra = leerTextoEn(114, 15, "main", 30);
            if (!palabra.empty()) {
                Archivo* resultados[50];
                int n = repo->getArbolArchivos()->buscarArchivosConPalabra(palabra, resultados);
                Pantalla::escribirEn(45, 38, ">>> " + to_string(n) + " archivos contienen '" + palabra + "'", Verde, ColorFondo1);
            }
            _getch();
            break;
        }
        }
    } while (accion != 0);
}

void GestorRepositorio::mostrarMenuGeneral() {}
bool GestorRepositorio::tieneRol(const string& rol1, const string& rol2) { return true; }
void GestorRepositorio::accesoDenegado() {}