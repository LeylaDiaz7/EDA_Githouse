#include "pch.h"
#include <windows.h>
#include <iostream>
#include "ConsoleHelpers.h"

using namespace std;;

namespace ConsoleHelpers {
    void setTextColorRGB(int r, int g, int b) {
        cout << "\x1b[38;2;" << r << ';' << g << ';' << b << "m";
    }

    void setBackgroundColor(int r, int g, int b) {
        cout << "\033[48;2;" << r << ";" << g << ";" << b << "m";
    }

    void resetColors() { cout << "\x1b[0m"; }

    void goToXY(int x, int y) {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        COORD pos = { (SHORT)x, (SHORT)y };
        SetConsoleCursorPosition(hConsole, pos);
    }

    void printTextCenter(int width, string text, int y) {
        goToXY((width - (int)text.length()) / 2, y);
        cout << text;
    }

    bool changeWindowSize(int width, int height) {
        if (width < 1 || height < 1) return false;
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        if (h == INVALID_HANDLE_VALUE) return false;

        CONSOLE_SCREEN_BUFFER_INFO csbi{};
        if (!GetConsoleScreenBufferInfo(h, &csbi)) return false;

        COORD newBuf{
            (SHORT)max(width,  (int)csbi.dwSize.X),
            (SHORT)max(height, (int)csbi.dwSize.Y)
        };
        if (!SetConsoleScreenBufferSize(h, newBuf)) return false;

        SMALL_RECT win{ 0, 0, (SHORT)(width - 1), (SHORT)(height - 1) };
        return SetConsoleWindowInfo(h, TRUE, &win) != 0;
    }

    bool lockNoScroll(int width, int height) {
        if (width < 1 || height < 1) return false;
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        if (h == INVALID_HANDLE_VALUE) return false;

        COORD largest = GetLargestConsoleWindowSize(h);
        if (width > largest.X) width = largest.X;
        if (height > largest.Y) height = largest.Y;

        SetConsoleCursorPosition(h, { 0,0 });

        SMALL_RECT tiny{ 0,0,0,0 };
        if (!SetConsoleWindowInfo(h, TRUE, &tiny)) return false;

        COORD buf{ (SHORT)width, (SHORT)height };
        if (!SetConsoleScreenBufferSize(h, buf)) return false;

        SMALL_RECT win{ 0, 0, (SHORT)(width - 1), (SHORT)(height - 1) };
        return SetConsoleWindowInfo(h, TRUE, &win) != 0;
    }

    void fillBackgroundRGB(int r, int g, int b) {
        setBackgroundColor(r, g, b);
        cout << "\x1b[2J\x1b[H";
        cout.flush();
    }

    // -----------------------------
    void setTextColorRGB(const Colores::Color& color) {
        setTextColorRGB(color.r, color.g, color.b);
    }

    void setBackgroundColor(const Colores::Color& color) {
        setBackgroundColor(color.r, color.g, color.b);
    }

    void fillBackgroundRGB(const Colores::Color& color) {
        setBackgroundColor(color.r, color.g, color.b);
        cout << "\x1b[2J\x1b[H";
        cout.flush();
    }

    void habilitarANSI() {
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD modo;
        if (GetConsoleMode(h, &modo)) {
            SetConsoleMode(h, modo | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
        }
    }

    void mostrarCursor(bool visible) {
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_CURSOR_INFO info;
        if (GetConsoleCursorInfo(h, &info)) {
            info.bVisible = visible ? TRUE : FALSE;
            SetConsoleCursorInfo(h, &info);
        }
    }

    void restaurarConsolaClasica() {
        resetColors();
        mostrarCursor(true);
        //permitirScroll();
        system("cls");
    }


}