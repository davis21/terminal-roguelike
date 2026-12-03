#include "Game.h"

#include <stdexcept>
#include <vector>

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
    if (player.isDead())
    {
        return MoveResult::Blocked;
    }
    // Find where the player currently is
    Position startingPosition = player.getPosition();

    // Work out where they would end up
    Position newPosition = step(startingPosition, dir);

    Monster* target = findMonster(newPosition);

    if (target)
    {
        target->takeDamage(player.getStats().getAttack());
        removeDeadMonsters();
        takeMonsterTurns();
        return MoveResult::Attacked;
    }

    if (isBlocked(newPosition))
    {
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

        if (target == player.getPosition())
        {
            player.takeDamage(monster.getStats().getAttack());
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
    if (player.isDead())
    {
        return true;
    }
    return false;
}