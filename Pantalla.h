#pragma once
#include <iostream>
#include <string>
#include "ConsoleHelpers.h"
#include "Colores.h"

using namespace std;
using namespace ConsoleHelpers;
using namespace Colores;

namespace Pantalla {

    inline const Color& colorDeCodigo(int codigo) {
        switch (codigo) {
        case 0:  return Blanco;
        case 1:  return ColorFondo1;
        case 2:  return ColorFondo2;
        case 3:  return ColorFondo3;
        case 4:  return Cian;
        case 5:  return Rosa;
        case 6:  return Amarillo;
        case 7:  return Verde;

        case 8:  return Beige;
        case 9: return Negro;
        case 10: return Azul;
        case 11: return Marron;
        case 12: return Gris;
        default: return ColorFondo1;
        }
    }

    template <int F, int C>
    void dibujarMatriz(const int(&matriz)[F][C], int x, int y) {
        for (int fila = 0; fila < F; fila++) {
            for (int col = 0; col < C; col++) {
                goToXY(x + col, y + fila);
                setBackgroundColor(colorDeCodigo(matriz[fila][col]));
                cout << ' ';
            }
        }
        cout.flush();
    }

    inline void escribirEn(int x, int y, const string& texto, const Color& letra, const Color& fondo) {
        goToXY(x, y);
        setBackgroundColor(fondo);
        setTextColorRGB(letra);
        cout << texto;
        cout.flush();
    }

    inline string centrar(const string& texto, int ancho) {
        if (texto.size() >= ancho) return texto.substr(0, ancho);
        int izq = (ancho - texto.size()) / 2;
        return string(izq, ' ') + texto + string(ancho - texto.size() - izq, ' ');
    }

    inline string rellenar(const string& texto, int ancho) {
        if (texto.size() >= ancho) return texto.substr(0, ancho);
        return texto + string(ancho - texto.size(), ' ');
    }
}