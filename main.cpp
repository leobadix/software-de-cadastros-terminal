#include <iomanip>
#include <iostream>
#include <windows.h>

#include "Menu.hpp"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::cout << std::fixed << std::setprecision(2);  // todo número decimal impresso com 2 casas

    Menu menu;
    menu.executar();
    
    return 0;
}
