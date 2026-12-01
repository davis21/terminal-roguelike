#pragma once

class Stats
{
private:
    int health;
    int maxHealth;
    int attack;

public:
    Stats(int maxHealth, int attack);

    bool isDead() const;
    void takeDamage(int damageTaken);

    int getHealth() const;
    int getMaxHealth() const;
    int getAttack() const;
};