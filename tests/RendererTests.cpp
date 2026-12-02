#include <catch2/catch_test_macros.hpp>
#include <sstream>
#include <string>
#include <vector>

#include "Game.h"
#include "Map.h"
#include "Renderer.h"

namespace
{
    std::string renderToString(const Game& game)
    {
        std::ostringstream out;
        render(game, out);
        return out.str();
    }
}

TEST_CASE("Renderer draws walls, floors, and the player", "[renderer]")
{
    Game game(Map::fromLayout({
        "#####",
        "#...#",
        "#####",
    }), Position{2, 1});

    REQUIRE(renderToString(game) ==
        "#####\n"
        "#.@.#\n"
        "#####\n");
}

TEST_CASE("Renderer puts the player in the right row and column on a non-square map", "[renderer]")
{
    Game game(Map::fromLayout({
        "######",
        "#....#",
        "#....#",
        "######",
    }), Position{4, 2});

    REQUIRE(renderToString(game) ==
        "######\n"
        "#....#\n"
        "#...@#\n"
        "######\n");
}

TEST_CASE("Renderer shows the player's new position after a move", "[renderer]")
{
    Game game(Map::fromLayout({
        "#####",
        "#...#",
        "#####",
    }), Position{1, 1});

    game.tryToMovePlayer(Direction::Right);

    REQUIRE(renderToString(game) ==
        "#####\n"
        "#.@.#\n"
        "#####\n");
}

TEST_CASE("Renderer draws a monster's glyph at its position", "[renderer][monster]")
{
    Game game(Map::fromLayout({
        "#####",
        "#...#",
        "#####",
    }), Position{1, 1});
    game.addMonster(Monster(Position{3, 1}, 'g', "goblin", Stats(10, 2)));

    REQUIRE(renderToString(game) ==
        "#####\n"
        "#@.g#\n"
        "#####\n");
}

TEST_CASE("Renderer draws each monster with its own glyph", "[renderer][monster]")
{
    Game game(Map::fromLayout({
        "######",
        "#....#",
        "#....#",
        "######",
    }), Position{1, 1});
    game.addMonster(Monster(Position{4, 1}, 'g', "goblin", Stats(10, 2)));
    game.addMonster(Monster(Position{2, 2}, 'o', "orc", Stats(10, 2)));

    REQUIRE(renderToString(game) ==
        "######\n"
        "#@..g#\n"
        "#.o..#\n"
        "######\n");
}

TEST_CASE("Renderer shows monsters where they moved to", "[renderer][monster]")
{
    Game game(Map::fromLayout({
        "#####",
        "#...#",
        "#...#",
        "#...#",
        "#####",
    }), Position{1, 1});
    game.addMonster(Monster(Position{3, 3}, 'g', "goblin", Stats(10, 2)));

    game.tryToMovePlayer(Direction::Right);   // player -> (2, 1), goblin -> (3, 2)

    REQUIRE(renderToString(game) ==
        "#####\n"
        "#.@.#\n"
        "#..g#\n"
        "#...#\n"
        "#####\n");
}