#include "Position.h"

#include <optional>
#include <cmath>

Position step(Position from, Direction dir)
{
    // Below is the switch that checks what direction as a up, down, left, or right
    switch (dir)
    {
    case Direction::Up:
        from.y--; // Row 0 is the top of the screen, so moving up decreases y.
        break;
    case Direction::Down:
        from.y++;
        break;
    case Direction::Left:
        from.x--;
        break;
    case Direction::Right:
        from.x++;
        break;
    }

    return from;
}

std::optional<Direction> directionToward(Position from, Position to)
{
    if (from == to)
    {
        return std::nullopt;
    }

    int dx = to.x - from.x;
    int dy = to.y - from.y;
    int xDistance = std::abs(dx);
    int yDistance = std::abs(dy);

    if (xDistance >= yDistance)
    {
        if (dx > 0)
        {
            return Direction::Right;
        }
        else
        {
            return Direction::Left;
        }
    }
    else
    {
        if (dy > 0)
        {
            return Direction::Down;
        }
        else
        {
            return Direction::Up;
        }
    }
}