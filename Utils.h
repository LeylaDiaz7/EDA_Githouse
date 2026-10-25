#pragma once
#include <iostream>
#include <string>

using namespace std;

namespace Utils { // luego lo podriamos quitarlo, por que la estrucutra visual de los otros modulos podria cambiar a matrices que pídió el profe (si hay tiempo claro :v)

    string ajustarTexto(string texto, int ancho) {
        if (texto.length() >= ancho) {
            return texto.substr(0, ancho - 1) + " ";
        }
        return texto + string(ancho - texto.length(), ' ');
    }

    void mostrarTituloSubmenu(string titulo) {
        const int anchoMinimo = 40;
        int anchoTotal = max(anchoMinimo, (int)titulo.length() + 8);

        if (anchoTotal % 2 != 0) anchoTotal++;

        int espaciosIzquierda = (anchoTotal - titulo.length()) / 2;
        int espaciosDerecha = anchoTotal - titulo.length() - espaciosIzquierda;

        cout << "\t " << string(anchoTotal, '_') << endl;
        cout << "\t|" << string(anchoTotal, ' ') << "|" << endl;
        cout << "\t|" << string(espaciosIzquierda, ' ')
            << titulo
            << string(espaciosDerecha, ' ') << "|" << endl;
        cout << "\t " << string(anchoTotal, '_') << endl;
    }
}