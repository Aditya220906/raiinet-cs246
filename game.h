#ifndef GAME_H
#define GAME_H

#include "board.h"
#include "player.h"
#include <memory>
#include <string>

class Game {
    std::unique_ptr<Board> board;
    std::unique_ptr<Player> player1;
    std::unique_ptr<Player> player2;
    int currentPlayer;  // 1 or 2
    bool gameOver;
    int winner;         // 0 if no winner, 1 or 2 if someone won
    bool abilityUsedThisTurn;
    
public:
    Game(const std::string& link1Order, const std::string& link2Order,
         const std::string& ability1Order, const std::string& ability2Order);
    ~Game() = default;
    
    // Game setup
    void setupBoard();
    
    // Turn management
    void switchTurn();
    int getCurrentPlayer() const;
    bool isGameOver() const;
    int getWinner() const;
    
    // Commands
    bool move(char linkId, const std::string& direction);
    bool useAbility(int abilityNum, const std::string& target);
    void displayBoard();
    void displayAbilities();
    
    // Ability implementations
    bool doLinkBoost(char linkId);
    bool doFirewall(int row, int col);
    bool doDownload(char linkId);
    bool doPolarize(char linkId);
    bool doScan(char linkId);
    
private:
    Player* getCurrentPlayerObj();
    Player* getOpponentPlayerObj();
    void checkWinCondition();
    void handleDownload(Link* link, int downloadingPlayer);
    Position parsePosition(int row, int col) const;
};

#endif

