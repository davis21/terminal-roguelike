#pragma once

#include "Position.h"
#include "Stats.h"

class Player
{
private:
    Position playerPos;
    Stats stats;

public:
    // Constructor that takes the starting position of the player
    explicit Player(Position start, Stats startStats);

    // Function that gets the position
    Position getPosition() const;

    // Function that sets the position
    void setPosition(Position position);

    const Stats& getStats() const;

    bool isDead() const;
    void takeDamage(int damageTaken);
};