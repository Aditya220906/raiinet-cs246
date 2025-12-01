#include "board.h"
#include <iostream>
#include <sstream>

Board::Board() {
    grid.resize(BOARD_SIZE, std::vector<Cell>(BOARD_SIZE));
    initializeServerPorts();
}

void Board::initializeServerPorts() {
    // Player 1 server ports at row 0, columns 3 and 4
    player1ServerPorts.push_back(Position(0, 3));
    player1ServerPorts.push_back(Position(0, 4));
    grid[0][3].type = CellType::ServerPort;
    grid[0][4].type = CellType::ServerPort;
    
    // Player 2 server ports at row 7, columns 3 and 4
    player2ServerPorts.push_back(Position(7, 3));
    player2ServerPorts.push_back(Position(7, 4));
    grid[7][3].type = CellType::ServerPort;
    grid[7][4].type = CellType::ServerPort;
}

void Board::placeLink(Link* link, const Position& pos) {
    if (isValidPosition(pos)) {
        grid[pos.row][pos.col].type = CellType::Link;
        grid[pos.row][pos.col].link = link;
        linkPositions[link->getId()] = pos;
    }
}

void Board::placeFirewall(const Position& pos, int owner) {
    if (isValidPosition(pos) && grid[pos.row][pos.col].type == CellType::Empty) {
        grid[pos.row][pos.col].type = CellType::Firewall;
        grid[pos.row][pos.col].firewallOwner = owner;
    }
}

bool Board::canMove(char linkId, const std::string& direction, int currentPlayer) const {
    auto it = linkPositions.find(linkId);
    if (it == linkPositions.end()) return false;
    
    Position currentPos = it->second;
    Link* link = grid[currentPos.row][currentPos.col].link;
    
    if (!link || link->getOwner() != currentPlayer) return false;
    
    Position newPos = getAdjacentPosition(currentPos, direction);
    
    // Check if moving off board (only allowed off opponent's edge)
    if (!isValidPosition(newPos)) {
        return isOffBoardDownload(newPos, currentPlayer);
    }
    
    // Can't move onto own server ports
    if (isServerPort(newPos, currentPlayer)) {
        return false;
    }
    
    // Can't move onto own links
    if (grid[newPos.row][newPos.col].type == CellType::Link) {
        Link* targetLink = grid[newPos.row][newPos.col].link;
        if (targetLink && targetLink->getOwner() == currentPlayer) {
            return false;
        }
    }
    
    return true;
}

bool Board::moveLink(char linkId, const std::string& direction, int currentPlayer) {
    auto it = linkPositions.find(linkId);
    if (it == linkPositions.end()) return false;
    
    Position currentPos = it->second;
    Link* link = grid[currentPos.row][currentPos.col].link;
    
    if (!link || link->getOwner() != currentPlayer) return false;
    
    Position newPos = getAdjacentPosition(currentPos, direction);
    
    // Handle link boost (moves 2 squares instead of 1)
    if (link->hasBoost()) {
        newPos = getAdjacentPosition(newPos, direction);
    }
    
    // Clear current position
    grid[currentPos.row][currentPos.col].type = CellType::Empty;
    grid[currentPos.row][currentPos.col].link = nullptr;
    linkPositions.erase(linkId);
    
    // Check if moving off board
    if (!isValidPosition(newPos)) {
        return true;  // Download handled by game
    }
    
    // Place at new position
    grid[newPos.row][newPos.col].type = CellType::Link;
    grid[newPos.row][newPos.col].link = link;
    linkPositions[linkId] = newPos;
    
    return true;
}

Link* Board::doBattle(Link* attacker, Link* defender) {
    attacker->reveal();
    defender->reveal();
    
    int attackerStrength = attacker->getStrength();
    int defenderStrength = defender->getStrength();
    
    if (attackerStrength > defenderStrength) {
        return defender;  // Defender loses
    } else if (defenderStrength > attackerStrength) {
        return attacker;  // Attacker loses
    } else {
        // Tie - attacker wins
        return defender;
    }
}

Position Board::getLinkPosition(char linkId) const {
    auto it = linkPositions.find(linkId);
    if (it != linkPositions.end()) {
        return it->second;
    }
    return Position(-1, -1);
}

Link* Board::getLinkAt(const Position& pos) const {
    if (isValidPosition(pos) && grid[pos.row][pos.col].type == CellType::Link) {
        return grid[pos.row][pos.col].link;
    }
    return nullptr;
}

bool Board::isServerPort(const Position& pos, int player) const {
    if (player == 1) {
        for (const auto& sp : player1ServerPorts) {
            if (sp == pos) return true;
        }
    } else {
        for (const auto& sp : player2ServerPorts) {
            if (sp == pos) return true;
        }
    }
    return false;
}

bool Board::isFirewall(const Position& pos) const {
    return isValidPosition(pos) && grid[pos.row][pos.col].type == CellType::Firewall;
}

int Board::getFirewallOwner(const Position& pos) const {
    if (isFirewall(pos)) {
        return grid[pos.row][pos.col].firewallOwner;
    }
    return 0;
}

bool Board::isValidPosition(const Position& pos) const {
    return pos.row >= 0 && pos.row < BOARD_SIZE && pos.col >= 0 && pos.col < BOARD_SIZE;
}

bool Board::isOffBoardDownload(const Position& pos, int playerNum) const {
    if (playerNum == 1) {
        // Player 1 can download by going off top (row -1)
        return pos.row == -1;
    } else {
        // Player 2 can download by going off bottom (row 8)
        return pos.row == BOARD_SIZE;
    }
}

Position Board::getAdjacentPosition(const Position& pos, const std::string& direction) const {
    if (direction == "up") {
        return Position(pos.row - 1, pos.col);
    } else if (direction == "down") {
        return Position(pos.row + 1, pos.col);
    } else if (direction == "left") {
        return Position(pos.row, pos.col - 1);
    } else if (direction == "right") {
        return Position(pos.row, pos.col + 1);
    }
    return pos;
}

std::string Board::getDisplayString(int forPlayer) const {
    std::ostringstream oss;
    oss << "========\n";
    
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            const Cell& cell = grid[row][col];
            
            if (cell.type == CellType::ServerPort) {
                oss << 'S';
            } else if (cell.type == CellType::Firewall) {
                oss << (cell.firewallOwner == 1 ? 'm' : 'w');
            } else if (cell.type == CellType::Link) {
                oss << cell.link->getId();
            } else {
                oss << '.';
            }
        }
        oss << '\n';
    }
    
    oss << "========\n";
    return oss.str();
}

