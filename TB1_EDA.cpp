#include <iostream>
#include <cstdlib>
#include <ctime>
#include "GestorRepositorio.h"

int main()
{
    srand(time(0));
    GestorRepositorio gestor;
    gestor.ejecutar();
    return 0;
}