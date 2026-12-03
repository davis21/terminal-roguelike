#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include "Game.h"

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

    Monster makeGoblin(Position pos)
    {
        return Monster(pos, 'g', "goblin", Stats(3, 1));
    }
    
    Monster makeOrc(Position pos)
    {
        return Monster(pos, 'o', "orc", Stats(3, 1));
    }
}

TEST_CASE("The player starts at the given position", "[game]")
{
    Game game(makeRoomMap(), Position{2, 2});

    REQUIRE(game.getPlayer().getPosition() == Position{2, 2});
}

TEST_CASE("Moving into a floor tile succeeds and moves the player", "[game]")
{
    Game game(makeRoomMap(), Position{2, 2});

    bool moved = game.tryToMovePlayer(Direction::Up);

    REQUIRE(moved);
    REQUIRE(game.getPlayer().getPosition() == Position{2, 1});
}

TEST_CASE("Moving into a wall fails and the player stays put", "[game]")
{
    Game game(makeRoomMap(), Position{1, 1});

    bool moved = game.tryToMovePlayer(Direction::Left);   // (0, 1) is a wall

    REQUIRE_FALSE(moved);
    REQUIRE(game.getPlayer().getPosition() == Position{1, 1});
}

TEST_CASE("Moving off the edge of the map is blocked", "[game]")
{
    // A floor tile on the left edge, so the only thing stopping
    // the player is the edge of the map itself.
    Map map(5, 5);
    map.setFloor({0, 2});
    map.setFloor({1, 2});
    Game game(map, Position{0, 2});

    bool moved = game.tryToMovePlayer(Direction::Left);   // (-1, 2) is off the map

    REQUIRE_FALSE(moved);
    REQUIRE(game.getPlayer().getPosition() == Position{0, 2});
}

TEST_CASE("Several moves in a row follow the map", "[game]")
{
    Game game(makeRoomMap(), Position{1, 1});

    CHECK(game.tryToMovePlayer(Direction::Right));        // (2, 1)
    CHECK(game.tryToMovePlayer(Direction::Right));        // (3, 1)
    CHECK_FALSE(game.tryToMovePlayer(Direction::Right));  // (4, 1) is a wall
    CHECK(game.tryToMovePlayer(Direction::Down));         // (3, 2)

    REQUIRE(game.getPlayer().getPosition() == Position{3, 2});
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

    REQUIRE_THROWS_AS(game.addMonster(makeGoblin(Position{0, 0})),
                      std::invalid_argument);
    CHECK(game.getMonsters().empty());
}

TEST_CASE("addMonster rejects a monster placed on the player", "[game][monster]")
{
    Game game(makeRoomMap(), Position{2, 2});

    REQUIRE_THROWS_AS(game.addMonster(makeGoblin(Position{2, 2})),
                      std::invalid_argument);
    CHECK(game.getMonsters().empty());
}

TEST_CASE("addMonster rejects a monster placed on another monster", "[game][monster]")
{
    Game game(makeRoomMap(), Position{1, 1});
    game.addMonster(makeGoblin(Position{3, 3}));

    REQUIRE_THROWS_AS(game.addMonster(makeGoblin(Position{3, 3})),
                      std::invalid_argument);
    CHECK(game.getMonsters().size() == 1);
}

TEST_CASE("The player cannot walk into a monster", "[game][monster]")
{
    Game game(makeRoomMap(), Position{1, 1});
    game.addMonster(makeGoblin(Position{2, 1}));

    bool moved = game.tryToMovePlayer(Direction::Right);   // (2, 1) has the goblin

    REQUIRE_FALSE(moved);
    REQUIRE(game.getPlayer().getPosition() == Position{1, 1});
}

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

    bool moved = game.tryToMovePlayer(Direction::Left);   // (0, 1) is a wall

    REQUIRE_FALSE(moved);
    REQUIRE(game.getMonsters()[0].getPosition() == Position{3, 3});
}

TEST_CASE("A monster next to the player stays put instead of moving onto them", "[game][monster][ai]")
{
    Game game(makeRoomMap(), Position{1, 2});
    game.addMonster(makeGoblin(Position{3, 2}));

    game.tryToMovePlayer(Direction::Right);   // player -> (2, 2), right next to the goblin

    CHECK(game.getPlayer().getPosition() == Position{2, 2});
    CHECK(game.getMonsters()[0].getPosition() == Position{3, 2});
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
    game.addMonster(makeGoblin(Position{4, 1}));
    game.addMonster(makeGoblin(Position{5, 1}));

    game.tryToMovePlayer(Direction::Right);   // player -> (2, 1)

    // Monsters move in the order they were added. The front goblin moves
    // first and frees its tile, so the back goblin can step into it.
    CHECK(game.getMonsters()[0].getPosition() == Position{3, 1});
    CHECK(game.getMonsters()[1].getPosition() == Position{4, 1});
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

TEST_CASE("Monsters added to the game keep their stats", "[game][stats]")
{
    Game game(makeRoomMap(), Position{1, 1});
    game.addMonster(Monster(Position{3, 3}, 'o', "orc", Stats(8, 3)));

    const Monster* orc = game.monsterAt(Position{3, 3});

    REQUIRE(orc != nullptr);
    CHECK(orc->getStats().getHealth() == 8);
    CHECK(orc->getStats().getAttack() == 3);
}