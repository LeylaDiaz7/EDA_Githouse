#pragma once
#include <iostream>
#include <string>
#include <conio.h>
#include "ConsoleHelpers.h"
#include "Colores.h"
#include "Vistas.h"
#include "Pantalla.h"
#include "GestorUsuarios.h"

using namespace std;
using namespace Pantalla;
using namespace Colores;

namespace VistaLogin {

    const int POS_INICIAL_X = 10;
    const int POS_FINAL_Y = 2;

    //coordenadas para la escritura
    const int COL_CAMPO = 69;
    const int ANCHO_CAMPO = 39;
    const int FILA_LBL_USER = 14;
    const int FILA_TXT_USER = 16;
    const int FILA_LBL_PASS = 20;
    const int FILA_TXT_PASS = 22;
    const int FILA_BOTON = 29;
    const int FILA_MENSAJE = 31;
    const int FILA_AYUDA = 37;
    const int MAX_CARACTERES = 15;
    const int MAX_INTENTOS = 3;

    const bool MOSTRAR_CUENTAS_PRUEBA = true;

    void mensaje(const string& texto, const Color& color) {
        Pantalla::escribirEn(POS_INICIAL_X + COL_CAMPO + 1, POS_FINAL_Y + FILA_MENSAJE,
            Pantalla::centrar(texto, ANCHO_CAMPO - 1), color, ColorFondo1);
    }

    void textoBoton(const string& texto) {
        Pantalla::escribirEn(POS_INICIAL_X + COL_CAMPO, POS_FINAL_Y + FILA_BOTON,
            Pantalla::centrar(texto, ANCHO_CAMPO), ColorFondo1, Rosa);
    }

    void limpiarCampo(int fila) {
        Pantalla::escribirEn(POS_INICIAL_X + COL_CAMPO + 2, POS_FINAL_Y + fila,
            string(MAX_CARACTERES + 1, ' '), Blanco, ColorFondo1);
    }

    //-------lectura de datos de entrada
    string leerCampo(int x, int y, bool oculto, bool& cancelado) {
        string texto;
        cancelado = false;
        ConsoleHelpers::mostrarCursor(true);
        while (true) {
            string visible = oculto ? string(texto.size(), '*') : texto;
            Pantalla::escribirEn(x, y, Pantalla::rellenar(visible, MAX_CARACTERES + 1),
                Blanco, ColorFondo1);
            ConsoleHelpers::goToXY(x + texto.size(), y); // para mostrar el cursor al final del texto

            int tecla = _getch();
            if (tecla == 13) break; // Enter
            if (tecla == 27) { cancelado = true; break; } // esc
            if (tecla == 0 || tecla == 224) { _getch(); continue; } //ignorar las flechitas
            if (tecla == 8) { if (!texto.empty()) texto.pop_back(); continue; }
            if (tecla >= 32 && tecla < 127 && texto.size() < MAX_CARACTERES)
                texto.push_back((char)tecla);
        }
        ConsoleHelpers::mostrarCursor(false);

        return texto;
    }

    void dibujarPantalla() {
        ConsoleHelpers::habilitarANSI();
        ConsoleHelpers::changeWindowSize(200, 50);
        ConsoleHelpers::lockNoScroll(200, 50);
        ConsoleHelpers::fillBackgroundRGB(ColorFondo1);
        Pantalla::dibujarMatriz(Vistas::mostrarLogin, POS_INICIAL_X, POS_FINAL_Y);

        int x = POS_INICIAL_X + COL_CAMPO;
        Pantalla::escribirEn(x, POS_FINAL_Y + FILA_LBL_USER, "USUARIO", Amarillo, ColorFondo1);
        Pantalla::escribirEn(x, POS_FINAL_Y + FILA_LBL_PASS, "CONTRASENA", Amarillo, ColorFondo1);
        textoBoton("INGRESAR");
        Pantalla::escribirEn(x - 1, POS_FINAL_Y + FILA_AYUDA, "ENTER: continuar    ESC: salir", Lila, ColorFondo1);

        if (MOSTRAR_CUENTAS_PRUEBA) {
            int xi = POS_INICIAL_X + 4;
            int yi = POS_FINAL_Y + 28;
            Pantalla::escribirEn(xi, yi, "Cuentas de prueba:", Cian, ColorFondo1);
            Pantalla::escribirEn(xi, yi + 1, "admin_root / admin123 (Administrador)", Lila, ColorFondo1);
            Pantalla::escribirEn(xi, yi + 2, "michael    / dev123   (Desarrollador)", Lila, ColorFondo1);
            Pantalla::escribirEn(xi, yi + 3, "leyla      / dev123   (Desarrollador)", Lila, ColorFondo1);
            Pantalla::escribirEn(xi, yi + 4, "valeria      / rev123   (Revisor)", Lila, ColorFondo1);
        }

        cout.flush();
    }


    Usuario* pedirCredenciales(GestorUsuarios& gestor) {
        dibujarPantalla();

        const int xTexto = POS_INICIAL_X + COL_CAMPO + 2;
        int intentos = 0;
        bool cancelado = false;

        while (intentos < MAX_INTENTOS) {
            mensaje("", Blanco);
            limpiarCampo(FILA_TXT_USER);
            limpiarCampo(FILA_TXT_PASS);

            string user = leerCampo(xTexto, POS_FINAL_Y + FILA_TXT_USER, false, cancelado);
            if (cancelado) {
                ConsoleHelpers::mostrarCursor(true);
                return nullptr;
            }

            string clave = leerCampo(xTexto, POS_FINAL_Y + FILA_TXT_PASS, true, cancelado);
            if (cancelado) {
                ConsoleHelpers::mostrarCursor(true);
                return nullptr;
            }

            if (user.empty() || clave.empty()) {
                mensaje("Complete usuario y contrasena", Amarillo);
                Sleep(1200);
                continue;
            }

            textoBoton("VERIFICANDO...");
            Sleep(500);
            Usuario* u = gestor.autenticar(user, clave);
            if (u != nullptr) {
                mensaje("Bienvenido, " + u->getNombre(), Verde);
                textoBoton("ACCESO CONCEDIDO");
                Sleep(1000);
                return u;
            }

            intentos++;
            textoBoton("INGRESAR");
            mensaje("Credenciales incorrectas (" + to_string(MAX_INTENTOS - intentos) + " restantes)", Rosa);
            Sleep(1300);
        }

        mensaje("Demasiados intentos. Cerrando...", Rosa);
        Sleep(1500);
        ConsoleHelpers::mostrarCursor(true);
        return nullptr;
    }
}
