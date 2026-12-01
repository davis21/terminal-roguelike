#include "Stats.h"

#include <algorithm>
#include <stdexcept>

Stats::Stats(int maxHealth, int attack) : health(maxHealth), maxHealth(maxHealth), attack(attack)
{
    if (maxHealth <= 0)
    {
        throw std::invalid_argument("Max health cannot be less than or equal to 0. You must pass a vigor check!");
    }

    if (attack < 0)
    {
        throw std::invalid_argument("The attack cannot be less than 0. No throwing pillows!");
    }
}

bool Stats::isDead() const
{
    return health <= 0;
}

void Stats::takeDamage(int damageTaken)
{
    // Ignore zero or negative damage; healing is a separate action.
    if (damageTaken <= 0)
    {
        return;
    }

    // Clamp the health so that if health goes below 0 after calculations, it sets the health to 0
    health = std::max(0, health - damageTaken);        
}

int Stats::getHealth() const
{
    return health;
}

int Stats::getMaxHealth() const
{
    return maxHealth;
}
    
int Stats::getAttack() const
{
    return attack;
}