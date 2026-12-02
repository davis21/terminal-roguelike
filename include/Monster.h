#pragma once

#include "Position.h"
#include "Stats.h"
#include <string>

class Monster
{
private:
    Position position;
    char glyph;
    std::string name;
    Stats stats;

public:
    
    Monster(Position start, char glyph, std::string name, Stats startStats);

    Position getPosition() const;

    char getGlyph() const;

    const std::string& getName() const;

    void setPosition(Position newPosition);

    const Stats& getStats() const;

    bool isDead() const;
    void takeDamage(int damageTaken);
};