#include "Game.h"

#include <stdexcept>
#include <vector>
#include <string>

Game::Game(const Map& startMap, Position playerStart, Stats playerStats) : map(startMap), player(playerStart, playerStats)
{
    // Check if the start position is inside the map
    if (!map.inBounds(playerStart))
    {
        throw std::out_of_range("The starting point for the game is not in the map parameters.");
    }

    // Check if the start tile is walkable
    if (!map.isWalkable(playerStart))
    {
        throw std::invalid_argument("The starting point for the game is not walkable.");
    }
}

MoveResult Game::tryToMovePlayer(Direction dir)
{
    if (isOver())
    {
        return MoveResult::Blocked;
    }

    messages.clear();

    // Find where the player currently is
    Position startingPosition = player.getPosition();

    // Work out where they would end up
    Position newPosition = step(startingPosition, dir);

    Monster* target = findMonster(newPosition);

    if (target)
    {
        target->takeDamage(player.getStats().getAttack());
        messages.push_back("You hit the " + target->getName() + " for " + std::to_string(player.getStats().getAttack()) + " damage.");

        if (target->isDead())
        {
            messages.push_back("The " + target->getName() + " dies.");
        }

        removeDeadMonsters();
        takeMonsterTurns();
        return MoveResult::Attacked;
    }

    if (isBlocked(newPosition))
    {
        messages.push_back("You bump into a wall.");
        return MoveResult::Blocked;
    }

    player.setPosition(newPosition);
    takeMonsterTurns();
    return MoveResult::Moved;
}

const Map& Game::getMap() const
{
    return map;
}

const Player& Game::getPlayer() const
{
    return player;
}

void Game::addMonster(const Monster& monster)
{
    if (isBlocked(monster.getPosition()))
    {
        throw std::invalid_argument("Cannot place a monster on a blocked tile.");
    }
    monsters.push_back(monster);
}

const std::vector<Monster>& Game::getMonsters() const
{
    return monsters;
}

const Monster* Game::monsterAt(Position pos) const
{
    for (const Monster& monster : monsters)
    {
        if (monster.getPosition() == pos)
        {
            return &monster;
        }
    }
    return nullptr;
}

Monster* Game::findMonster(Position pos)
{
    for (Monster& monster : monsters)
    {
        if (monster.getPosition() == pos)
        {
            return &monster;
        }
    }
    return nullptr;
}

bool Game::isBlocked(Position pos) const
{
    if (!map.isWalkable(pos))
    {
        return true;
    }
    
    if (player.getPosition() == pos)
    {
        return true;
    }

    if (monsterAt(pos))
    {
        return true;
    }

    return false;
}

void Game::takeMonsterTurns()
{
    Position playerPosition = player.getPosition();

    for (Monster& monster : monsters)
    {
        if (isOver())
        {
            break;
        }
        std::optional<Direction> monsterDirection = directionToward(monster.getPosition(), playerPosition);

        if (!monsterDirection)
        {
            continue;
        }

        Position target = step(monster.getPosition(), *monsterDirection);

        if (target == playerPosition)
        {
            int damage = monster.getStats().getAttack();
            player.takeDamage(damage);
            messages.push_back("The " + monster.getName() + " hits you for " + std::to_string(damage) + " damage.");

            if (player.isDead())
            {
                messages.push_back("You die.");
            }
            continue;
        }

        if (!isBlocked(target))
        {
            monster.setPosition(target);
        }
    }
}

void Game::removeDeadMonsters()
{
    std::erase_if(monsters, [](const Monster& monster) { return monster.isDead(); });
}

bool Game::isOver() const
{
    return player.isDead();
}

const std::vector<std::string>& Game::getMessages() const
{
    return messages;
}
