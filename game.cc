#include "game.h"
#include <iostream>
#include <sstream>

Game::Game(const std::string& link1Order, const std::string& link2Order,
           const std::string& ability1Order, const std::string& ability2Order)
    : board{std::make_unique<Board>()},
      player1{std::make_unique<Player>(1, link1Order, ability1Order)},
      player2{std::make_unique<Player>(2, link2Order, ability2Order)},
      currentPlayer{1}, gameOver{false}, winner{0}, abilityUsedThisTurn{false} {
    setupBoard();
}

void Game::setupBoard() {
    // Place player 1 links (row 0 and 1)
    const char* p1Ids = "abcdefgh";
    int col = 0;
    for (int i = 0; i < 8; ++i) {
        Link* link = player1->getLink(p1Ids[i]);
        if (link) {
            // Skip server ports at columns 3 and 4 on row 0
            if (col == 3 || col == 4) {
                board->placeLink(link, Position(1, col));
            } else {
                board->placeLink(link, Position(0, col));
            }
            col++;
        }
    }
    
    // Place player 2 links (row 6 and 7)
    const char* p2Ids = "ABCDEFGH";
    col = 0;
    for (int i = 0; i < 8; ++i) {
        Link* link = player2->getLink(p2Ids[i]);
        if (link) {
            // Skip server ports at columns 3 and 4 on row 7
            if (col == 3 || col == 4) {
                board->placeLink(link, Position(6, col));
            } else {
                board->placeLink(link, Position(7, col));
            }
            col++;
        }
    }
}

void Game::switchTurn() {
    currentPlayer = (currentPlayer == 1) ? 2 : 1;
    abilityUsedThisTurn = false;
}

int Game::getCurrentPlayer() const {
    return currentPlayer;
}

bool Game::isGameOver() const {
    return gameOver;
}

int Game::getWinner() const {
    return winner;
}

Player* Game::getCurrentPlayerObj() {
    return (currentPlayer == 1) ? player1.get() : player2.get();
}

Player* Game::getOpponentPlayerObj() {
    return (currentPlayer == 1) ? player2.get() : player1.get();
}

bool Game::move(char linkId, const std::string& direction) {
    Player* currentPlayerObj = getCurrentPlayerObj();
    Player* opponentObj = getOpponentPlayerObj();
    
    // Check if the link belongs to current player
    if (!currentPlayerObj->hasLink(linkId)) {
        std::cout << "Error: Link " << linkId << " does not belong to current player.\n";
        return false;
    }
    
    // Check if move is valid
    if (!board->canMove(linkId, direction, currentPlayer)) {
        std::cout << "Error: Invalid move.\n";
        return false;
    }
    
    Position currentPos = board->getLinkPosition(linkId);
    Link* movingLink = currentPlayerObj->getLink(linkId);
    
    // Calculate new position
    Position newPos = currentPos;
    if (direction == "up") newPos.row--;
    else if (direction == "down") newPos.row++;
    else if (direction == "left") newPos.col--;
    else if (direction == "right") newPos.col++;
    
    // Handle link boost (double movement)
    if (movingLink->hasBoost()) {
        if (direction == "up") newPos.row--;
        else if (direction == "down") newPos.row++;
        else if (direction == "left") newPos.col--;
        else if (direction == "right") newPos.col++;
    }
    
    // Check if moving off board (download)
    if (board->isOffBoardDownload(newPos, currentPlayer)) {
        handleDownload(movingLink, currentPlayer);
        currentPlayerObj->removeLink(linkId);
        board->moveLink(linkId, direction, currentPlayer);
        checkWinCondition();
        switchTurn();
        return true;
    }
    
    // Check if landing on opponent's server port
    int opponent = (currentPlayer == 1) ? 2 : 1;
    if (board->isServerPort(newPos, opponent)) {
        handleDownload(movingLink, opponent);
        currentPlayerObj->removeLink(linkId);
        board->moveLink(linkId, direction, currentPlayer);
        checkWinCondition();
        switchTurn();
        return true;
    }
    
    // Check for battle
    Link* targetLink = board->getLinkAt(newPos);
    if (targetLink && targetLink->getOwner() != currentPlayer) {
        Link* loser = board->doBattle(movingLink, targetLink);
        
        if (loser == movingLink) {
            // Current player's link lost
            handleDownload(movingLink, opponent);
            currentPlayerObj->removeLink(linkId);
        } else {
            // Opponent's link lost
            handleDownload(targetLink, currentPlayer);
            opponentObj->removeLink(targetLink->getId());
        }
        
        checkWinCondition();
    }
    
    // Check for firewall
    if (board->isFirewall(newPos)) {
        int firewallOwner = board->getFirewallOwner(newPos);
        if (firewallOwner != currentPlayer) {
            movingLink->reveal();
            if (movingLink->getType() == LinkType::Virus) {
                handleDownload(movingLink, currentPlayer);
                currentPlayerObj->removeLink(linkId);
                checkWinCondition();
                switchTurn();
                return true;
            }
        }
    }
    
    // Execute the move
    board->moveLink(linkId, direction, currentPlayer);
    
    switchTurn();
    return true;
}

bool Game::useAbility(int abilityNum, const std::string& target) {
    if (abilityUsedThisTurn) {
        std::cout << "Error: Already used an ability this turn.\n";
        return false;
    }
    
    Player* currentPlayerObj = getCurrentPlayerObj();
    
    if (!currentPlayerObj->useAbility(abilityNum)) {
        std::cout << "Error: Ability not available.\n";
        return false;
    }
    
    auto abilities = currentPlayerObj->getAvailableAbilities();
    if (abilityNum < 1 || abilityNum > static_cast<int>(abilities.size())) {
        return false;
    }
    
    std::string abilityName = abilities[abilityNum - 1];
    bool success = false;
    
    if (abilityName == "LinkBoost") {
        if (!target.empty()) {
            success = doLinkBoost(target[0]);
        }
    } else if (abilityName == "Firewall") {
        std::istringstream iss(target);
        int row, col;
        if (iss >> row >> col) {
            success = doFirewall(row, col);
        }
    } else if (abilityName == "Download") {
        if (!target.empty()) {
            success = doDownload(target[0]);
        }
    } else if (abilityName == "Polarize") {
        if (!target.empty()) {
            success = doPolarize(target[0]);
        }
    } else if (abilityName == "Scan") {
        if (!target.empty()) {
            success = doScan(target[0]);
        }
    }
    
    if (success) {
        abilityUsedThisTurn = true;
    }
    
    return success;
}

bool Game::doLinkBoost(char linkId) {
    Player* currentPlayerObj = getCurrentPlayerObj();
    Link* link = currentPlayerObj->getLink(linkId);
    
    if (!link) {
        std::cout << "Error: Link not found.\n";
        return false;
    }
    
    link->applyBoost();
    std::cout << "Link Boost applied to " << linkId << "\n";
    return true;
}

bool Game::doFirewall(int row, int col) {
    Position pos(row, col);
    
    if (!board->isValidPosition(pos)) {
        std::cout << "Error: Invalid position.\n";
        return false;
    }
    
    if (board->getLinkAt(pos) != nullptr) {
        std::cout << "Error: Position occupied.\n";
        return false;
    }
    
    board->placeFirewall(pos, currentPlayer);
    std::cout << "Firewall placed at (" << row << ", " << col << ")\n";
    return true;
}

bool Game::doDownload(char linkId) {
    Player* opponentObj = getOpponentPlayerObj();
    Link* link = opponentObj->getLink(linkId);
    
    if (!link) {
        std::cout << "Error: Link not found.\n";
        return false;
    }
    
    handleDownload(link, currentPlayer);
    opponentObj->removeLink(linkId);
    
    // Remove from board - link is downloaded directly, no movement needed
    
    checkWinCondition();
    std::cout << "Downloaded " << linkId << "\n";
    return true;
}

bool Game::doPolarize(char linkId) {
    // Can polarize own or opponent's links
    Link* link = nullptr;
    
    if (getCurrentPlayerObj()->hasLink(linkId)) {
        link = getCurrentPlayerObj()->getLink(linkId);
    } else if (getOpponentPlayerObj()->hasLink(linkId)) {
        link = getOpponentPlayerObj()->getLink(linkId);
    }
    
    if (!link) {
        std::cout << "Error: Link not found.\n";
        return false;
    }
    
    link->changeType();
    std::cout << "Polarized " << linkId << "\n";
    return true;
}

bool Game::doScan(char linkId) {
    Player* opponentObj = getOpponentPlayerObj();
    Link* link = opponentObj->getLink(linkId);
    
    if (!link) {
        std::cout << "Error: Link not found.\n";
        return false;
    }
    
    link->reveal();
    std::cout << "Scanned " << linkId << ": " << link->getDisplayString(true) << "\n";
    return true;
}

void Game::displayBoard() {
    Player* currentPlayerObj = getCurrentPlayerObj();
    Player* opponentObj = getOpponentPlayerObj();
    
    std::cout << "Player " << currentPlayer << ":\n";
    std::cout << "Downloaded: " << currentPlayerObj->getDataDownloaded() << "D, "
              << currentPlayerObj->getVirusDownloaded() << "V\n";
    std::cout << "Abilities: " << currentPlayerObj->getAbilitiesRemaining() << "\n";
    std::cout << currentPlayerObj->getLinksDisplayString() << "\n";
    
    std::cout << board->getDisplayString(currentPlayer);
    
    std::cout << "Player " << (3 - currentPlayer) << ":\n";
    std::cout << "Downloaded: " << opponentObj->getDataDownloaded() << "D, "
              << opponentObj->getVirusDownloaded() << "V\n";
    std::cout << "Abilities: " << opponentObj->getAbilitiesRemaining() << "\n";
    
    // Show opponent links as revealed or not
    const char* oppIds = (currentPlayer == 1) ? "ABCDEFGH" : "abcdefgh";
    for (int i = 0; i < 8; ++i) {
        Link* link = opponentObj->getLink(oppIds[i]);
        if (link) {
            std::cout << oppIds[i] << ": " << link->getDisplayString(false) << " ";
        }
    }
    std::cout << "\n";
}

void Game::displayAbilities() {
    Player* currentPlayerObj = getCurrentPlayerObj();
    std::cout << currentPlayerObj->getAbilityDisplayString() << "\n";
}

void Game::checkWinCondition() {
    if (player1->hasWon()) {
        gameOver = true;
        winner = 1;
        std::cout << "Player 1 wins!\n";
    } else if (player1->hasLost()) {
        gameOver = true;
        winner = 2;
        std::cout << "Player 2 wins!\n";
    } else if (player2->hasWon()) {
        gameOver = true;
        winner = 2;
        std::cout << "Player 2 wins!\n";
    } else if (player2->hasLost()) {
        gameOver = true;
        winner = 1;
        std::cout << "Player 1 wins!\n";
    }
}

void Game::handleDownload(Link* link, int downloadingPlayer) {
    Player* downloader = (downloadingPlayer == 1) ? player1.get() : player2.get();
    downloader->downloadLink(link);
}

Position Game::parsePosition(int row, int col) const {
    return Position(row, col);
}

