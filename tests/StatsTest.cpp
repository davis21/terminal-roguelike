#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include "Stats.h"

TEST_CASE("New stats start at full health", "[stats]")
{
    Stats stats(10, 3);

    CHECK(stats.getHealth() == 10);
    CHECK(stats.getMaxHealth() == 10);
    CHECK(stats.getAttack() == 3);
    CHECK_FALSE(stats.isDead());
}

TEST_CASE("takeDamage reduces health", "[stats]")
{
    Stats stats(10, 3);

    stats.takeDamage(4);

    CHECK(stats.getHealth() == 6);
    CHECK_FALSE(stats.isDead());
}

TEST_CASE("Damage does not change max health", "[stats]")
{
    Stats stats(10, 3);

    stats.takeDamage(4);

    REQUIRE(stats.getMaxHealth() == 10);
}

TEST_CASE("Damage equal to remaining health kills", "[stats]")
{
    Stats stats(5, 1);

    stats.takeDamage(5);

    CHECK(stats.getHealth() == 0);
    CHECK(stats.isDead());
}

TEST_CASE("Health never goes below zero", "[stats]")
{
    Stats stats(3, 1);

    stats.takeDamage(10);

    CHECK(stats.getHealth() == 0);
    CHECK(stats.isDead());
}

TEST_CASE("Damage after death keeps health at zero", "[stats]")
{
    Stats stats(3, 1);
    stats.takeDamage(3);

    stats.takeDamage(2);

    REQUIRE(stats.getHealth() == 0);
}

TEST_CASE("Zero or negative damage is ignored", "[stats]")
{
    Stats stats(10, 3);

    stats.takeDamage(0);
    CHECK(stats.getHealth() == 10);

    stats.takeDamage(-5);
    CHECK(stats.getHealth() == 10);   // negative damage must not heal
}

TEST_CASE("Several hits add up", "[stats]")
{
    Stats stats(10, 3);

    stats.takeDamage(3);
    stats.takeDamage(3);
    stats.takeDamage(3);

    CHECK(stats.getHealth() == 1);
    CHECK_FALSE(stats.isDead());
}

TEST_CASE("Stats rejects non-positive max health", "[stats]")
{
    CHECK_THROWS_AS(Stats(0, 3), std::invalid_argument);
    CHECK_THROWS_AS(Stats(-5, 3), std::invalid_argument);
}

TEST_CASE("Stats rejects negative attack", "[stats]")
{
    CHECK_THROWS_AS(Stats(10, -1), std::invalid_argument);
}

TEST_CASE("Zero attack is allowed", "[stats]")
{
    // A harmless creature, or a barrel later on.
    CHECK_NOTHROW(Stats(10, 0));
}