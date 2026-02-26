#include "Maze.h"
#include <algorithm>
#include <random>
#include <array>

Maze::Maze(int rows, int cols, unsigned seed)
    : m_rows(rows), m_cols(cols), m_seed(seed)
{
    m_grid.assign(rows, std::vector<Cell>(cols));
    generate();
}

void Maze::generate()
{
    for (auto& row : m_grid)
        for (auto& c : row)
            c = Cell{};

    dfs(0, 0);

    m_grid[exitRow()][exitCol()].isExit = true;
}

void Maze::dfs(int r, int c)
{
    m_grid[r][c].visited = true;

    struct Dir { int dr, dc, wCur, wNbr; };
    std::array<Dir, 4> dirs = {{
        {-1, 0, 0, 1},
        {1, 0, 1, 0},
        {0, 1, 2, 3},
        {0, -1, 3, 2}
    }};

    static std::mt19937 rng(m_seed);
    std::shuffle(dirs.begin(), dirs.end(), rng);

    for (auto& d : dirs)
    {
        int nr = r + d.dr;
        int nc = c + d.dc;

        if (nr < 0 || nr >= m_rows || nc < 0 || nc >= m_cols) continue;
        if (m_grid[nr][nc].visited) continue;

        auto clearWall = [](Cell& cell, int dir) {
            switch(dir) {
                case 0: cell.wallN = false; break;
                case 1: cell.wallS = false; break;
                case 2: cell.wallE = false; break;
                case 3: cell.wallW = false; break;
            }
        };
        clearWall(m_grid[r][c], d.wCur);
        clearWall(m_grid[nr][nc], d.wNbr);

        dfs(nr, nc);
    }
}

bool Maze::canMove(int r, int c, int dir) const
{
    const Cell& cell = m_grid[r][c];
    switch (dir) {
        case 0: return !cell.wallN && r > 0;
        case 1: return !cell.wallS && r < m_rows - 1;
        case 2: return !cell.wallE && c < m_cols - 1;
        case 3: return !cell.wallW && c > 0;
    }
    return false;
}
