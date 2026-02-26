#pragma once

#include "Maze.h"
#include <SFML/Graphics.hpp>

class Player
{
public:
    Player(int startRow, int startCol);

    bool move(int dir, const Maze& maze);

    int row() const { return m_row; }
    int col() const { return m_col; }

    sf::Vector2f visualPos() const { return m_visualPos; }

    void update(float dt, int cellSize);

    bool hasWon(const Maze& maze) const;

private:
    int m_row, m_col;
    sf::Vector2f m_visualPos;
};
