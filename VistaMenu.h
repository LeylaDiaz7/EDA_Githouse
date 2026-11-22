#pragma once
#include <functional>
#include <iostream>
#include <vector>
#include <string>
#include <conio.h>
#include "ConsoleHelpers.h"
#include "Colores.h"
#include "Pantalla.h"
#include "Vistas.h"

using namespace std;
using namespace Colores;
using namespace ConsoleHelpers;

namespace VistaMenu {

    // --- Coordenadas del Sidebar ---
    const int PANEL_X = 2;
    const int PANEL_Y = 0;
    const int PANEL_ANCHO = 37;
    const int PANEL_FILAS = 50;

    // --- Configuración de los bloques ---
    const int PRIMERA_OPCION_Y = 8;
    const int ALTO_OPCION = 4;
    const int MARGEN_TEXTO_X = 6;

    // Coordenadas de la zona de contenido (a la derecha del sidebar)
    const int CONTENIDO_X = 45;
    const int CONTENIDO_Y = 2;

    struct Opcion {
        string texto;
        int    accion;
        bool   habilitada = true;
    };

    inline void dibujarFondoMenu() {
        ConsoleHelpers::habilitarANSI();
        ConsoleHelpers::fillBackgroundRGB(ColorFondo1);
        Pantalla::dibujarMatriz(Vistas::fondoMenuLateral, PANEL_X, PANEL_Y);
    }

    inline void dibujarOpcion(int indice, const Opcion& op, bool activa) {
        int filaLocal = PRIMERA_OPCION_Y + (indice * ALTO_OPCION);
        int yAbs = PANEL_Y + filaLocal + 1;
        int xAbs = PANEL_X + MARGEN_TEXTO_X;
        int anchoTexto = PANEL_ANCHO - (MARGEN_TEXTO_X * 2);

        Color letra = activa ? Blanco : Lila;
        if (!op.habilitada) letra = ColorFondo3;

        Color fondo = ColorFondo2;

        string prefijo = activa ? " >> " : "  ";
        string textoFinal = prefijo + op.texto;

        if (textoFinal.length() > anchoTexto) {
            textoFinal = textoFinal.substr(0, anchoTexto);
        }

        Pantalla::escribirEn(xAbs, yAbs, Pantalla::rellenar(textoFinal, anchoTexto), letra, fondo);

        if (activa) {
            Pantalla::escribirEn(PANEL_X + 3, yAbs,
                string(PANEL_ANCHO - 6, ' '), Blanco, ColorFondo2);
            Pantalla::escribirEn(xAbs, yAbs,
                Pantalla::rellenar(textoFinal, anchoTexto), Blanco, ColorFondo2);
        }
    }

    inline void redibujarOpciones(const vector<Opcion>& opciones, int seleccion) {
        for (int i = 0; i < (int)opciones.size(); i++) {
            dibujarOpcion(i, opciones[i], i == seleccion);
        }
    }

    inline void dibujarCabecera(const string& username, const string& rol) {
        int xAbs = PANEL_X + MARGEN_TEXTO_X;
        int ancho = PANEL_ANCHO - (MARGEN_TEXTO_X * 2);

        Pantalla::escribirEn(xAbs, PANEL_Y + 2, Pantalla::centrar("GITHOUSE", ancho), Cian, ColorFondo3);
        Pantalla::escribirEn(xAbs, PANEL_Y + 4, Pantalla::centrar(username + " [" + rol + "]", ancho), Blanco, ColorFondo3);
    }

    inline int navegar(int seleccion, int total, bool& salir) {
        salir = false;
        int tecla = _getch();
        if (tecla == 0 || tecla == 224) {
            int t2 = _getch();
            if (t2 == 72) return (seleccion - 1 + total) % total;
            if (t2 == 80) return (seleccion + 1) % total;
        }
        if (tecla == 13) return seleccion + 1000;
        if (tecla == 27) { salir = true; return -2; }
        return -1;
    }

    inline int ejecutarMenu(const string& username, const string& rol, vector<Opcion> opciones) {
        dibujarFondoMenu();
        dibujarCabecera(username, rol);
        redibujarOpciones(opciones, 0);

        int sel = 0;
        while (true) {
            bool salir = false;
            int r = navegar(sel, (int)opciones.size(), salir);
            if (salir) return -1;

            if (r >= 1000) {
                int idx = r - 1000;
                if (opciones[idx].habilitada) return opciones[idx].accion;
                continue;
            }

            if (r >= 0 && r != sel) {
                int anterior = sel;
                sel = r;
                dibujarOpcion(anterior, opciones[anterior], false);
                dibujarOpcion(sel, opciones[sel], true);
            }
        }
    }

    inline int ejecutarSubMenu(const string& username, const string& rol, vector<Opcion> opciones,
        std::function<void()> dibujarContenidoDerecha) {
        dibujarFondoMenu();
        dibujarCabecera(username, rol);
        redibujarOpciones(opciones, 0);

        dibujarContenidoDerecha();

        int sel = 0;
        while (true) {
            bool salir = false;
            int r = navegar(sel, (int)opciones.size(), salir);
            if (salir) return -1;

            if (r >= 1000) {
                int idx = r - 1000;
                if (opciones[idx].habilitada) return opciones[idx].accion;
                continue;
            }

            if (r >= 0 && r != sel) {
                int anterior = sel;
                sel = r;
                dibujarOpcion(anterior, opciones[anterior], false);
                dibujarOpcion(sel, opciones[sel], true);
            }
        }
    }


    inline void dibujarTituloPanel(const string& titulo, const string& subtitulo) {
        Pantalla::escribirEn(CONTENIDO_X, CONTENIDO_Y, titulo, Cian, ColorFondo1);
        Pantalla::escribirEn(CONTENIDO_X, CONTENIDO_Y + 2, subtitulo, Lila, ColorFondo1);
    }

    inline void dibujarTarjeta(int x, int y, const string& titulo, const string& cantidad, const string& tipoEstructura) {
        int ancho = 25;

        Pantalla::escribirEn(x, y, string(ancho, '_'), ColorFondo3, ColorFondo1);

        Pantalla::escribirEn(x + 1, y + 1, titulo, Blanco, ColorFondo1);
        Pantalla::escribirEn(x + 1, y + 2, cantidad, Amarillo, ColorFondo1);
        Pantalla::escribirEn(x + 1, y + 3, tipoEstructura, Cian, ColorFondo1);
    }
}