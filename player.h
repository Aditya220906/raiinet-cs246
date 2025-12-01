#ifndef PLAYER_H
#define PLAYER_H

#include "link.h"
#include <vector>
#include <map>
#include <string>
#include <memory>

class Player {
    int playerNum;  // 1 or 2
    std::map<char, std::unique_ptr<Link>> links;  // Links owned by this player
    int dataDownloaded;
    int virusDownloaded;
    std::vector<std::string> abilities;  // Available ability names
    std::vector<bool> abilitiesUsed;     // Track which abilities have been used
    
public:
    Player(int playerNum, const std::string& linkOrder, const std::string& abilityOrder);
    ~Player() = default;
    
    int getPlayerNum() const;
    int getDataDownloaded() const;
    int getVirusDownloaded() const;
    int getAbilitiesRemaining() const;
    
    Link* getLink(char id);
    const Link* getLink(char id) const;
    bool hasLink(char id) const;
    
    void removeLink(char id);
    void downloadLink(Link* link);
    
    bool hasWon() const;
    bool hasLost() const;
    
    std::vector<std::string> getAvailableAbilities() const;
    bool useAbility(int abilityNum);
    bool isAbilityUsed(int abilityNum) const;
    
    std::string getAbilityDisplayString() const;
    std::string getLinksDisplayString() const;
};

#endif

