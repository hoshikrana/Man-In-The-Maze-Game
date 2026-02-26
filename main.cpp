#include "Game.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

int main(int argc, char* argv[])
{
    int rows = (argc > 1) ? std::atoi(argv[1]) : 15;
    int cols = (argc > 2) ? std::atoi(argv[2]) : 15;
    int cellSize = (argc > 3) ? std::atoi(argv[3]) : 40;
    unsigned seed = (argc > 4) ? std::atoi(argv[4]) : static_cast<unsigned>(std::time(nullptr));

    rows = std::max(5, std::min(rows, 40));
    cols = std::max(5, std::min(cols, 40));
    cellSize = std::max(20, std::min(cellSize, 80));

    std::cout << "--- Man in the Maze ---\n"
              << "  Grid    : " << rows << " x " << cols << "\n"
              << "  Cell    : " << cellSize << " px\n"
              << "  Seed    : " << seed << "\n"
              << "  Controls: W/A/S/D or Arrow keys\n";

    Game game(rows, cols, cellSize, seed);
    game.run();

    return 0;
}
