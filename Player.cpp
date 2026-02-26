#include "Player.h"

Player::Player(int startRow, int startCol)
    : m_row(startRow), m_col(startCol)
{
    m_visualPos = sf::Vector2f(0, 0);
}

void Player::update(float dt, int cellSize)
{
    float targetX = m_col * (float)cellSize + cellSize / 2.f;
    float targetY = m_row * (float)cellSize + cellSize / 2.f;

    if (m_visualPos.x == 0 && m_visualPos.y == 0) {
        m_visualPos = {targetX, targetY};
    }

    float speed = 12.0f;
    m_visualPos.x += (targetX - m_visualPos.x) * speed * dt;
    m_visualPos.y += (targetY - m_visualPos.y) * speed * dt;
}

bool Player::move(int dir, const Maze& maze)
{
    if (!maze.canMove(m_row, m_col, dir))
        return false;

    switch (dir) {
        case 0: --m_row; break;
        case 1: ++m_row; break;
        case 2: ++m_col; break;
        case 3: --m_col; break;
    }
    return true;
}

bool Player::hasWon(const Maze& maze) const
{
    return m_row == maze.exitRow() && m_col == maze.exitCol();
}
