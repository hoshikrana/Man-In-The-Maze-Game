#include "Game.h"
#include <sstream>
#include <ctime>
#include <cmath>
#include <iomanip>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static const sf::Color COL_BG(12, 12, 20);
static const sf::Color COL_WALL(55, 45, 90);
static const sf::Color COL_WALL_HI(75, 60, 120);
static const sf::Color COL_PATH_A(42, 40, 62);
static const sf::Color COL_PATH_B(34, 32, 52);
static const sf::Color COL_EXIT(60, 220, 130);
static const sf::Color COL_PLAYER(255, 200, 60);
static const sf::Color COL_PLAYER_OUT(220, 160, 30);
static const sf::Color COL_GLOW(255, 220, 100, 35);
static const sf::Color COL_HUD_BG(18, 16, 30);
static const sf::Color COL_HUD_LINE(70, 60, 110);
static const sf::Color COL_TEXT_PRI(210, 210, 240);
static const sf::Color COL_TEXT_SEC(130, 125, 170);
static const sf::Color COL_TEXT_ACC(100, 220, 150);
static const sf::Color COL_GRID_LINE(50, 45, 75, 100);

static sf::Color lerpColor(const sf::Color& a, const sf::Color& b, float t) {
    return sf::Color(
        (sf::Uint8)(a.r + (b.r - a.r) * t),
        (sf::Uint8)(a.g + (b.g - a.g) * t),
        (sf::Uint8)(a.b + (b.b - a.b) * t),
        (sf::Uint8)(a.a + (b.a - a.a) * t)
    );
}

Game::Game(int rows, int cols, int cellSize, unsigned seed)
    : m_maze(rows, cols, seed)
    , m_player(m_maze.startRow(), m_maze.startCol())
    , m_rows(rows)
    , m_cols(cols)
    , m_cellSize(cellSize)
    , m_won(false)
    , m_started(false)
    , m_shakeTime(0.0f)
    , m_moveCount(0)
{
    const int HUD_H = 70;
    int winW = cols * cellSize;
    int winH = rows * cellSize + HUD_H;

    m_window.create(
        sf::VideoMode(winW, winH),
        "Man in the Maze",
        sf::Style::Titlebar | sf::Style::Close
    );
    m_window.setFramerateLimit(60);

    std::vector<std::string> fontPaths = {
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf",
        "/System/Library/Fonts/Helvetica.ttc"
    };
    for (auto& p : fontPaths) {
        if (m_font.loadFromFile(p)) break;
    }
}

void Game::run()
{
    while (m_window.isOpen())
    {
        sf::Event event;
        while (m_window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                m_window.close();

            if (m_won && event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::R)
            {
                m_maze = Maze(m_rows, m_cols, (unsigned)time(nullptr));
                m_player = Player(m_maze.startRow(), m_maze.startCol());
                m_won = false;
                m_started = false;
                m_moveCount = 0;
                m_trail.clear();
                m_animClock.restart();
            }

            if (!m_started && event.type == sf::Event::KeyPressed)
            {
                m_started = true;
                m_gameClock.restart();
            }
        }

        float dt = m_frameClock.restart().asSeconds();
        if (dt > 0.1f) dt = 0.1f;

        if (m_shakeTime > 0) m_shakeTime -= dt;

        if (m_started && !m_won) {
            handleInput();
            m_player.update(dt, m_cellSize);
            
            sf::Vector2f pos = m_player.visualPos();
            if (m_trail.empty() || 
                std::sqrt(std::pow(pos.x - m_trail.front().x, 2) + std::pow(pos.y - m_trail.front().y, 2)) > 3.0f) 
            {
                m_trail.push_front(pos);
                if (m_trail.size() > MAX_TRAIL) m_trail.pop_back();
            }
        } else {
            if (!m_trail.empty()) m_trail.pop_back();
        }
        
        render();
    }
}

void Game::handleInput()
{
    if (m_moveClock.getElapsedTime().asMilliseconds() < 120) return;

    int dir = -1;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Up))    dir = 0;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Down))  dir = 1;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) dir = 2;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left))  dir = 3;

    if (dir != -1)
    {
        if (m_player.move(dir, m_maze)) {
            m_moveCount++;
            if (m_player.hasWon(m_maze))
                m_won = true;
        } else {
            m_shakeTime = 0.22f;
        }
        m_moveClock.restart();
    }
}

void Game::render()
{
    m_window.clear(COL_BG);

    sf::View view = m_window.getDefaultView();
    if (m_shakeTime > 0) {
        float intensity = 4.0f * (m_shakeTime / 0.22f);
        float ox = ((float)(rand() % 100) / 50.f - 1.f) * intensity;
        float oy = ((float)(rand() % 100) / 50.f - 1.f) * intensity;
        view.move(ox, oy);
    }
    m_window.setView(view);

    drawMaze();
    
    for (size_t i = 0; i < m_trail.size(); ++i) {
        float factor = 1.f - (float)i / MAX_TRAIL;
        float radius = (m_cellSize * 0.15f) * factor;
        sf::CircleShape dot(radius);
        dot.setOrigin(radius, radius);
        dot.setPosition(m_trail[i]);
        dot.setFillColor(sf::Color(255, 200, 60, (sf::Uint8)(factor * 120)));
        m_window.draw(dot);
    }

    drawPlayer();

    m_window.setView(m_window.getDefaultView());
    
    drawVignette();
    drawHUD();
    
    if (!m_started)
        drawSplashScreen();
    else if (m_won)
        drawOverlay("YOU ESCAPED!");
    
    m_window.display();
}

void Game::drawMaze()
{
    const float CS  = static_cast<float>(m_cellSize);
    const float WT  = std::max(2.f, CS * 0.10f);
    const float t   = m_animClock.getElapsedTime().asSeconds();

    sf::RectangleShape cellRect({CS, CS});
    sf::RectangleShape wallRect;

    for (int r = 0; r < m_rows; ++r)
    {
        for (int c = 0; c < m_cols; ++c)
        {
            float x = c * CS;
            float y = r * CS;
            const Cell& cell = m_maze.cell(r, c);

            sf::Vector2f pPos = m_player.visualPos();
            float dx = (x + CS / 2.f) - pPos.x;
            float dy = (y + CS / 2.f) - pPos.y;
            float distSq = dx * dx + dy * dy;
            float torchRadius = CS * 4.5f;
            float light = 1.0f - std::min(1.0f, std::sqrt(distSq) / torchRadius);
            light = std::pow(light, 1.5f);

            float gradT = (float)(r + c) / (float)(m_rows + m_cols);
            sf::Color floorCol = lerpColor(COL_PATH_A, COL_PATH_B, gradT);
            if ((r + c) % 2 == 0) {
                floorCol.r = std::min(255, floorCol.r + 6);
                floorCol.g = std::min(255, floorCol.g + 6);
                floorCol.b = std::min(255, floorCol.b + 8);
            }
            
            sf::Uint8 alpha = (sf::Uint8)(255 * (0.1f + 0.9f * light));
            floorCol.a = alpha;
            
            cellRect.setPosition(x, y);
            cellRect.setFillColor(floorCol);
            m_window.draw(cellRect);

            if (cell.isExit) {
                float pulse = 0.55f + 0.45f * std::sin(t * 3.0f);
                sf::Uint8 ga = (sf::Uint8)(pulse * 80 * (0.4f + 0.6f * light));
                float glowR = CS * 0.7f;
                sf::CircleShape exitGlow(glowR);
                exitGlow.setFillColor(sf::Color(60, 220, 130, ga));
                exitGlow.setPosition(x + CS / 2.f - glowR, y + CS / 2.f - glowR);
                m_window.draw(exitGlow);
                
                sf::Color exitCol = sf::Color(
                    (sf::Uint8)(40 + pulse * 30),
                    (sf::Uint8)(160 + pulse * 60),
                    (sf::Uint8)(80 + pulse * 40),
                    alpha
                );
                cellRect.setFillColor(exitCol);
                cellRect.setPosition(x, y);
                m_window.draw(cellRect);
            }

            sf::Color gridCol = COL_GRID_LINE;
            gridCol.a = (sf::Uint8)(gridCol.a * light);
            
            sf::RectangleShape gridH({CS, 1.f});
            gridH.setPosition(x, y);
            gridH.setFillColor(gridCol);
            m_window.draw(gridH);

            sf::RectangleShape gridV({1.f, CS});
            gridV.setPosition(x, y);
            gridV.setFillColor(gridCol);
            m_window.draw(gridV);

            sf::Color wallCol = COL_WALL;
            wallCol.a = alpha;
            wallRect.setFillColor(wallCol);
            
            sf::Color wallHiCol = COL_WALL_HI;
            wallHiCol.a = alpha;

            if (cell.wallN) {
                wallRect.setSize({CS + WT, WT});
                wallRect.setPosition(x - WT / 2.f, y - WT / 2.f);
                m_window.draw(wallRect);
                sf::RectangleShape hi({CS + WT, 1.f});
                hi.setPosition(x - WT / 2.f, y - WT / 2.f);
                hi.setFillColor(wallHiCol);
                m_window.draw(hi);
            }
            if (cell.wallS) {
                wallRect.setSize({CS + WT, WT});
                wallRect.setPosition(x - WT / 2.f, y + CS - WT / 2.f);
                m_window.draw(wallRect);
                sf::RectangleShape hi({CS + WT, 1.f});
                hi.setPosition(x - WT / 2.f, y + CS - WT / 2.f);
                hi.setFillColor(wallHiCol);
                m_window.draw(hi);
            }
            if (cell.wallE) {
                wallRect.setSize({WT, CS + WT});
                wallRect.setPosition(x + CS - WT / 2.f, y - WT / 2.f);
                m_window.draw(wallRect);
                sf::RectangleShape hi({1.f, CS + WT});
                hi.setPosition(x + CS - WT / 2.f, y - WT / 2.f);
                hi.setFillColor(wallHiCol);
                m_window.draw(hi);
            }
            if (cell.wallW) {
                wallRect.setSize({WT, CS + WT});
                wallRect.setPosition(x - WT / 2.f, y - WT / 2.f);
                m_window.draw(wallRect);
                sf::RectangleShape hi({1.f, CS + WT});
                hi.setPosition(x + WT * 0.3f, y - WT / 2.f);
                hi.setFillColor(wallHiCol);
                m_window.draw(hi);
            }
        }
    }
}

void Game::drawPlayer()
{
    const float CS = static_cast<float>(m_cellSize);
    const float R  = CS * 0.32f;
    const float t  = m_animClock.getElapsedTime().asSeconds();

    sf::Vector2f vPos = m_player.visualPos();
    float cx = vPos.x;
    float cy = vPos.y;

    float glowPulse = 0.6f + 0.4f * std::sin(t * 2.5f);
    float glowR = R * (1.6f + 0.15f * std::sin(t * 2.5f));
    sf::CircleShape glow(glowR);
    glow.setFillColor(sf::Color(255, 220, 100, (sf::Uint8)(glowPulse * 40)));
    glow.setPosition(cx - glowR, cy - glowR);
    m_window.draw(glow);

    float glow2R = R * 1.25f;
    sf::CircleShape glow2(glow2R);
    glow2.setFillColor(sf::Color(255, 210, 80, (sf::Uint8)(glowPulse * 55)));
    glow2.setPosition(cx - glow2R, cy - glow2R);
    m_window.draw(glow2);

    sf::CircleShape body(R);
    body.setFillColor(COL_PLAYER);
    body.setOutlineColor(COL_PLAYER_OUT);
    body.setOutlineThickness(2.f);
    body.setPosition(cx - R, cy - R);
    m_window.draw(body);

    float shineR = R * 0.35f;
    sf::CircleShape shine(shineR);
    shine.setFillColor(sf::Color(255, 245, 200, 120));
    shine.setPosition(cx - R * 0.35f, cy - R * 0.45f);
    m_window.draw(shine);

    float blinkCycle = std::fmod(t, 3.0f);
    bool eyesOpen = (blinkCycle < 2.7f || blinkCycle > 2.85f);
    if (eyesOpen) {
        float eyeR = R * 0.12f;
        sf::CircleShape eyeL(eyeR);
        eyeL.setFillColor(sf::Color(50, 30, 10));
        eyeL.setPosition(cx - R * 0.25f - eyeR, cy - R * 0.05f - eyeR);
        m_window.draw(eyeL);

        sf::CircleShape eyeR2(eyeR);
        eyeR2.setFillColor(sf::Color(50, 30, 10));
        eyeR2.setPosition(cx + R * 0.15f - eyeR, cy - R * 0.05f - eyeR);
        m_window.draw(eyeR2);
    } else {
        sf::RectangleShape lineL({R * 0.22f, 1.f});
        lineL.setFillColor(sf::Color(50, 30, 10));
        lineL.setPosition(cx - R * 0.35f, cy - R * 0.05f);
        m_window.draw(lineL);

        sf::RectangleShape lineR({R * 0.22f, 1.f});
        lineR.setFillColor(sf::Color(50, 30, 10));
        lineR.setPosition(cx + R * 0.05f, cy - R * 0.05f);
        m_window.draw(lineR);
    }

    float mouthR = R * 0.08f;
    sf::CircleShape mouth(mouthR);
    mouth.setFillColor(sf::Color(60, 35, 10));
    mouth.setPosition(cx - mouthR, cy + R * 0.25f - mouthR);
    m_window.draw(mouth);
}

void Game::drawHUD()
{
    const float CS = static_cast<float>(m_cellSize);
    const float hudY = m_rows * CS;
    const float hudW = static_cast<float>(m_window.getSize().x);
    const float hudH = 70.f;

    sf::RectangleShape bg({hudW, hudH});
    bg.setPosition(0.f, hudY);
    bg.setFillColor(COL_HUD_BG);
    m_window.draw(bg);

    sf::RectangleShape sep({hudW, 2.f});
    sep.setPosition(0.f, hudY);
    sep.setFillColor(COL_HUD_LINE);
    m_window.draw(sep);

    for (int i = 0; i < 3; ++i) {
        sf::RectangleShape accent({hudW, 1.f});
        accent.setPosition(0.f, hudY + 2.f + i);
        accent.setFillColor(sf::Color(100, 80, 160, (sf::Uint8)(80 - i * 25)));
        m_window.draw(accent);
    }

    sf::Text controls;
    controls.setFont(m_font);
    controls.setCharacterSize(13);
    controls.setFillColor(COL_TEXT_SEC);
    controls.setString("W/A/S/D  or  Arrow Keys");
    controls.setPosition(14.f, hudY + 12.f);
    m_window.draw(controls);

    sf::Text goal;
    goal.setFont(m_font);
    goal.setCharacterSize(12);
    goal.setFillColor(COL_TEXT_ACC);
    goal.setString("Reach the GREEN exit");
    goal.setPosition(14.f, hudY + 34.f);
    m_window.draw(goal);

    sf::RectangleShape vsep1({1.f, hudH - 20.f});
    vsep1.setPosition(hudW * 0.38f, hudY + 10.f);
    vsep1.setFillColor(COL_HUD_LINE);
    m_window.draw(vsep1);

    sf::Text stepsLabel;
    stepsLabel.setFont(m_font);
    stepsLabel.setCharacterSize(11);
    stepsLabel.setFillColor(COL_TEXT_SEC);
    stepsLabel.setString("STEPS");
    stepsLabel.setPosition(hudW * 0.46f, hudY + 8.f);
    m_window.draw(stepsLabel);

    sf::Text stepsVal;
    stepsVal.setFont(m_font);
    stepsVal.setCharacterSize(22);
    stepsVal.setFillColor(COL_TEXT_PRI);
    stepsVal.setString(std::to_string(m_moveCount));
    stepsVal.setPosition(hudW * 0.46f, hudY + 26.f);
    m_window.draw(stepsVal);

    sf::RectangleShape vsep2({1.f, hudH - 20.f});
    vsep2.setPosition(hudW * 0.62f, hudY + 10.f);
    vsep2.setFillColor(COL_HUD_LINE);
    m_window.draw(vsep2);

    int elapsed = (int)m_gameClock.getElapsedTime().asSeconds();
    int mins = elapsed / 60;
    int secs = elapsed % 60;
    std::ostringstream tss;
    tss << std::setw(2) << std::setfill('0') << mins << ":"
        << std::setw(2) << std::setfill('0') << secs;

    sf::Text timeLabel;
    timeLabel.setFont(m_font);
    timeLabel.setCharacterSize(11);
    timeLabel.setFillColor(COL_TEXT_SEC);
    timeLabel.setString("TIME");
    timeLabel.setPosition(hudW * 0.72f, hudY + 8.f);
    m_window.draw(timeLabel);

    sf::Text timeVal;
    timeVal.setFont(m_font);
    timeVal.setCharacterSize(22);
    timeVal.setFillColor(COL_TEXT_PRI);
    timeVal.setString(tss.str());
    timeVal.setPosition(hudW * 0.72f, hudY + 26.f);
    m_window.draw(timeVal);

    std::ostringstream pss;
    pss << "(" << m_player.row() << ", " << m_player.col() << ")";
    sf::Text posText;
    posText.setFont(m_font);
    posText.setCharacterSize(11);
    posText.setFillColor(COL_TEXT_SEC);
    posText.setString(pss.str());
    posText.setPosition(hudW - 80.f, hudY + 50.f);
    m_window.draw(posText);
}

void Game::drawOverlay(const std::string& msg)
{
    const float t = m_animClock.getElapsedTime().asSeconds();
    float winW = (float)m_window.getSize().x;
    float winH = (float)m_window.getSize().y;

    sf::RectangleShape veil({winW, winH});
    veil.setFillColor(sf::Color(5, 5, 15, 180));
    m_window.draw(veil);

    float glowPulse = 0.6f + 0.4f * std::sin(t * 2.0f);
    float gr = 120.f;
    sf::CircleShape bgGlow(gr);
    bgGlow.setFillColor(sf::Color(60, 220, 130, (sf::Uint8)(glowPulse * 40)));
    bgGlow.setPosition(winW / 2.f - gr, winH / 2.f - gr - 30.f);
    m_window.draw(bgGlow);

    sf::Text title;
    title.setFont(m_font);
    title.setCharacterSize(36);
    title.setFillColor(sf::Color(
        (sf::Uint8)(80 + glowPulse * 40),
        (sf::Uint8)(200 + glowPulse * 55),
        (sf::Uint8)(120 + glowPulse * 30)
    ));
    title.setStyle(sf::Text::Bold);
    title.setString(msg);
    sf::FloatRect tb = title.getLocalBounds();
    title.setPosition((winW - tb.width) / 2.f, winH / 2.f - 60.f);
    m_window.draw(title);

    int elapsed = (int)m_gameClock.getElapsedTime().asSeconds();
    int mins = elapsed / 60;
    int secs = elapsed % 60;
    std::ostringstream ss;
    ss << m_moveCount << " steps  |  "
       << std::setw(2) << std::setfill('0') << mins << ":"
       << std::setw(2) << std::setfill('0') << secs;

    sf::Text stats;
    stats.setFont(m_font);
    stats.setCharacterSize(18);
    stats.setFillColor(COL_TEXT_PRI);
    stats.setString(ss.str());
    sf::FloatRect sb = stats.getLocalBounds();
    stats.setPosition((winW - sb.width) / 2.f, winH / 2.f + 0.f);
    m_window.draw(stats);

    sf::Text restart;
    restart.setFont(m_font);
    restart.setCharacterSize(14);
    restart.setFillColor(COL_TEXT_SEC);
    restart.setString("Press R to play again");
    sf::FloatRect rb = restart.getLocalBounds();
    restart.setPosition((winW - rb.width) / 2.f, winH / 2.f + 40.f);
    m_window.draw(restart);
}

void Game::drawVignette()
{
    float winW = (float)m_window.getSize().x;
    float winH = (float)m_window.getSize().y;
    
    sf::CircleShape ring;
    ring.setFillColor(sf::Color::Transparent);
    ring.setOutlineColor(sf::Color(0, 0, 5, 12));
    
    float maxDim = std::max(winW, winH);
    for (int i = 0; i < 15; ++i) {
        float r = (maxDim * 0.5f) + i * 20.f;
        ring.setRadius(r);
        ring.setOrigin(r, r);
        ring.setPosition(winW / 2.f, winH / 2.f);
        ring.setOutlineThickness(20.f);
        m_window.draw(ring);
    }
}

void Game::drawSplashScreen()
{
    float winW = (float)m_window.getSize().x;
    float winH = (float)m_window.getSize().y;
    const float t = m_animClock.getElapsedTime().asSeconds();

    sf::RectangleShape bg({winW, winH});
    bg.setFillColor(sf::Color(10, 10, 20, 200));
    m_window.draw(bg);

    sf::Text title;
    title.setFont(m_font);
    title.setCharacterSize(42);
    title.setFillColor(COL_TEXT_PRI);
    title.setStyle(sf::Text::Bold);
    title.setString("MAN IN THE MAZE");
    sf::FloatRect tb = title.getLocalBounds();
    title.setPosition((winW - tb.width) / 2.f, winH / 2.f - 80.f + std::sin(t * 2.f) * 5.f);
    m_window.draw(title);

    sf::Text prompt;
    prompt.setFont(m_font);
    prompt.setCharacterSize(18);
    sf::Uint8 alpha = (sf::Uint8)(150 + 105 * std::sin(t * 4.f));
    prompt.setFillColor(sf::Color(130, 125, 170, alpha));
    prompt.setString("PRESS ANY KEY TO START");
    sf::FloatRect pb = prompt.getLocalBounds();
    prompt.setPosition((winW - pb.width) / 2.f, winH / 2.f + 10.f);
    m_window.draw(prompt);
}
