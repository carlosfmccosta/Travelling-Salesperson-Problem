//
// Created by Utilizador on 06/05/2024.
//
#include <iostream>
#include <cctype>
#include <chrono>
#include <fstream>
#include "Menu.h"
#include "DataManager.h"

using namespace std;


// Function to print the path to both terminal and file
void Menu::printPath(const std::vector<int>& path, LogStream& log) {
    log << "Path: ";
    for(const auto& vertex : path) {
        log << vertex << " ";
    }
    log << "\n";
}
bool Menu::isDigit(const std::string& str) {
    for (char c : str) {
        if (!std::isdigit(c)) {
            return false;
        }
    }
    return true;
}

Menu::Menu() : g(), tspSolver(), command("0"){
    init();
}

void Menu::init() {
    bool end = false;
    while (!end) {
        switch (stoi(command)) {
            case 0:
                mainMenu();
                break;
            case 1:
                end = true;
                endMessage();
                break;
        }
    }
}

void Menu::mainMenu() {
    cout
            << "\n\n\n-------------------------------------------------------------------------------------------------------\n"
               "Welcome to the Travelling Salesperson Problem Solver!\n"
               "Please choose one of the following options:\n"
               "What data set do you want to chose?\n"
               "1: Toy Graph;\n"
               "2: Extra Medium-Size Graph;\n"
               "3: Real-World Graph;\n"
               "4: Exit;\n"
               "-------------------------------------------------------------------------------------------------------\n";
    cin >> input;

    while(true){
        string num_vert="-1";
        string vertexFilePath;
        string edgeFilePath;
        int choosenDB=0;
        bool invalid;
        g=Graph();
        DataManager dataManager;
        if(!isDigit(input)){
            cout << "Error: Choose an option between 1 and 4;\n"
                    "-------------------------------------------------------------------------------------------------------\n"
                    "1: Toy Graph;\n"
                    "2: Extra Medium-Size Graph;\n"
                    "3: Real-World Graph;\n"
                    "4: Exit;\n"
                    "-------------------------------------------------------------------------------------------------------\n";
            cin >> input;
            continue;
        }

        if(stoi(input) >= 1 && stoi(input) <= 4){
            switch(stoi(input)) {
                case 4:
                    command = "1";
                    return;
                case 2:
                    invalid=false;
                    choosenDB = 2;
                    cout<<"What graph do you want to choose?\n"
                          "Select an option between 1 and 12:\n"
                          "1-edges_25;\n"
                          "2-edges_50;\n"
                          "3-edges_75;\n"
                          "4-edges_100;\n"
                          "5-edges_200;\n"
                          "6-edges_300;\n"
                          "7-edges_400;\n"
                          "8-edges_500;\n"
                          "9-edges_600;\n"
                          "10-edges_700;\n"
                          "11-edges_800;\n"
                          "12-edges_900;\n";
                    cin >> input;
                    while(true){
                        if(!isDigit(input)){
                            cout << "Error: Choose an option between 1 and 12;\n";
                            cin >> input;
                            continue;
                        }
                        if ((stoi(input) >= 1 && stoi(input) <= 12))break;
                        cout << "Error: Choose an option between 1 and 12;\n";
                        cin >> input;
                    }
                    switch (stoi(input)) {
                        case 1:
                            edgeFilePath = "../dataset/Extra_Fully_Connected_Graphs/edges_25.csv";
                            num_vert = "25";
                            break;
                        case 2:
                            edgeFilePath = "../dataset/Extra_Fully_Connected_Graphs/edges_50.csv";
                            num_vert = "50";
                            break;
                        case 3:
                            edgeFilePath = "../dataset/Extra_Fully_Connected_Graphs/edges_75.csv";
                            num_vert = "75";
                            break;
                        case 4:
                            edgeFilePath = "../dataset/Extra_Fully_Connected_Graphs/edges_100.csv";
                            num_vert = "100";
                            break;
                        case 5:
                            edgeFilePath = "../dataset/Extra_Fully_Connected_Graphs/edges_200.csv";
                            num_vert = "200";
                            break;
                        case 6:
                            edgeFilePath = "../dataset/Extra_Fully_Connected_Graphs/edges_300.csv";
                            num_vert = "300";
                            break;
                        case 7:
                            edgeFilePath = "../dataset/Extra_Fully_Connected_Graphs/edges_400.csv";
                            num_vert = "400";
                            break;
                        case 8:
                            edgeFilePath = "../dataset/Extra_Fully_Connected_Graphs/edges_500.csv";
                            num_vert = "500";
                            break;
                        case 9:
                            edgeFilePath = "../dataset/Extra_Fully_Connected_Graphs/edges_600.csv";
                            num_vert = "600";
                            break;
                        case 10:
                            edgeFilePath = "../dataset/Extra_Fully_Connected_Graphs/edges_700.csv";
                            num_vert = "700";
                            break;
                        case 11:
                            edgeFilePath = "../dataset/Extra_Fully_Connected_Graphs/edges_800.csv";
                            num_vert = "800";
                            break;
                        case 12:
                            edgeFilePath = "../dataset/Extra_Fully_Connected_Graphs/edges_900.csv";
                            num_vert = "900";
                            break;
                        default:
                            break;
                    }
                    cout << "Do you want to use the nodes file?\n"
                            "1-Yes\n"
                            "2-No\n";
                    cin >> input;

                    while(true){
                        if(!isDigit(input)){
                            cout << "Error: Choose an option between 1 and 2;\n";
                            cin >> input;
                            continue;
                        }
                        if (stoi(input) >= 1 && stoi(input) <= 2)break;
                        cout << "Error: Choose an option between 1 and 2;\n";
                        cin >> input;
                    }
                    if(input=="1"){
                        vertexFilePath = "../dataset/Extra_Fully_Connected_Graphs/nodes.csv";
                    }
                    dataManager.populateFromFiles(&g,edgeFilePath,vertexFilePath,num_vert);
                    break;
                case 3:
                    invalid=false;
                    choosenDB = 3;
                    cout<<"What graph do you want to choose?\n"
                          "Select an option between 1 and 3:\n"
                          "1-graph1;\n"
                          "2-graph2;\n"
                          "3-graph3;\n";
                    cin >> input;
                    while(true){
                        if(!isDigit(input)){
                            cout << "Error: Choose an option between 1 and 3;\n";
                            cin >> input;
                            continue;
                        }
                        if (stoi(input) >= 1 && stoi(input) <= 3)break;
                        cout << "Error: Choose an option between 1 and 3;\n";
                        cin >> input;
                    }
                    if(input=="1"){
                        edgeFilePath="../dataset/Real_World_Graphs/graph1/edges.csv";
                        cout << "Do you want to use the nodes file?\n"
                                "1-Yes\n"
                                "2-No\n";
                        cin >> input;
                        while(true){
                            if(!isDigit(input)){
                                cout << "Error: Choose an option between 1 and 2;\n";
                                cin >> input;
                                continue;
                            }
                            if (stoi(input) >= 1 && stoi(input) <= 2)break;
                            cout << "Error: Choose an option between 1 and 2;\n";
                            cin >> input;
                        }
                        if(input=="1"){
                            vertexFilePath = "../dataset/Real_World_Graphs/graph1/nodes.csv";
                        }
                    }
                    else if(input=="2"){
                        edgeFilePath="../dataset/Real_World_Graphs/graph2/edges.csv";
                        cout << "Do you want to use the nodes file?\n"
                                "1-Yes\n"
                                "2-No\n";
                        cin >> input;
                        while(true){
                            if(!isDigit(input)){
                                cout << "Error: Choose an option between 1 and 2;\n";
                                cin >> input;
                                continue;
                            }
                            if (stoi(input) >= 1 && stoi(input) <= 2)break;
                            cout << "Error: Choose an option between 1 and 2;\n";
                            cin >> input;
                        }
                        if(input=="1"){
                            vertexFilePath = "../dataset/Real_World_Graphs/graph2/nodes.csv";
                        }
                    }
                    else if(input=="3"){
                        edgeFilePath="../dataset/Real_World_Graphs/graph3/edges.csv";
                        cout << "Do you want to use the nodes file?\n"
                                "1-Yes\n"
                                "2-No\n";
                        cin >> input;
                        while(true){
                            if(!isDigit(input)){
                                cout << "Error: Choose an option between 1 and 2;\n";
                                cin >> input;
                                continue;
                            }
                            if (stoi(input) >= 1 && stoi(input) <= 2)break;
                            cout << "Error: Choose an option between 1 and 2;\n";
                            cin >> input;
                        }
                        if(input=="1"){
                            vertexFilePath = "../dataset/Real_World_Graphs/graph3/nodes.csv";
                        }
                    }
                    dataManager.populateFromFiles(&g,edgeFilePath,vertexFilePath,num_vert);
                    break;
                case 1:
                    invalid=false;
                    choosenDB = 1;
                    cout<<"What graph do you want to choose?\n"
                          "Select an option between 1 and 3:\n"
                          "1-shipping;\n"
                          "2-stadiums;\n"
                          "3-tourism;\n";
                    cin >> input;
                    while(true){
                        if(!isDigit(input)){
                            cout << "Error: Choose an option between 1 and 3;\n";
                            cin >> input;
                            continue;
                        }
                        if (stoi(input) >= 1 && stoi(input) <= 3)break;
                        cout << "Error: Choose an option between 1 and 3;\n";
                        cin >> input;
                    }
                    if(input=="1"){
                        edgeFilePath = "../dataset/Toy_Graphs/shipping.csv";
                    }
                    else if(input=="2"){
                        edgeFilePath = "../dataset/Toy_Graphs/stadiums.csv";
                    }
                    else if(input=="3"){
                        edgeFilePath = "../dataset/Toy_Graphs/tourism.csv";
                    }
                    dataManager.populateFromFiles(&g, edgeFilePath,vertexFilePath,num_vert);
                    break;
            }

        }
        else{
            invalid = true;
            cout << "Error: Choose an option between 1 and 4;\n"
                    "-------------------------------------------------------------------------------------------------------\n"
                    "1: Toy Graph;\n"
                    "2: Extra Medium-Size Graph;\n"
                    "3: Real-World Graph;\n"
                    "4: Exit;\n"
                    "-------------------------------------------------------------------------------------------------------\n";
            cin >> input;
        }
        if(!invalid) {
            solverMenu(choosenDB);
            command = "0";
            return;
        }
    }
}

void Menu::solverMenu(int choosenDB){
    string aux;
    bool invalid;
    string startVert="0";
    if(choosenDB==2||choosenDB==3) {
        while (true) {
            lo() << "\n";
            cout
                    << "\n-------------------------------------------------------------------------------------------------------\n"
                       "Select the way you want to solve the travelling salesman problem:\n"
                       "1-Using triangular approximation;\n"
                       "2-Using Christofides\n"
                       "3-Using Nearest Neighbor\n"
                       "4-Using Christofides algorithm adapted to Real World scenarios\n"
                       "5-Return to Main Menu\n"
                       "-------------------------------------------------------------------------------------------------------\n";

            cin >> input;
            if (input == "5") {
                return;
            }

            cout << "Do you want to specify the starting node?\n"
                    "1-Yes\n"
                    "2-No\n";
            cin >> aux;
            while (true) {
                if (!isDigit(aux)) {
                    cout << "Error: Choose an option between 1 and 2;\n";
                    cin >> aux;
                    continue;
                }
                if (stoi(aux) >= 1 && stoi(aux) <= 2)break;
                cout << "Error: Choose an option between 1 and 2;\n";
                cin >> aux;
            }
            if (aux == "1") {
                cout<<"From which node would you like to start?\n"
                      "Please enter the node id\n";
                cin >> startVert;
                while(true){
                    if(!isDigit(startVert)){
                        cout << "Error: Invalid starting vertex\n";
                        cin >> startVert;
                    }
                    else if(g.getVertices()->size() <= stoi(startVert)){
                        cout << "Error: Provided starting vertex not found in the graph\n";
                        cin >> startVert;
                    }
                    else{break;}

                }
            }
            vector<int> path;
            while(true) {
                if (input == "1") {
                    invalid = false;
                    auto start = std::chrono::high_resolution_clock::now();
                    auto result = tspSolver.tspTriangular(g, path,startVert);
                    auto end = std::chrono::high_resolution_clock::now();
                    std::chrono::duration<double> triangular_duration = end - start;
                    lo() << "Triangular TSP Result: " << result << "\n";
                    lo() << "Triangular TSP Path: ";
                    printPath(path, lo());
                    lo() << "Time taken for Triangular TSP: " << triangular_duration.count() << " seconds"
                         << "\n";
                } else if (input == "2") {
                    invalid = false;
                    auto start = std::chrono::high_resolution_clock::now();
                    auto result = tspSolver.tspChristofides(g, path,startVert);
                    auto end = std::chrono::high_resolution_clock::now();
                    std::chrono::duration<double> christofides_duration = end - start;
                    lo() << "Christofides TSP Result: " << result << "\n";
                    lo() << "Christofides TSP Path: ";
                    printPath(path, lo());
                    lo() << "Time taken for Christofides TSP: " << christofides_duration.count() << " seconds"
                         << "\n";
                } else if (input == "3") {
                    invalid = false;
                    auto start = std::chrono::high_resolution_clock::now();
                    auto result = tspSolver.tspNearestNeighbor(g, path,startVert);
                    auto end = std::chrono::high_resolution_clock::now();
                    std::chrono::duration<double> nearestNeighbor_duration = end - start;
                    lo() << "Nearest Neighbor TSP Result: " << result << "\n";
                    lo() << "Nearest Neighbor TSP Path: ";
                    printPath(path, lo());
                    lo() << "Time taken for Nearest Neighbor TSP: " << nearestNeighbor_duration.count() << " seconds"
                         << "\n";
                    std::cout << "path size is " << path.size() << "\n";
                } else if(input=="4"){
                    invalid = false;
                    auto start = std::chrono::high_resolution_clock::now();
                    auto result = tspSolver.tspChristofides_RealWorld(g, path,startVert);
                    auto end = std::chrono::high_resolution_clock::now();

                    if (result == -1) {
                        std::chrono::duration<double> duration = end - start;
                        lo() << "No feasible TSP path was found.\n";
                        lo() << "Time taken for this algorithm: " << duration.count() << " seconds"
                             << "\n";
                    } else {
                        std::chrono::duration<double> duration = end - start;
                        lo() << "TSP Result: " << result << "\n";
                        lo() << "TSP Path: ";
                        printPath(path, lo());
                        lo() << "Time taken for this algorithm: " << duration.count() << " seconds"
                             << "\n";
                    }
                }
                else {
                    invalid = true;
                    cout << "Error: Choose an option between 1 and 4;\n"
                            "-------------------------------------------------------------------------------------------------------\n"
                            "Select the way you want to solve the problem:\n"
                            "1-Using triangular approximation;\n"
                            "2-Using Christofides\n"
                            "3-Using Nearest Neighbor\n"
                            "4-Using method 4\n"
                            "5-Return to Main Menu\n"
                            "-------------------------------------------------------------------------------------------------------\n";
                    cin >> input;
                }
                if (!invalid) {
                    break;
                }
            }
        }
    }
    else if(choosenDB==1){
        while(true) {
            lo() << "\n";
            cout
                    << "\n-------------------------------------------------------------------------------------------------------\n"
                       "Select the way you want to solve the problem:\n"
                       "1-Using backtracking;\n"
                       "2-Using triangular approximation;\n"
                       "3-Using Christofides\n"
                       "4-Using Nearest Neighbor\n"
                       "5-Using Christofides algorithm adapted to Real World scenarios\n"
                       "6-Return to Main Menu\n"
                       "-------------------------------------------------------------------------------------------------------\n";
            cin >> input;
            if (input == "6") {
                return;
            }
            cout << "Do you want to specify the starting node?\n"
                    "1-Yes\n"
                    "2-No\n";
            cin >> aux;
            while (true) {
                if (!isDigit(aux)) {
                    cout << "Error: Choose an option between 1 and 2;\n";
                    cin >> aux;
                    continue;
                }
                if (stoi(aux) >= 1 && stoi(aux) <= 2)break;
                cout << "Error: Choose an option between 1 and 2;\n";
                cin >> aux;
            }
            if (aux == "1") {
                cout<<"From which node would you like to start?\n"
                      "Please enter the node id\n";
                cin >> startVert;
                while(true){
                    if(!isDigit(startVert)){
                        cout << "Error: Invalid starting vertex\n";
                        cin >> startVert;
                    }
                    else if(g.getVertices()->size() <= stoi(startVert)){
                        cout << "Error: Provided starting vertex not found in the graph\n";
                        cin >> startVert;
                    }
                    else{break;}

                }
            }
            vector<int> path;
            while (true) {
                if (input == "1") {
                    invalid = false;
                    auto start = std::chrono::high_resolution_clock::now();
                    auto result = tspSolver.tspBacktracking(g, path,startVert);
                    auto end = std::chrono::high_resolution_clock::now();
                    std::chrono::duration<double> backtracking_duration = end - start;
                    lo() << "Backtracking TSP Result: " << result << "\n";
                    lo() << "Backtracking TSP Path: ";
                    printPath(path, lo());
                    lo() << "Time taken for Backtracking TSP: " << backtracking_duration.count() << " seconds"
                         << "\n";

                } else if (input == "2") {
                    invalid = false;
                    auto start = std::chrono::high_resolution_clock::now();
                    auto result = tspSolver.tspTriangular(g, path,startVert);
                    auto end = std::chrono::high_resolution_clock::now();
                    std::chrono::duration<double> triangular_duration = end - start;
                    lo() << "Triangular TSP Result: " << result << "\n";
                    lo() << "Triangular TSP Path: ";
                    printPath(path, lo());
                    lo() << "Time taken for Triangular TSP: " << triangular_duration.count() << " seconds"
                         << "\n";
                } else if (input == "3") {
                    invalid = false;
                    auto start = std::chrono::high_resolution_clock::now();
                    auto result = tspSolver.tspChristofides(g, path,startVert);
                    auto end = std::chrono::high_resolution_clock::now();
                    std::chrono::duration<double> christofides_duration = end - start;
                    lo() << "Christofides TSP Result: " << result << "\n";
                    lo() << "Christofides TSP Path: ";
                    printPath(path, lo());
                    lo() << "Time taken for Christofides TSP: " << christofides_duration.count() << " seconds"
                         << "\n";
                } else if (input == "4") {
                    invalid = false;
                    auto start = std::chrono::high_resolution_clock::now();
                    auto result = tspSolver.tspNearestNeighbor(g, path,startVert);
                    auto end = std::chrono::high_resolution_clock::now();
                    std::chrono::duration<double> nearestNeighbor_duration = end - start;
                    lo() << "Nearest Neighbor TSP Result: " << result << "\n";
                    lo() << "Nearest Neighbor TSP Path: ";
                    printPath(path, lo());
                    lo() << "Time taken for Nearest Neighbor TSP: " << nearestNeighbor_duration.count() << " seconds"
                         << "\n";
                }
                else if(input=="5"){
                    invalid = false;
                    auto start = std::chrono::high_resolution_clock::now();
                    auto result = tspSolver.tspChristofides_RealWorld(g, path,startVert);
                    auto end = std::chrono::high_resolution_clock::now();

                    if (result == -1) {
                        std::chrono::duration<double> duration = end - start;
                        lo() << "No feasible TSP path was found.\n";
                        lo() << "Time taken for this algorithm: " << duration.count() << " seconds"
                             << "\n";
                    } else {
                        std::chrono::duration<double> duration = end - start;
                        lo() << "TSP Result: " << result << "\n";
                        lo() << "TSP Path: ";
                        printPath(path, lo());
                        lo() << "Time taken for this algorithm: " << duration.count() << " seconds"
                             << "\n";
                    }
                }
                else {
                    invalid = true;
                    cout << "Error: Choose an option between 1 and 5;\n"
                            "-------------------------------------------------------------------------------------------------------\n"
                            "Select the way you want to solve the problem:\n"
                            "1-Using backtracking;\n"
                            "2-Using triangular approximation;\n"
                            "3-Using christofides\n"
                            "4-Using Nearest Neighbor\n"
                            "5-Using method 5\n"
                            "6-Return to Main Menu\n"
                            "-------------------------------------------------------------------------------------------------------\n";
                    cin >> input;
                }
                if (!invalid) {
                    break;
                }
            }
        }
    }
}






















void Menu::endMessage(){
    cout << R"(
⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡿⠿⠿⠿⠿⢿⣿⣿⣿⣿⣿⣿
⣿⣿⣿⠿⠛⠋⠉⠉⠉⠙⠛⠿⣿⣿⣿⠟⠋⠀⠀⠀⠀⠀⠀⠀⠀⠉⠻⢿⣿⣿                                            _
⣿⠋⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣸⠟⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠙⣿      88                                   | |
⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣰⡏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿      88                                   | |
⣿⠀⠀⣀⣀⣀⣀⣠⣤⣤⣤⣿⣤⣤⣤⣤⣤⣤⣤⣄⣀⣀⣀⣀⣀⣀⣀⣀⣀⣿      88                                   | |
⣿⣿⣿⣿⣿⣿⣿⡟⠛⠉⠉⠉⣴⣾⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿      88,dPPYba,  8b       d8  ,adPPYba,   | |
⣿⣿⣿⣿⣿⣿⣿⣿⣦⣄⡀⠀⠀⠉⠉⠙⠛⠻⢿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿      88P'    "8a `8b     d8' a8P_____88   | |
⣿⣿⣿⣿⣿⣿⠿⠿⠿⠛⠛⠛⠂⠀⠀⠀⠀⢀⣸⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿      88       d8  `8b   d8'  8PP"""""""   | |
⣿⣿⠛⠉⠀⠀⠀⠀⠀⠀⠀⢀⣤⣤⣴⣶⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿      88b,   ,a8"   `8b,d8'   "8b,   ,aa   | |
⣿⣿⣦⣤⣀⡀⠐⠒⠢⢤⣄⡀⠀⠀⠈⠉⠉⠙⠛⠛⠻⢿⣿⣿⣿⣿⣿⣿⣿⣿      8Y"Ybbd8"'      Y88'     `"Ybbd8"'   | |
⣿⣿⣿⣿⣿⣿⣿⣶⣦⣤⣀⡉⠁⠀⠀⠀⠀⠀⠀⠀⢀⠀⠈⣿⣿⣿⣿⣿⣿⣿                      d8'                  |_|
⣿⣿⣿⣿⣿⣿⣿⣿⣿⡿⠿⠛⠁⠀⠀⡀⠀⠀⡠⠞⠃⠀⣠⣿⣿⣿⣿⣿⣿⣿                     d8'                   (_)
⣿⣿⣿⣿⣿⣿⣿⠟⠉⠀⠀⠀⣠⠞⠁⠀⠀⠀⠀⢀⣴⣾⣿⣿⣿⣿⣿⣿⣿⣿
⣿⣿⣿⣿⣿⣿⡏⠀⠀⣆⠀⠀⠻⣄⠀⠀⠀⣄⠀⠀⠙⠻⠿⣿⣿⣿⣿⣿⣿⣿
⣿⣿⣿⣿⣿⣿⣧⣤⣤⣬⣷⣤⣤⣤⣵⣤⣤⣬⣿⣦⣤⣤⣤⣤⣬⣭⣿⣿⣿⣿)";
}