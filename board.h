#ifndef BOARD_H
#define BOARD_H

#include "link.h"
#include <vector>
#include <map>
#include <string>

struct Position {
    int row;
    int col;
    Position(int r = 0, int c = 0) : row{r}, col{c} {}
    bool operator==(const Position& other) const {
        return row == other.row && col == other.col;
    }
    bool operator<(const Position& other) const {
        if (row != other.row) return row < other.row;
        return col < other.col;
    }
};

enum class CellType { Empty, Link, ServerPort, Firewall };

struct Cell {
    CellType type;
    Link* link;          // nullptr if no link
    int firewallOwner;   // 0 if no firewall, 1 or 2 otherwise
    
    Cell() : type{CellType::Empty}, link{nullptr}, firewallOwner{0} {}
};

class Board {
    static const int BOARD_SIZE = 8;
    std::vector<std::vector<Cell>> grid;
    std::map<char, Position> linkPositions;
    std::vector<Position> player1ServerPorts;
    std::vector<Position> player2ServerPorts;
    
public:
    Board();
    ~Board() = default;
    
    // Setup methods
    void placeLink(Link* link, const Position& pos);
    void placeFirewall(const Position& pos, int owner);
    
    // Movement and battle
    bool canMove(char linkId, const std::string& direction, int currentPlayer) const;
    bool moveLink(char linkId, const std::string& direction, int currentPlayer);
    
    // Battle returns the winner's link (or nullptr if attacker wins)
    Link* doBattle(Link* attacker, Link* defender);
    
    // Query methods
    Position getLinkPosition(char linkId) const;
    Link* getLinkAt(const Position& pos) const;
    bool isServerPort(const Position& pos, int player) const;
    bool isFirewall(const Position& pos) const;
    int getFirewallOwner(const Position& pos) const;
    bool isValidPosition(const Position& pos) const;
    bool isOffBoardDownload(const Position& pos, int playerNum) const;
    
    // Display
    std::string getDisplayString(int forPlayer) const;
    
private:
    Position getAdjacentPosition(const Position& pos, const std::string& direction) const;
    void initializeServerPorts();
};

#endif

