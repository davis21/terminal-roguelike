#include <iostream>
#include <string>

#include "Game.h"
#include "Input.h"
#include "Renderer.h"
#include "Terminal.h"

const std::vector<std::string> layout = {
    "########################################",
    "#.......#...............#..............#",
    "#.......#...............#..............#",
    "#.......#....######.....#.....####.....#",
    "#...............#.......#.....#........#",
    "#.......#.......#.............#........#",
    "####.####.......#.......#.....#####.####",
    "#.......#############.##########.......#",
    "#...................................#..#",
    "#.......#######.......####..........#..#",
    "#.......#.....#.......#..#..........#..#",
    "#.......#.....#.......#..#.............#",
    "#..............................######..#",
    "#.......#.....#.......#..#..........#..#",
    "#.......#######.......####..........#..#",
    "########################################",
};

int main()
{
    Game game(Map::fromLayout(layout), Position{2, 2});

    game.addMonster(Monster(Position{20, 10}, 'g', "goblin", Stats(3, 2)));
    game.addMonster(Monster(Position{35, 2},  'g', "goblin", Stats(3, 2)));
    game.addMonster(Monster(Position{37, 13}, 'g', "goblin", Stats(3, 2)));
    game.addMonster(Monster(Position{11, 11}, 'o', "orc", Stats(10, 2)));
    
    std::string message = "Use w/a/s/d to move, q to quit.";
    std::string gameOver = "The player died! Game Over!";

    while (true)
    {
        if (game.isOver())
        {
            break;
        }

        std::cout << "\x1b[2J\x1b[H";   // clear screen, cursor to top-left
        render(game, std::cout);
        std::cout << message << '\n';

        std::string maxHealth = std::to_string(game.getPlayer().getStats().getMaxHealth());
        std::string health = std::to_string(game.getPlayer().getStats().getHealth());

        std::cout << "Player Health: " + health + "/" + maxHealth + "\n";

        char key = readKey();

        std::optional<Command> cmd = parseCommand(key);
        if (!cmd) 
        {
            message = "Unknown key.";
            continue;
        }

        if (*cmd == Command::Quit) 
        {
            break;
        }

        if (std::optional<Direction> dir = toDirection(*cmd)) 
        {
            switch (game.tryToMovePlayer(*dir))
            {
                case MoveResult::Moved:
                    message = "";
                    break;
                case MoveResult::Blocked:
                    message = "Something blocks your way.";
                    break;
                case MoveResult::Attacked:
                    message = "You attack and do " + std::to_string(game.getPlayer().getStats().getAttack()) + " !";   // placeholder until step 4
                    break;
            }
        }
    }

    system("cls");
    render(game, std::cout);
    std::cout << gameOver << '\n';

    std::cout << "Goodbye!\n";
    return 0;
}