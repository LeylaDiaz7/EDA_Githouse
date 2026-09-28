#pragma once
#include <iostream>
#include <string>

using namespace std;

class GestorRepositorio {

private:
    // Repositorio* repo;

public:
    GestorRepositorio() {}

    void mostrarLogo();
    void mostrarMenuGeneral();
    void ejecutar();
};


void GestorRepositorio::mostrarLogo() {
    cout << "\n";
    cout << "\t" << "  " << string(82, '=') << endl;
    cout << "\t" << "||      /$$$$$$  /$$   /$$     /$$   /$$                                            ||" << endl;
    cout << "\t" << "||     /$$__  $$|__/  | $$    | $$  | $$                                            ||" << endl;
    cout << "\t" << "||    | $$  \\__/ /$$ /$$$$$$  | $$  | $$  /$$$$$$  /$$   /$$  /$$$$$$$  /$$$$$$     ||" << endl;
    cout << "\t" << "||    | $$ /$$$$| $$|_  $$_/  | $$$$$$$$ /$$__  $$| $$  | $$ /$$_____/ /$$__  $$    ||" << endl;
    cout << "\t" << "||    | $$|_  $$| $$  | $$    | $$__  $$| $$  \\ $$| $$  | $$|  $$$$$$ | $$$$$$$$    ||" << endl;
    cout << "\t" << "||    | $$  \\ $$| $$  | $$ /$$| $$  | $$| $$  | $$| $$  | $$ \\____  $$| $$_____/    ||" << endl;
    cout << "\t" << "||    |  $$$$$$/| $$  |  $$$$/| $$  | $$|  $$$$$$/|  $$$$$$/ /$$$$$$$/|  $$$$$$$    ||" << endl;
    cout << "\t" << "||     \\______/ |__/   \\___/  |__/  |__/ \\______/  \\______/ |_______/  \\_______/    ||" << endl;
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
    cout << "\t 6. Persistencia (para archivos, luego se le cambia el nombre :v) " << endl;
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

        // validacion
        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Entrada invalida. Por favor, ingrese un numero.\n";
            system("pause");
            continue;
        }

        switch (opcion) {
        case 1:
            cout << "\n>> Accediendo al modulo de Issues...\n";
            system("pause");
            break;
        case 2:
            cout << "\n>> Accediendo al modulo de Commits...\n";
            system("pause");
            break;
        case 3:
            cout << "\n>> Accediendo al modulo de Pull Requests...\n";
            system("pause");
            break;
        case 4:
            cout << "\n>> Accediendo al modulo de Notificaciones...\n";
            system("pause");
            break;
        case 5:
            cout << "\n>> Accediendo al modulo de Ramas...\n";
            system("pause");
            break;
        case 6:
            cout << "\n>> Accediendo a Persistencia...\n";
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