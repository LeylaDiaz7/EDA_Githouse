#pragma once
#include <string>
#include "Colores.h"

namespace ConsoleHelpers {

    void setTextColorRGB(int r, int g, int b);
    void setBackgroundColor(int r, int g, int b);
    void setTextColorRGB(const Colores::Color& color);
    void setBackgroundColor(const Colores::Color& color);
    void resetColors();
    void goToXY(int x, int y);
    void printTextCenter(int width, std::string text, int y);
    bool changeWindowSize(int width, int height);
    bool lockNoScroll(int width, int height);
    void fillBackgroundRGB(int r, int g, int b);
    void fillBackgroundRGB(const Colores::Color& color);
    void habilitarANSI();
    void mostrarCursor(bool visible);
    void restaurarConsolaClasica();

}