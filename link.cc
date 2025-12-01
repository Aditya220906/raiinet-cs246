#include "link.h"

Link::Link(LinkType type, int strength, char id, int owner) 
    : type{type}, strength{strength}, id{id}, revealed{false}, linkBoost{false}, owner{owner} {}

LinkType Link::getType() const { return type; }
int Link::getStrength() const { return strength; }
char Link::getId() const { return id; }
bool Link::isRevealed() const { return revealed; }
bool Link::hasBoost() const { return linkBoost; }
int Link::getOwner() const { return owner; }

void Link::reveal() { revealed = true; }
void Link::applyBoost() { linkBoost = true; }
void Link::removeBoost() { linkBoost = false; }

void Link::changeType() {
    if (type == LinkType::Virus) {
        type = LinkType::Data;
    } else {
        type = LinkType::Virus;
    }
}

std::string Link::getDisplayString(bool forOwner) const {
    if (forOwner) {
        std::string typeStr = (type == LinkType::Virus) ? "V" : "D";
        return typeStr + std::to_string(strength);
    } else {
        if (revealed) {
            std::string typeStr = (type == LinkType::Virus) ? "V" : "D";
            return typeStr + std::to_string(strength);
        } else {
            return "?";
        }
    }
}

