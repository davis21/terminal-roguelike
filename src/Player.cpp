#include "Player.h"

Player::Player(Position start, Stats startStats) : playerPos(start), stats(startStats) {}

Position Player::getPosition() const
{
    return playerPos;
}

void Player::setPosition(Position position)
{
    playerPos = position;
}

const Stats& Player::getStats() const
{
    return stats;
}

bool Player::isDead() const
{
    return stats.isDead();
}

void Player::takeDamage(int damageTaken)
{
    stats.takeDamage(damageTaken);
}