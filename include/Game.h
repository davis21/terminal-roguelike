#pragma once

#include "Map.h"
#include "Player.h"
#include "Position.h"
#include "Monster.h"

#include <vector>

enum class MoveResult { Moved, Blocked, Attacked };

class Game
{
private:
    Map map;
    Player player;
    std::vector<Monster> monsters;
    std::vector<std::string> messages;

    bool isBlocked(Position pos) const;
    Monster* findMonster(Position pos);
    void removeDeadMonsters();

public:
    Game(const Map& startMap, Position playerStart, Stats playerStats = Stats(20, 5));

    MoveResult tryToMovePlayer(Direction dir);

    const Map& getMap() const;
    const Player& getPlayer() const;

    void addMonster(const Monster& monster);
    const std::vector<Monster>& getMonsters() const;
    const Monster* monsterAt(Position pos) const;

    void takeMonsterTurns();

    bool isOver() const;
    const std::vector<std::string>& getMessages() const;
};