#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include <string>
#include <vector>

#include "Game.h"
#include "Map.h"
#include "Monster.h"
#include "Stats.h"

namespace
{
    // A 5x5 map: walls around the border, floor inside.
    //   #####
    //   #...#
    //   #...#
    //   #...#
    //   #####
    Map makeRoomMap()
    {
        Map map(5, 5);
        for (int y = 1; y <= 3; ++y) {
            for (int x = 1; x <= 3; ++x) {
                map.setFloor({x, y});
            }
        }
        return map;
    }

    // 3 HP, 1 attack: dies to a single default player hit (5 attack).
    Monster makeGoblin(Position pos)
    {
        return Monster(pos, 'g', "goblin", Stats(3, 1));
    }

    // 8 HP, 3 attack: survives one default player hit.
    Monster makeOrc(Position pos)
    {
        return Monster(pos, 'o', "orc", Stats(8, 3));
    }
}

// ---------------------------------------------------------------------------
// Construction
// ---------------------------------------------------------------------------

TEST_CASE("The player starts at the given position", "[game]")
{
    Game game(makeRoomMap(), Position{2, 2});

    REQUIRE(game.getPlayer().getPosition() == Position{2, 2});
}

TEST_CASE("Starting on a wall throws invalid_argument", "[game]")
{
    REQUIRE_THROWS_AS(Game(makeRoomMap(), Position{0, 0}), std::invalid_argument);
}

TEST_CASE("Starting outside the map throws out_of_range", "[game]")
{
    REQUIRE_THROWS_AS(Game(makeRoomMap(), Position{10, 10}), std::out_of_range);
}

TEST_CASE("getMap exposes the map the game was built with", "[game]")
{
    Game game(makeRoomMap(), Position{2, 2});

    CHECK(game.getMap().getWidth() == 5);
    CHECK(game.getMap().isWalkable({2, 2}));
    CHECK_FALSE(game.getMap().isWalkable({0, 0}));
}

TEST_CASE("A game created without stats gives the player the default stats", "[game][stats]")
{
    Game game(makeRoomMap(), Position{2, 2});

    CHECK(game.getPlayer().getStats().getHealth() == 20);
    CHECK(game.getPlayer().getStats().getAttack() == 5);
}

TEST_CASE("A game can be created with custom player stats", "[game][stats]")
{
    Game game(makeRoomMap(), Position{2, 2}, Stats(50, 10));

    CHECK(game.getPlayer().getStats().getHealth() == 50);
    CHECK(game.getPlayer().getStats().getAttack() == 10);
}

// ---------------------------------------------------------------------------
// Player movement
// ---------------------------------------------------------------------------

TEST_CASE("Moving into a floor tile returns Moved and moves the player", "[game]")
{
    Game game(makeRoomMap(), Position{2, 2});

    MoveResult result = game.tryToMovePlayer(Direction::Up);

    REQUIRE(result == MoveResult::Moved);
    REQUIRE(game.getPlayer().getPosition() == Position{2, 1});
}

TEST_CASE("Moving into a wall returns Blocked and the player stays put", "[game]")
{
    Game game(makeRoomMap(), Position{1, 1});

    MoveResult result = game.tryToMovePlayer(Direction::Left);   // (0, 1) is a wall

    REQUIRE(result == MoveResult::Blocked);
    REQUIRE(game.getPlayer().getPosition() == Position{1, 1});
}

TEST_CASE("Moving off the edge of the map returns Blocked", "[game]")
{
    // A floor tile on the left edge, so the only thing stopping
    // the player is the edge of the map itself.
    Map map(5, 5);
    map.setFloor({0, 2});
    map.setFloor({1, 2});
    Game game(map, Position{0, 2});

    MoveResult result = game.tryToMovePlayer(Direction::Left);   // (-1, 2) is off the map

    REQUIRE(result == MoveResult::Blocked);
    REQUIRE(game.getPlayer().getPosition() == Position{0, 2});
}

TEST_CASE("Several moves in a row follow the map", "[game]")
{
    Game game(makeRoomMap(), Position{1, 1});

    CHECK(game.tryToMovePlayer(Direction::Right) == MoveResult::Moved);     // (2, 1)
    CHECK(game.tryToMovePlayer(Direction::Right) == MoveResult::Moved);     // (3, 1)
    CHECK(game.tryToMovePlayer(Direction::Right) == MoveResult::Blocked);   // (4, 1) is a wall
    CHECK(game.tryToMovePlayer(Direction::Down) == MoveResult::Moved);      // (3, 2)

    REQUIRE(game.getPlayer().getPosition() == Position{3, 2});
}

// ---------------------------------------------------------------------------
// Adding and finding monsters
// ---------------------------------------------------------------------------

TEST_CASE("A new game has no monsters", "[game][monster]")
{
    Game game(makeRoomMap(), Position{2, 2});

    REQUIRE(game.getMonsters().empty());
}

TEST_CASE("addMonster adds the monster to the game", "[game][monster]")
{
    Game game(makeRoomMap(), Position{1, 1});

    game.addMonster(makeGoblin(Position{3, 3}));

    REQUIRE(game.getMonsters().size() == 1);
    CHECK(game.getMonsters()[0].getName() == "goblin");
    CHECK(game.getMonsters()[0].getPosition() == Position{3, 3});
}

TEST_CASE("Monsters added to the game keep their stats", "[game][monster][stats]")
{
    Game game(makeRoomMap(), Position{1, 1});
    game.addMonster(makeOrc(Position{3, 3}));

    const Monster* orc = game.monsterAt(Position{3, 3});

    REQUIRE(orc != nullptr);
    CHECK(orc->getStats().getHealth() == 8);
    CHECK(orc->getStats().getAttack() == 3);
}

TEST_CASE("monsterAt finds a monster at its position", "[game][monster]")
{
    Game game(makeRoomMap(), Position{1, 1});
    game.addMonster(makeGoblin(Position{3, 2}));

    const Monster* found = game.monsterAt(Position{3, 2});

    REQUIRE(found != nullptr);
    CHECK(found->getName() == "goblin");
}

TEST_CASE("monsterAt returns nullptr where there is no monster", "[game][monster]")
{
    Game game(makeRoomMap(), Position{1, 1});
    game.addMonster(makeGoblin(Position{3, 2}));

    CHECK(game.monsterAt(Position{2, 2}) == nullptr);   // empty floor
    CHECK(game.monsterAt(Position{0, 0}) == nullptr);   // wall
    CHECK(game.monsterAt(Position{1, 1}) == nullptr);   // the player's tile
}

TEST_CASE("monsterAt tells multiple monsters apart", "[game][monster]")
{
    Game game(makeRoomMap(), Position{1, 1});
    game.addMonster(makeGoblin(Position{3, 1}));
    game.addMonster(makeOrc(Position{3, 3}));

    const Monster* goblin = game.monsterAt(Position{3, 1});
    const Monster* orc = game.monsterAt(Position{3, 3});

    REQUIRE(goblin != nullptr);
    REQUIRE(orc != nullptr);
    CHECK(goblin->getName() == "goblin");
    CHECK(orc->getName() == "orc");
}

TEST_CASE("addMonster rejects a monster placed in a wall", "[game][monster]")
{
    Game game(makeRoomMap(), Position{1, 1});

    REQUIRE_THROWS_AS(game.addMonster(makeGoblin(Position{0, 0})), std::invalid_argument);
    CHECK(game.getMonsters().empty());
}

TEST_CASE("addMonster rejects a monster placed on the player", "[game][monster]")
{
    Game game(makeRoomMap(), Position{2, 2});

    REQUIRE_THROWS_AS(game.addMonster(makeGoblin(Position{2, 2})), std::invalid_argument);
    CHECK(game.getMonsters().empty());
}

TEST_CASE("addMonster rejects a monster placed on another monster", "[game][monster]")
{
    Game game(makeRoomMap(), Position{1, 1});
    game.addMonster(makeGoblin(Position{3, 3}));

    REQUIRE_THROWS_AS(game.addMonster(makeOrc(Position{3, 3})), std::invalid_argument);
    CHECK(game.getMonsters().size() == 1);
}

// ---------------------------------------------------------------------------
// Monster turns (AI)
// ---------------------------------------------------------------------------

TEST_CASE("A monster steps toward the player after the player moves", "[game][monster][ai]")
{
    Game game(makeRoomMap(), Position{1, 1});
    game.addMonster(makeGoblin(Position{3, 3}));

    game.tryToMovePlayer(Direction::Right);   // player -> (2, 1)

    // From (3, 3) to (2, 1): 1 left, 2 up. Vertical is farther, so it steps up.
    REQUIRE(game.getMonsters()[0].getPosition() == Position{3, 2});
}

TEST_CASE("Monsters do not move when the player bumps into a wall", "[game][monster][ai]")
{
    Game game(makeRoomMap(), Position{1, 1});
    game.addMonster(makeGoblin(Position{3, 3}));

    MoveResult result = game.tryToMovePlayer(Direction::Left);   // (0, 1) is a wall

    REQUIRE(result == MoveResult::Blocked);
    REQUIRE(game.getMonsters()[0].getPosition() == Position{3, 3});
}

TEST_CASE("A monster does not walk through walls", "[game][monster][ai]")
{
    Game game(Map::fromLayout({
        "#######",
        "#..#..#",
        "#######",
    }), Position{1, 1});
    game.addMonster(makeGoblin(Position{4, 1}));

    game.tryToMovePlayer(Direction::Right);   // player -> (2, 1)

    // The goblin wants to go left, but (3, 1) is a wall.
    REQUIRE(game.getMonsters()[0].getPosition() == Position{4, 1});
}

TEST_CASE("Monsters in a line follow each other without sharing a tile", "[game][monster][ai]")
{
    Game game(Map::fromLayout({
        "#######",
        "#.....#",
        "#######",
    }), Position{1, 1});
    game.addMonster(Monster(Position{4, 1}, 'g', "front goblin", Stats(3, 1)));
    game.addMonster(Monster(Position{5, 1}, 'g', "back goblin", Stats(3, 1)));

    game.tryToMovePlayer(Direction::Right);   // player -> (2, 1)

    // Monsters move in the order they were added. The front goblin moves
    // first and frees its tile, so the back goblin can step into it.
    CHECK(game.getMonsters()[0].getPosition() == Position{3, 1});
    CHECK(game.getMonsters()[1].getPosition() == Position{4, 1});
}

// ---------------------------------------------------------------------------
// Combat: the player attacks
// ---------------------------------------------------------------------------

TEST_CASE("Walking into a monster attacks it instead of moving", "[game][combat]")
{
    Game game(makeRoomMap(), Position{1, 1});
    game.addMonster(makeOrc(Position{2, 1}));

    MoveResult result = game.tryToMovePlayer(Direction::Right);

    REQUIRE(result == MoveResult::Attacked);
    CHECK(game.getPlayer().getPosition() == Position{1, 1});

    const Monster* orc = game.monsterAt(Position{2, 1});
    REQUIRE(orc != nullptr);
    CHECK(orc->getStats().getHealth() == 3);   // 8 - 5
}

TEST_CASE("Damage uses the player's attack stat", "[game][combat]")
{
    Game game(makeRoomMap(), Position{1, 1}, Stats(20, 1));
    game.addMonster(makeGoblin(Position{2, 1}));

    game.tryToMovePlayer(Direction::Right);

    const Monster* goblin = game.monsterAt(Position{2, 1});
    REQUIRE(goblin != nullptr);
    CHECK(goblin->getStats().getHealth() == 2);   // 3 - 1
}

TEST_CASE("A monster killed by the player is removed from the game", "[game][combat]")
{
    Game game(makeRoomMap(), Position{1, 1});
    game.addMonster(makeGoblin(Position{2, 1}));   // 3 HP, player hits for 5

    MoveResult result = game.tryToMovePlayer(Direction::Right);

    CHECK(result == MoveResult::Attacked);
    CHECK(game.getMonsters().empty());
    CHECK(game.monsterAt(Position{2, 1}) == nullptr);
}

TEST_CASE("The player can walk into the tile after killing its monster", "[game][combat]")
{
    Game game(makeRoomMap(), Position{1, 1});
    game.addMonster(makeGoblin(Position{2, 1}));

    game.tryToMovePlayer(Direction::Right);                         // kills the goblin
    MoveResult result = game.tryToMovePlayer(Direction::Right);     // now an empty floor

    CHECK(result == MoveResult::Moved);
    CHECK(game.getPlayer().getPosition() == Position{2, 1});
}

TEST_CASE("A tougher monster takes several hits to kill", "[game][combat]")
{
    Game game(makeRoomMap(), Position{1, 1});
    game.addMonster(makeOrc(Position{2, 1}));

    game.tryToMovePlayer(Direction::Right);   // 8 -> 3
    REQUIRE(game.getMonsters().size() == 1);

    game.tryToMovePlayer(Direction::Right);   // 3 -> 0, removed
    CHECK(game.getMonsters().empty());
}

TEST_CASE("Only the dead monster is removed", "[game][combat]")
{
    Game game(makeRoomMap(), Position{1, 1});
    game.addMonster(makeGoblin(Position{2, 1}));   // will die
    game.addMonster(makeOrc(Position{3, 3}));

    game.tryToMovePlayer(Direction::Right);

    REQUIRE(game.getMonsters().size() == 1);
    CHECK(game.getMonsters()[0].getName() == "orc");
}

TEST_CASE("Attacking uses a turn, so other monsters move", "[game][combat][ai]")
{
    Game game(makeRoomMap(), Position{1, 1});
    game.addMonster(makeOrc(Position{2, 1}));      // survives the hit
    game.addMonster(makeGoblin(Position{3, 3}));

    game.tryToMovePlayer(Direction::Right);        // attack the orc

    // Goblin at (3, 3) heading for (1, 1): 2 left, 2 up, a tie, so it goes left.
    const Monster* goblin = game.monsterAt(Position{2, 3});
    REQUIRE(goblin != nullptr);
    CHECK(goblin->getName() == "goblin");
}

// ---------------------------------------------------------------------------
// Combat: monsters attack
// ---------------------------------------------------------------------------

TEST_CASE("A monster next to the player attacks instead of moving", "[game][combat][ai]")
{
    Game game(makeRoomMap(), Position{1, 2});
    game.addMonster(makeGoblin(Position{3, 2}));

    game.tryToMovePlayer(Direction::Right);   // player -> (2, 2), next to the goblin

    CHECK(game.getPlayer().getStats().getHealth() == 19);   // 20 - 1
    CHECK(game.getMonsters()[0].getPosition() == Position{3, 2});
}

TEST_CASE("Monster damage uses the monster's attack stat", "[game][combat]")
{
    Game game(makeRoomMap(), Position{1, 2});
    game.addMonster(makeOrc(Position{3, 2}));

    game.tryToMovePlayer(Direction::Right);   // player -> (2, 2)

    REQUIRE(game.getPlayer().getStats().getHealth() == 17);   // 20 - 3
}

TEST_CASE("Every monster next to the player attacks", "[game][combat]")
{
    Game game(makeRoomMap(), Position{2, 1});
    game.addMonster(makeGoblin(Position{1, 2}));
    game.addMonster(makeOrc(Position{3, 2}));

    game.tryToMovePlayer(Direction::Down);    // player -> (2, 2), between both

    REQUIRE(game.getPlayer().getStats().getHealth() == 16);   // 20 - 1 - 3
}

TEST_CASE("A monster that survives the player's attack hits back", "[game][combat]")
{
    Game game(makeRoomMap(), Position{1, 1});
    game.addMonster(makeOrc(Position{2, 1}));

    game.tryToMovePlayer(Direction::Right);   // orc 8 -> 3, then the orc attacks

    REQUIRE(game.getPlayer().getStats().getHealth() == 17);   // 20 - 3
}

TEST_CASE("A monster killed by the player does not attack", "[game][combat]")
{
    Game game(makeRoomMap(), Position{1, 1});
    game.addMonster(makeGoblin(Position{2, 1}));

    game.tryToMovePlayer(Direction::Right);   // kills the goblin

    REQUIRE(game.getPlayer().getStats().getHealth() == 20);
}

// ---------------------------------------------------------------------------
// Game over
// ---------------------------------------------------------------------------

TEST_CASE("A new game is not over", "[game][gameover]")
{
    Game game(makeRoomMap(), Position{2, 2});

    REQUIRE_FALSE(game.isOver());
}

TEST_CASE("The game is over when the player dies", "[game][gameover]")
{
    Game game(makeRoomMap(), Position{1, 1}, Stats(3, 5));
    game.addMonster(makeOrc(Position{3, 1}));

    game.tryToMovePlayer(Direction::Right);   // player -> (2, 1), orc hits for 3

    CHECK(game.getPlayer().getStats().getHealth() == 0);
    CHECK(game.isOver());
}

TEST_CASE("Monsters stop acting once the player is dead", "[game][gameover][ai]")
{
    Game game(makeRoomMap(), Position{2, 1}, Stats(1, 5));
    game.addMonster(makeGoblin(Position{1, 2}));   // acts first, kills the player
    game.addMonster(makeGoblin(Position{3, 3}));   // would step left if it got a turn

    game.tryToMovePlayer(Direction::Down);         // player -> (2, 2)

    REQUIRE(game.isOver());
    CHECK(game.getMonsters()[1].getPosition() == Position{3, 3});
}

TEST_CASE("The player cannot act after the game is over", "[game][gameover]")
{
    Game game(makeRoomMap(), Position{1, 1}, Stats(3, 5));
    game.addMonster(makeOrc(Position{3, 1}));
    game.tryToMovePlayer(Direction::Right);        // player dies at (2, 1)
    REQUIRE(game.isOver());

    MoveResult result = game.tryToMovePlayer(Direction::Down);

    CHECK(result == MoveResult::Blocked);
    CHECK(game.getPlayer().getPosition() == Position{2, 1});
}

// ---------------------------------------------------------------------------
// Message log
// ---------------------------------------------------------------------------

TEST_CASE("A new game has no messages", "[game][messages]")
{
    Game game(makeRoomMap(), Position{2, 2});

    REQUIRE(game.getMessages().empty());
}

TEST_CASE("Moving into an empty tile adds no messages", "[game][messages]")
{
    Game game(makeRoomMap(), Position{2, 2});

    game.tryToMovePlayer(Direction::Up);

    REQUIRE(game.getMessages().empty());
}

TEST_CASE("Bumping into a wall adds a message", "[game][messages]")
{
    Game game(makeRoomMap(), Position{1, 1});

    game.tryToMovePlayer(Direction::Left);

    REQUIRE(game.getMessages() == std::vector<std::string>{
        "You bump into a wall.",
    });
}

TEST_CASE("Attacking a monster that survives logs both attacks in order", "[game][messages][combat]")
{
    Game game(makeRoomMap(), Position{1, 1});
    game.addMonster(makeOrc(Position{2, 1}));

    game.tryToMovePlayer(Direction::Right);

    REQUIRE(game.getMessages() == std::vector<std::string>{
        "You hit the orc for 5 damage.",
        "The orc hits you for 3 damage.",
    });
}

TEST_CASE("Killing a monster logs the hit and the death", "[game][messages][combat]")
{
    Game game(makeRoomMap(), Position{1, 1});
    game.addMonster(makeGoblin(Position{2, 1}));

    game.tryToMovePlayer(Direction::Right);

    REQUIRE(game.getMessages() == std::vector<std::string>{
        "You hit the goblin for 5 damage.",
        "The goblin dies.",
    });
}

TEST_CASE("A monster attack after a move is logged", "[game][messages][combat]")
{
    Game game(makeRoomMap(), Position{1, 2});
    game.addMonster(makeGoblin(Position{3, 2}));

    game.tryToMovePlayer(Direction::Right);

    REQUIRE(game.getMessages() == std::vector<std::string>{
        "The goblin hits you for 1 damage.",
    });
}

TEST_CASE("Several monster attacks are logged in turn order", "[game][messages][combat]")
{
    Game game(makeRoomMap(), Position{2, 1});
    game.addMonster(makeGoblin(Position{1, 2}));
    game.addMonster(makeOrc(Position{3, 2}));

    game.tryToMovePlayer(Direction::Down);

    REQUIRE(game.getMessages() == std::vector<std::string>{
        "The goblin hits you for 1 damage.",
        "The orc hits you for 3 damage.",
    });
}

TEST_CASE("The log only holds the most recent action", "[game][messages]")
{
    Game game(makeRoomMap(), Position{1, 1});

    game.tryToMovePlayer(Direction::Left);    // bump: one message
    game.tryToMovePlayer(Direction::Right);   // move: no messages

    REQUIRE(game.getMessages().empty());
}

TEST_CASE("The player's death is logged after the killing blow", "[game][messages][gameover]")
{
    Game game(makeRoomMap(), Position{1, 1}, Stats(3, 5));
    game.addMonster(makeOrc(Position{3, 1}));

    game.tryToMovePlayer(Direction::Right);

    REQUIRE(game.getMessages() == std::vector<std::string>{
        "The orc hits you for 3 damage.",
        "You die.",
    });
}

TEST_CASE("The log is unchanged by input after the game is over", "[game][messages][gameover]")
{
    Game game(makeRoomMap(), Position{1, 1}, Stats(3, 5));
    game.addMonster(makeOrc(Position{3, 1}));
    game.tryToMovePlayer(Direction::Right);
    REQUIRE(game.isOver());

    game.tryToMovePlayer(Direction::Down);

    REQUIRE(game.getMessages() == std::vector<std::string>{
        "The orc hits you for 3 damage.",
        "You die.",
    });
}