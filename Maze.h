#pragma once

#include <vector>
#include <cstddef>

struct Cell
{
    bool visited = false;
    bool wallN = true;
    bool wallS = true;
    bool wallE = true;
    bool wallW = true;
    bool isExit = false;
};

class Maze
{
public:
    Maze(int rows, int cols, unsigned seed = 42);

    void generate();

    int rows() const { return m_rows; }
    int cols() const { return m_cols; }
    const Cell& cell(int r, int c) const { return m_grid[r][c]; }

    bool canMove(int r, int c, int dir) const;

    int startRow() const { return 0; }
    int startCol() const { return 0; }
    int exitRow() const { return m_rows - 1; }
    int exitCol() const { return m_cols - 1; }

private:
    int m_rows, m_cols;
    unsigned m_seed;
    std::vector<std::vector<Cell>> m_grid;

    void dfs(int r, int c);
};
