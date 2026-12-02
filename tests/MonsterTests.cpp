#include <catch2/catch_test_macros.hpp>
#include "Monster.h"

namespace
{
    Monster makeGoblin(Position pos)
    {
        return Monster(pos, 'g', "goblin", Stats(3, 1));
    }
}

TEST_CASE("A new monster has the position, glyph, and name it was given", "[monster]")
{
    Monster goblin(Position{3, 2}, 'g', "goblin", Stats(10, 2));

    CHECK(goblin.getPosition() == Position{3, 2});
    CHECK(goblin.getGlyph() == 'g');
    CHECK(goblin.getName() == "goblin");
}

TEST_CASE("setPosition moves the monster", "[monster]")
{
    Monster goblin(Position{3, 2}, 'g', "goblin", Stats(10, 2));

    goblin.setPosition(Position{5, 4});

    REQUIRE(goblin.getPosition() == Position{5, 4});
}

TEST_CASE("Monsters keep their own state independently", "[monster]")
{
    Monster goblin(Position{1, 1}, 'g', "goblin", Stats(10, 2));
    Monster orc(Position{2, 2}, 'o', "orc", Stats(10, 2));

    goblin.setPosition(Position{4, 4});

    CHECK(goblin.getPosition() == Position{4, 4});
    CHECK(orc.getPosition() == Position{2, 2});
    CHECK(orc.getName() == "orc");
}

TEST_CASE("A new monster has the stats it was given", "[monster][stats]")
{
    Monster orc(Position{2, 2}, 'o', "orc", Stats(8, 3));

    CHECK(orc.getStats().getHealth() == 8);
    CHECK(orc.getStats().getMaxHealth() == 8);
    CHECK(orc.getStats().getAttack() == 3);
    CHECK_FALSE(orc.isDead());
}

TEST_CASE("Monster takeDamage reduces the monster's health", "[monster][stats]")
{
    Monster goblin = makeGoblin(Position{1, 1});

    goblin.takeDamage(2);

    CHECK(goblin.getStats().getHealth() == 1);
    CHECK_FALSE(goblin.isDead());
}

TEST_CASE("A monster with no health left is dead", "[monster][stats]")
{
    Monster goblin = makeGoblin(Position{1, 1});

    goblin.takeDamage(3);

    REQUIRE(goblin.isDead());
}

TEST_CASE("Damaging one monster does not affect another", "[monster][stats]")
{
    Monster first = makeGoblin(Position{1, 1});
    Monster second = makeGoblin(Position{2, 2});

    first.takeDamage(2);

    CHECK(first.getStats().getHealth() == 1);
    CHECK(second.getStats().getHealth() == 3);
}