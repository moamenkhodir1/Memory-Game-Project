#pragma once

#include <SFML/Graphics.hpp>
#include "Game.h"
#include <map>
#include <utility>

class GameGUI {
private:

    sf::RenderWindow window;
    Game game;

    sf::Font font;

    sf::Texture bgTexture;
    sf::Texture backTexture;
    std::vector<sf::Texture> images;

    sf::Clock hideClock;

    int size;
    int movesCount = 0;

    bool hasFirstPick = false;
    bool waitingHide = false;

    sf::Vector2i firstPick;
    sf::Vector2i secondPick;

    enum class State { MENU, GAME, HIGHSCORES };
    State state;

    bool gameOver = false;
    bool enteringName = false;
    std::string playerNameInput;
    int selectedHighscoreSize = 4;
    std::vector<Score> highscoreList;

    // Layout
    float boardSize;
    float cellSize;
    float offsetX;
    float offsetY;
    float gap = 6.f;

    // flip animation (true flip)
    std::map<std::pair<int,int>, sf::Clock> flipClock;

public:

    GameGUI();
    void run();

private:

    void processEvents();
    void handleClick(sf::Vector2i pos);
    void handleMenuClick(sf::Vector2i pos);

    void update();
    void render();

    void showMenu();
    void startGame(int s);

    void loadImages();

    void drawBoard();
    void drawMenu();
    void drawHighscores();
    void drawGameUI();
    void drawEndGameOverlay();

    void updateLayout();

    void showHighscores(int size);
    void finishGame();
    void saveHighscore();
    void resetToMenu();
    void handleHighscoresClick(sf::Vector2i pos);
};