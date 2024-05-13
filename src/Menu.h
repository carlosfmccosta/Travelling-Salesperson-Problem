//
// Created by Utilizador on 06/05/2024.
//

#ifndef DA2324_PRJ2_G106_MENU_H
#define DA2324_PRJ2_G106_MENU_H


#include <string>
#include "TSPSolver.h"

class Menu{
public:
    Menu();
    void init();
private:
    std::string command;
    std::string input;
    TSPSolver tspSolver;
    Graph g;
    void mainMenu();
    void endMessage();
    void solverMenu(int choosenDB);

};
#endif //DA2324_PRJ2_G106_MENU_H
