#include "game.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <string>

void processCommand(Game& game, const std::string& line);
void processSequenceFile(Game& game, const std::string& filename);

int main(int argc, char* argv[]) {
    std::string link1Order = "V1V2V3V4D1D2D3D4";
    std::string link2Order = "V1V2V3V4D1D2D3D4";
    std::string ability1Order = "LFDSP";
    std::string ability2Order = "LFDSP";
    [[maybe_unused]] bool useGraphics = false;
    
    // Parse command line arguments
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        
        if (arg == "-link1" && i + 1 < argc) {
            link1Order = argv[++i];
        } else if (arg == "-link2" && i + 1 < argc) {
            link2Order = argv[++i];
        } else if (arg == "-ability1" && i + 1 < argc) {
            ability1Order = argv[++i];
        } else if (arg == "-ability2" && i + 1 < argc) {
            ability2Order = argv[++i];
        } else if (arg == "-graphics") {
            useGraphics = true;
        }
    }
    
    // Create game
    Game game(link1Order, link2Order, ability1Order, ability2Order);
    
    // Display initial board
    game.displayBoard();
    
    // Main game loop
    std::string line;
    while (std::cin && !game.isGameOver()) {
        std::cout << "Player " << game.getCurrentPlayer() << "> ";
        
        if (!std::getline(std::cin, line)) {
            break;
        }
        
        if (line.empty()) continue;
        
        processCommand(game, line);
    }
    
    if (game.isGameOver()) {
        std::cout << "Game Over! Player " << game.getWinner() << " wins!\n";
    }
    
    return 0;
}

void processCommand(Game& game, const std::string& line) {
    std::istringstream iss(line);
    std::string command;
    iss >> command;
    
    if (command == "move") {
        char linkId;
        std::string direction;
        
        if (iss >> linkId >> direction) {
            if (game.move(linkId, direction)) {
                game.displayBoard();
            }
        } else {
            std::cout << "Usage: move <link> <direction>\n";
        }
    }
    else if (command == "abilities") {
        game.displayAbilities();
    }
    else if (command == "ability") {
        int abilityNum;
        std::string remaining;
        
        if (iss >> abilityNum) {
            std::getline(iss, remaining);
            // Trim leading whitespace
            size_t start = remaining.find_first_not_of(" \t");
            if (start != std::string::npos) {
                remaining = remaining.substr(start);
            } else {
                remaining = "";
            }
            
            if (game.useAbility(abilityNum, remaining)) {
                game.displayBoard();
            }
        } else {
            std::cout << "Usage: ability <N> [target]\n";
        }
    }
    else if (command == "board") {
        game.displayBoard();
    }
    else if (command == "sequence") {
        std::string filename;
        if (iss >> filename) {
            processSequenceFile(game, filename);
        } else {
            std::cout << "Usage: sequence <file>\n";
        }
    }
    else if (command == "quit") {
        std::cout << "Quitting game...\n";
        exit(0);
    }
    else {
        std::cout << "Unknown command: " << command << "\n";
        std::cout << "Available commands: move, abilities, ability, board, sequence, quit\n";
    }
}

void processSequenceFile(Game& game, const std::string& filename) {
    std::ifstream file(filename);
    
    if (!file) {
        std::cout << "Error: Could not open file " << filename << "\n";
        return;
    }
    
    std::string line;
    while (std::getline(file, line) && !game.isGameOver()) {
        if (!line.empty()) {
            std::cout << "Executing: " << line << "\n";
            processCommand(game, line);
        }
    }
}

