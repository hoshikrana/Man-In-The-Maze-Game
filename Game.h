#pragma once

#include <SFML/Graphics.hpp>
#include "Maze.h"
#include "Player.h"
#include <string>
#include <deque>

class Game
{
public:
    Game(int rows = 15, int cols = 15, int cellSize = 40, unsigned seed = 12345);

    void run();

private:
    Maze m_maze;
    Player m_player;

    sf::RenderWindow m_window;
    sf::Font m_font;

    int m_rows, m_cols;
    int m_cellSize;
    bool m_won;
    bool m_started;
    float m_shakeTime;

    sf::Clock m_moveClock;
    sf::Clock m_animClock;
    sf::Clock m_gameClock;
    sf::Clock m_frameClock;
    int m_moveCount;

    std::deque<sf::Vector2f> m_trail;
    const size_t MAX_TRAIL = 25;

    void handleInput();
    void render();

    void drawMaze();
    void drawPlayer();
    void drawHUD();
    void drawOverlay(const std::string& msg);
    void drawVignette();
    void drawSplashScreen();
};
