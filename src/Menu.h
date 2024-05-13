#ifndef DA2324_PRJ2_G106_MENU_H
#define DA2324_PRJ2_G106_MENU_H

#include <string>
#include <fstream>
#include "TSPSolver.h"
#include "LogStream.h"

class Menu {
public:
    /**
     * @brief Default constructor for the Menu class.
     */
    Menu();

    /**
     * @brief Initializes the menu and starts the application.
     */
    void init();

private:
    /**
     * @brief A struct for logging output to both the terminal and a file.
     */


    inline LogStream& lo() {
        static LogStream l;
        return l;
    }
    std::string command;
    std::string input;
    TSPSolver tspSolver;
    Graph g;
    void printPath(const std::vector<int>& path, LogStream& log);
    void mainMenu();
    void endMessage();
    void solverMenu(int choosenDB);
    bool isDigit(const std::string& s);
};

#endif //DA2324_PRJ2_G106_MENU_H
