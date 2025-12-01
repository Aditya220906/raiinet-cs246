#ifndef LINK_H
#define LINK_H

#include <string>

enum class LinkType { Virus, Data };

class Link {
    LinkType type;
    int strength;  // 1-4
    char id;       // 'a'-'h' for player 1, 'A'-'H' for player 2
    bool revealed; // Whether this link has been revealed to opponent
    bool linkBoost; // Whether this link has link boost ability
    int owner;     // 1 or 2

public:
    Link(LinkType type, int strength, char id, int owner);
    virtual ~Link() = default;
    
    LinkType getType() const;
    int getStrength() const;
    char getId() const;
    bool isRevealed() const;
    bool hasBoost() const;
    int getOwner() const;
    
    void reveal();
    void applyBoost();
    void removeBoost();
    
    // Change type (for Polarize ability)
    void changeType();
    
    std::string getDisplayString(bool forOwner) const;
};

#endif

