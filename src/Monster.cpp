#include "Monster.h"

// Initialize constructor using a initializer list
Monster::Monster(Position start, char glyph, std::string name, Stats startStats) : position(start), glyph(glyph), name(std::move(name)), stats(startStats) {}

Position Monster::getPosition() const
{
    return position;
}

char Monster::getGlyph() const
{
    return glyph;
}

const std::string& Monster::getName() const
{
    return name;
}

void Monster::setPosition(Position newPosition)
{
    position = newPosition;
}

const Stats& Monster::getStats() const
{
    return stats;
}

bool Monster::isDead() const
{
    return stats.isDead();
}

void Monster::takeDamage(int damageTaken)
{
    stats.takeDamage(damageTaken);
}