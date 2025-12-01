#include "player.h"
#include <sstream>
#include <iostream>

// Helper function to parse link order string like "V1D4V3V2D3V4D2D1"
static std::vector<std::pair<LinkType, int>> parseLinkOrder(const std::string& order) {
    std::vector<std::pair<LinkType, int>> result;
    for (size_t i = 0; i < order.length(); i += 2) {
        LinkType type = (order[i] == 'V') ? LinkType::Virus : LinkType::Data;
        int strength = order[i + 1] - '0';
        result.push_back({type, strength});
    }
    return result;
}

// Helper function to parse ability order string like "LFDSP"
static std::vector<std::string> parseAbilityOrder(const std::string& order) {
    std::vector<std::string> result;
    std::map<char, std::string> abilityMap = {
        {'L', "LinkBoost"},
        {'F', "Firewall"},
        {'D', "Download"},
        {'S', "Scan"},
        {'P', "Polarize"}
    };
    
    for (char c : order) {
        if (abilityMap.find(c) != abilityMap.end()) {
            result.push_back(abilityMap[c]);
        }
    }
    return result;
}

Player::Player(int playerNum, const std::string& linkOrder, const std::string& abilityOrder)
    : playerNum{playerNum}, dataDownloaded{0}, virusDownloaded{0} {
    
    auto linkPairs = parseLinkOrder(linkOrder);
    const char* ids = (playerNum == 1) ? "abcdefgh" : "ABCDEFGH";
    
    for (size_t i = 0; i < linkPairs.size() && i < 8; ++i) {
        links[ids[i]] = std::make_unique<Link>(linkPairs[i].first, linkPairs[i].second, ids[i], playerNum);
    }
    
    abilities = parseAbilityOrder(abilityOrder);
    abilitiesUsed.resize(abilities.size(), false);
}

int Player::getPlayerNum() const { return playerNum; }
int Player::getDataDownloaded() const { return dataDownloaded; }
int Player::getVirusDownloaded() const { return virusDownloaded; }

int Player::getAbilitiesRemaining() const {
    int count = 0;
    for (bool used : abilitiesUsed) {
        if (!used) ++count;
    }
    return count;
}

Link* Player::getLink(char id) {
    auto it = links.find(id);
    return (it != links.end()) ? it->second.get() : nullptr;
}

const Link* Player::getLink(char id) const {
    auto it = links.find(id);
    return (it != links.end()) ? it->second.get() : nullptr;
}

bool Player::hasLink(char id) const {
    return links.find(id) != links.end();
}

void Player::removeLink(char id) {
    links.erase(id);
}

void Player::downloadLink(Link* link) {
    if (link->getType() == LinkType::Data) {
        ++dataDownloaded;
    } else {
        ++virusDownloaded;
    }
}

bool Player::hasWon() const {
    return dataDownloaded >= 4;
}

bool Player::hasLost() const {
    return virusDownloaded >= 4;
}

std::vector<std::string> Player::getAvailableAbilities() const {
    return abilities;
}

bool Player::useAbility(int abilityNum) {
    if (abilityNum < 1 || abilityNum > static_cast<int>(abilities.size())) {
        return false;
    }
    if (abilitiesUsed[abilityNum - 1]) {
        return false;
    }
    abilitiesUsed[abilityNum - 1] = true;
    return true;
}

bool Player::isAbilityUsed(int abilityNum) const {
    if (abilityNum < 1 || abilityNum > static_cast<int>(abilities.size())) {
        return true;
    }
    return abilitiesUsed[abilityNum - 1];
}

std::string Player::getAbilityDisplayString() const {
    std::ostringstream oss;
    for (size_t i = 0; i < abilities.size(); ++i) {
        oss << (i + 1) << ": " << abilities[i];
        if (abilitiesUsed[i]) {
            oss << " (used)";
        }
        if (i < abilities.size() - 1) {
            oss << "\n";
        }
    }
    return oss.str();
}

std::string Player::getLinksDisplayString() const {
    std::ostringstream oss;
    for (const auto& pair : links) {
        oss << pair.first << ": " << pair.second->getDisplayString(true) << " ";
    }
    return oss.str();
}

