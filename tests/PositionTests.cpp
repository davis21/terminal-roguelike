#include <catch2/catch_test_macros.hpp>
#include "Position.h"

TEST_CASE("Positions with the same coordinates are equal", "[position]")
{
    CHECK(Position{3, 2} == Position{3, 2});
    CHECK_FALSE(Position{3, 2} == Position{2, 3});
}

TEST_CASE("step moves up by decreasing y", "[position]")
{
    REQUIRE(step({5, 5}, Direction::Up) == Position{5, 4});
}

TEST_CASE("step moves down by increasing y", "[position]")
{
    REQUIRE(step({5, 5}, Direction::Down) == Position{5, 6});
}

TEST_CASE("step moves left by decreasing x", "[position]")
{
    REQUIRE(step({5, 5}, Direction::Left) == Position{4, 5});
}

TEST_CASE("step moves right by increasing x", "[position]")
{
    REQUIRE(step({5, 5}, Direction::Right) == Position{6, 5});
}

TEST_CASE("step does not modify the original position", "[position]")
{
    Position start{5, 5};

    Position moved = step(start, Direction::Up);

    REQUIRE(start == Position{5, 5});
    REQUIRE(moved == Position{5, 4});
}

TEST_CASE("directionToward handles targets in a straight line", "[position][ai]")
{
    CHECK(directionToward({5, 5}, {8, 5}) == Direction::Right);
    CHECK(directionToward({5, 5}, {2, 5}) == Direction::Left);
    CHECK(directionToward({5, 5}, {5, 2}) == Direction::Up);
    CHECK(directionToward({5, 5}, {5, 8}) == Direction::Down);
}

TEST_CASE("directionToward moves along the axis with the larger distance", "[position][ai]")
{
    CHECK(directionToward({5, 5}, {10, 6}) == Direction::Right);   // 5 across, 1 down
    CHECK(directionToward({5, 5}, {6, 10}) == Direction::Down);    // 1 across, 5 down
}

TEST_CASE("directionToward compares distances, not signed differences", "[position][ai]")
{
    // The far axis is in the negative direction. Comparing signed
    // values would wrongly pick the short positive axis.
    CHECK(directionToward({5, 5}, {0, 6}) == Direction::Left);     // 5 left, 1 down
    CHECK(directionToward({5, 5}, {6, 0}) == Direction::Up);       // 1 right, 5 up
}

TEST_CASE("directionToward breaks ties horizontally", "[position][ai]")
{
    CHECK(directionToward({5, 5}, {8, 8}) == Direction::Right);    // 3 right, 3 down
    CHECK(directionToward({5, 5}, {2, 2}) == Direction::Left);     // 3 left, 3 up
}

TEST_CASE("directionToward treats opposite-sign equal distances as a tie", "[position][ai]")
{
    // +3 and -3 are different values but the same distance.
    CHECK(directionToward({5, 5}, {8, 2}) == Direction::Right);    // 3 right, 3 up
    CHECK(directionToward({5, 5}, {2, 8}) == Direction::Left);     // 3 left, 3 down
}

TEST_CASE("directionToward returns nothing when already at the target", "[position][ai]")
{
    REQUIRE_FALSE(directionToward({5, 5}, {5, 5}).has_value());
}