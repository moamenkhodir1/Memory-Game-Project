#include "GameGUI.h"
#include <iostream>
#include <algorithm>

// ================= CONSTRUCTOR =================
GameGUI::GameGUI()
    : window(sf::VideoMode(1200, 900), "Memory Game"),
      game(4, "Player"),
      size(4),
      state(State::MENU)
{
    font.loadFromFile("arial.ttf");

    loadImages();

    backTexture.loadFromFile("closedCard.jpeg");
    bgTexture.loadFromFile("background.jpeg");

    showMenu();
    updateLayout();
}

// ================= LOAD IMAGES =================
void GameGUI::loadImages() {

    images.resize(32);

    for (int i = 0; i < 32; i++) {
        std::string path = "assists/" + std::to_string(i + 1) + ".jpeg";
        images[i].loadFromFile(path);
    }
}

// ================= MENU =================
void GameGUI::showMenu() {
    state = State::MENU;
    gameOver = false;
    enteringName = false;
    playerNameInput.clear();
    selectedHighscoreSize = 4;
}

void GameGUI::resetToMenu() {
    showMenu();
}

// ================= START GAME =================
void GameGUI::startGame(int s) {

    size = s;
    game.startNewGame(size, "Player");

    state = State::GAME;
    gameOver = false;
    enteringName = false;
    playerNameInput.clear();

    movesCount = 0;
    hasFirstPick = false;
    waitingHide = false;

    flipClock.clear();

    updateLayout();
}

void GameGUI::showHighscores(int s) {
    selectedHighscoreSize = s;
    highscoreList = game.loadScores(s);
    state = State::HIGHSCORES;
    enteringName = false;
}

void GameGUI::finishGame() {
    if (gameOver) return;
    gameOver = true;
    enteringName = true;
    playerNameInput = "";
}

void GameGUI::saveHighscore() {
    if (playerNameInput.empty())
        playerNameInput = "Player";

    double elapsed = game.getElapsedSeconds();
    game.saveScore(playerNameInput, elapsed);
    showHighscores(size);
}

// ================= LAYOUT (FIXED CENTER) =================
void GameGUI::updateLayout() {

    float w = window.getSize().x;
    float h = window.getSize().y;

    float minSide = std::min(w, h);

    boardSize = minSide * 0.82f;
    cellSize = boardSize / size;

    offsetX = (w - boardSize) / 2.f;
    offsetY = (h - boardSize) / 2.f;
}

// ================= RUN =================
void GameGUI::run() {
    while (window.isOpen()) {
        processEvents();
        update();
        render();
    }
}

// ================= EVENTS =================
void GameGUI::processEvents() {

    sf::Event e;

    while (window.pollEvent(e)) {

        if (e.type == sf::Event::Closed)
            window.close();

        if (e.type == sf::Event::Resized) {

            sf::FloatRect visibleArea(0, 0, e.size.width, e.size.height);
            window.setView(sf::View(visibleArea));

            updateLayout();
        }

        if (e.type == sf::Event::MouseButtonPressed) {

            if (state == State::MENU)
                handleMenuClick(sf::Mouse::getPosition(window));
            else if (state == State::HIGHSCORES)
                handleHighscoresClick(sf::Mouse::getPosition(window));
            else if (state == State::GAME)
                handleClick(sf::Mouse::getPosition(window));
        }

        if (e.type == sf::Event::TextEntered && enteringName) {
            if (e.text.unicode == 8) {
                if (!playerNameInput.empty())
                    playerNameInput.pop_back();
            }
            else if (e.text.unicode == 13 || e.text.unicode == 10) {
                saveHighscore();
            }
            else if (e.text.unicode >= 32 && e.text.unicode < 127 && playerNameInput.size() < 16) {
                playerNameInput.push_back(static_cast<char>(e.text.unicode));
            }
        }

        if (e.type == sf::Event::KeyPressed && enteringName) {
            if (e.key.code == sf::Keyboard::Enter) {
                saveHighscore();
            }
        }
    }
}

// ================= MENU CLICK (FIXED) =================
void GameGUI::handleMenuClick(sf::Vector2i pos) {

    float w = window.getSize().x;
    float h = window.getSize().y;

    float centerX = w / 2.f;
    float btnW = w * 0.25f;
    float btnH = h * 0.08f;

    float x1 = centerX - btnW / 2;
    float x2 = centerX + btnW / 2;

    float startY = h * 0.35f;
    float spacing = btnH + 18.f;

    float y4 = startY;
    float y6 = startY + spacing;
    float y8 = startY + spacing * 2.f;
    float yhs = startY + spacing * 3.f;

    if (pos.x > x1 && pos.x < x2) {

        if (pos.y > y4 && pos.y < y4 + btnH) startGame(4);
        else if (pos.y > y6 && pos.y < y6 + btnH) startGame(6);
        else if (pos.y > y8 && pos.y < y8 + btnH) startGame(8);
        else if (pos.y > yhs && pos.y < yhs + btnH) showHighscores(4);
    }
}

void GameGUI::handleHighscoresClick(sf::Vector2i pos) {
    float w = window.getSize().x;
    float h = window.getSize().y;

    float centerX = w / 2.f;
    float btnW = w * 0.18f;
    float btnH = h * 0.08f;
    float y1 = h * 0.26f;
    float spacing = btnW + 16.f;

    float x4 = centerX - spacing - btnW / 2.f;
    float x6 = centerX - btnW / 2.f;
    float x8 = centerX + spacing - btnW / 2.f;
    float yBack = h * 0.86f;

    if (pos.y > y1 && pos.y < y1 + btnH) {
        if (pos.x > x4 && pos.x < x4 + btnW)
            showHighscores(4);
        else if (pos.x > x6 && pos.x < x6 + btnW)
            showHighscores(6);
        else if (pos.x > x8 && pos.x < x8 + btnW)
            showHighscores(8);
    }

    float backX = centerX - btnW / 2.f;
    if (pos.x > backX && pos.x < backX + btnW && pos.y > yBack && pos.y < yBack + btnH)
        resetToMenu();
}

// ================= GAME CLICK =================
void GameGUI::handleClick(sf::Vector2i pos) {

    float btnW = std::min(180.f, window.getSize().x * 0.16f);
    float btnH = std::min(52.f, window.getSize().y * 0.08f);
    float btnY = offsetY + boardSize + 22.f;
    if (btnY + btnH > window.getSize().y - 20.f)
        btnY = window.getSize().y - btnH - 20.f;

    float leftX = offsetX + 12.f;
    float rightX = offsetX + boardSize - btnW - 12.f;

    if (pos.y > btnY && pos.y < btnY + btnH) {
        if (pos.x > leftX && pos.x < leftX + btnW) {
            startGame(size);
            return;
        }
        if (pos.x > rightX && pos.x < rightX + btnW) {
            resetToMenu();
            return;
        }
    }

    if (waitingHide) return;

    int c = (pos.x - offsetX) / cellSize;
    int r = (pos.y - offsetY) / cellSize;

    if (r < 0 || c < 0 || r >= size || c >= size)
        return;

    if (game.isTileMatched(r, c) || game.isTileRevealed(r, c))
        return;

    game.revealTile(r, c);
    flipClock[{r, c}].restart();

    movesCount++;

    if (!hasFirstPick) {
        firstPick = {r, c};
        hasFirstPick = true;
    }
    else {
        secondPick = {r, c};

        int id1 = game.getTileId(firstPick.x, firstPick.y);
        int id2 = game.getTileId(secondPick.x, secondPick.y);

        if (id1 == id2) {
            game.setMatched(firstPick.x, firstPick.y, true);
            game.setMatched(secondPick.x, secondPick.y, true);
        }
        else {
            waitingHide = true;
            hideClock.restart();
        }

        hasFirstPick = false;
    }
}

// ================= UPDATE =================
void GameGUI::update() {

    if (waitingHide &&
        hideClock.getElapsedTime().asSeconds() > 0.7f) {

        game.hideTile(firstPick.x, firstPick.y);
        game.hideTile(secondPick.x, secondPick.y);

        waitingHide = false;
    }

    if (!gameOver && state == State::GAME && game.isFinished()) {
        finishGame();
    }
}

// ================= RENDER =================
void GameGUI::render() {

    window.clear();

    sf::Sprite bg(bgTexture);
    bg.setScale(
        (float)window.getSize().x / bgTexture.getSize().x,
        (float)window.getSize().y / bgTexture.getSize().y
    );

    window.draw(bg);

    if (state == State::MENU)
        drawMenu();
    else if (state == State::HIGHSCORES)
        drawHighscores();
    else {
        drawGameUI();
        drawBoard();

        if (gameOver)
            drawEndGameOverlay();
    }

    window.display();
}

// ================= MENU DRAW =================
void GameGUI::drawMenu() {

    float w = window.getSize().x;
    float h = window.getSize().y;
    float centerX = w / 2.f;

    sf::Text title;
    title.setFont(font);
    title.setString("Select Board Size");
    title.setCharacterSize(56);
    title.setStyle(sf::Text::Bold);
    title.setFillColor(sf::Color::White);
    title.setPosition(centerX - title.getLocalBounds().width / 2.f, h * 0.16f);
    window.draw(title);

    sf::Text subtitle;
    subtitle.setFont(font);
    subtitle.setString("Choose a grid size to begin the game");
    subtitle.setCharacterSize(24);
    subtitle.setFillColor(sf::Color(220, 220, 220));
    subtitle.setPosition(centerX - subtitle.getLocalBounds().width / 2.f, h * 0.24f);
    window.draw(subtitle);

    float btnW = w * 0.26f;
    float btnH = h * 0.09f;
    float startY = h * 0.36f;
    float spacing = btnH + 18.f;

    sf::RectangleShape b1(sf::Vector2f(btnW, btnH));
    sf::RectangleShape b2(sf::Vector2f(btnW, btnH));
    sf::RectangleShape b3(sf::Vector2f(btnW, btnH));
    sf::RectangleShape b4(sf::Vector2f(btnW, btnH));

    b1.setPosition(centerX - btnW / 2.f, startY);
    b2.setPosition(centerX - btnW / 2.f, startY + spacing);
    b3.setPosition(centerX - btnW / 2.f, startY + spacing * 2.f);
    b4.setPosition(centerX - btnW / 2.f, startY + spacing * 3.f);

    b1.setFillColor(sf::Color(80, 120, 255));
    b2.setFillColor(sf::Color(80, 200, 120));
    b3.setFillColor(sf::Color(220, 100, 100));
    b4.setFillColor(sf::Color(180, 140, 240));

    b1.setOutlineThickness(3.f);
    b1.setOutlineColor(sf::Color::White);
    b2.setOutlineThickness(3.f);
    b2.setOutlineColor(sf::Color::White);
    b3.setOutlineThickness(3.f);
    b3.setOutlineColor(sf::Color::White);
    b4.setOutlineThickness(3.f);
    b4.setOutlineColor(sf::Color::White);

    window.draw(b1);
    window.draw(b2);
    window.draw(b3);
    window.draw(b4);

    sf::Text label4;
    label4.setFont(font);
    label4.setString("4 x 4 Grid");
    label4.setCharacterSize(30);
    label4.setFillColor(sf::Color::White);
    label4.setPosition(centerX - label4.getLocalBounds().width / 2.f, startY + btnH * 0.5f - 16.f);
    window.draw(label4);

    sf::Text label6;
    label6.setFont(font);
    label6.setString("6 x 6 Grid");
    label6.setCharacterSize(30);
    label6.setFillColor(sf::Color::White);
    label6.setPosition(centerX - label6.getLocalBounds().width / 2.f, startY + spacing + btnH * 0.5f - 16.f);
    window.draw(label6);

    sf::Text label8;
    label8.setFont(font);
    label8.setString("8 x 8 Grid");
    label8.setCharacterSize(30);
    label8.setFillColor(sf::Color::White);
    label8.setPosition(centerX - label8.getLocalBounds().width / 2.f, startY + spacing * 2.f + btnH * 0.5f - 16.f);
    window.draw(label8);

    sf::Text labelHS;
    labelHS.setFont(font);
    labelHS.setString("View Highscores");
    labelHS.setCharacterSize(28);
    labelHS.setFillColor(sf::Color::White);
    labelHS.setPosition(centerX - labelHS.getLocalBounds().width / 2.f, startY + spacing * 3.f + btnH * 0.5f - 16.f);
    window.draw(labelHS);
}

// ================= HIGHSCORES DRAW =================
void GameGUI::drawHighscores() {
    float w = window.getSize().x;
    float h = window.getSize().y;
    float centerX = w / 2.f;

    sf::Text title;
    title.setFont(font);
    title.setString("Highscores");
    title.setCharacterSize(52);
    title.setStyle(sf::Text::Bold);
    title.setFillColor(sf::Color::White);
    title.setPosition(centerX - title.getLocalBounds().width / 2.f, h * 0.08f);
    window.draw(title);

    sf::Text subtitle;
    subtitle.setFont(font);
    subtitle.setString("Board size: " + std::to_string(selectedHighscoreSize) + " x " + std::to_string(selectedHighscoreSize));
    subtitle.setCharacterSize(24);
    subtitle.setFillColor(sf::Color(220, 220, 220));
    subtitle.setPosition(centerX - subtitle.getLocalBounds().width / 2.f, h * 0.16f);
    window.draw(subtitle);

    float btnW = w * 0.18f;
    float btnH = h * 0.08f;
    float y1 = h * 0.26f;
    float spacing = btnW + 16.f;

    sf::RectangleShape b4(sf::Vector2f(btnW, btnH));
    sf::RectangleShape b6(sf::Vector2f(btnW, btnH));
    sf::RectangleShape b8(sf::Vector2f(btnW, btnH));
    sf::RectangleShape back(sf::Vector2f(btnW, btnH));

    b4.setPosition(centerX - spacing - btnW / 2.f, y1);
    b6.setPosition(centerX - btnW / 2.f, y1);
    b8.setPosition(centerX + spacing - btnW / 2.f, y1);
    back.setPosition(centerX - btnW / 2.f, h * 0.86f);

    b4.setFillColor(sf::Color(80, 120, 255));
    b6.setFillColor(sf::Color(80, 200, 120));
    b8.setFillColor(sf::Color(220, 100, 100));
    back.setFillColor(sf::Color(200, 200, 200));

    b4.setOutlineThickness(2.f);
    b4.setOutlineColor(sf::Color::White);
    b6.setOutlineThickness(2.f);
    b6.setOutlineColor(sf::Color::White);
    b8.setOutlineThickness(2.f);
    b8.setOutlineColor(sf::Color::White);
    back.setOutlineThickness(2.f);
    back.setOutlineColor(sf::Color(80, 80, 80));

    window.draw(b4);
    window.draw(b6);
    window.draw(b8);
    window.draw(back);

    sf::Text t4;
    t4.setFont(font);
    t4.setString("4 x 4");
    t4.setCharacterSize(24);
    t4.setFillColor(sf::Color::White);
    t4.setPosition(b4.getPosition().x + (btnW - t4.getLocalBounds().width) / 2.f, y1 + (btnH - 24.f) / 2.f - 4.f);
    window.draw(t4);

    sf::Text t6;
    t6.setFont(font);
    t6.setString("6 x 6");
    t6.setCharacterSize(24);
    t6.setFillColor(sf::Color::White);
    t6.setPosition(b6.getPosition().x + (btnW - t6.getLocalBounds().width) / 2.f, y1 + (btnH - 24.f) / 2.f - 4.f);
    window.draw(t6);

    sf::Text t8;
    t8.setFont(font);
    t8.setString("8 x 8");
    t8.setCharacterSize(24);
    t8.setFillColor(sf::Color::White);
    t8.setPosition(b8.getPosition().x + (btnW - t8.getLocalBounds().width) / 2.f, y1 + (btnH - 24.f) / 2.f - 4.f);
    window.draw(t8);

    sf::Text backLabel;
    backLabel.setFont(font);
    backLabel.setString("Back");
    backLabel.setCharacterSize(24);
    backLabel.setFillColor(sf::Color::Black);
    backLabel.setPosition(back.getPosition().x + (btnW - backLabel.getLocalBounds().width) / 2.f, back.getPosition().y + (btnH - 24.f) / 2.f - 4.f);
    window.draw(backLabel);

    float listY = h * 0.36f;
    if (highscoreList.empty()) {
        sf::Text emptyText;
        emptyText.setFont(font);
        emptyText.setCharacterSize(24);
        emptyText.setFillColor(sf::Color(220, 220, 220));
        emptyText.setString("No high scores yet. Play a game to add your name!");
        emptyText.setPosition(centerX - emptyText.getLocalBounds().width / 2.f, listY);
        window.draw(emptyText);
    }
    else {
        for (size_t i = 0; i < highscoreList.size() && i < 8; i++) {
            const Score &s = highscoreList[i];

            sf::Text scoreText;
            scoreText.setFont(font);
            scoreText.setCharacterSize(24);
            scoreText.setFillColor(sf::Color::White);
            scoreText.setString(std::to_string(i + 1) + ". " + s.name + " - " + std::to_string((int)s.time) + "s");
            scoreText.setPosition(centerX - scoreText.getLocalBounds().width / 2.f, listY + i * 34.f);
            window.draw(scoreText);
        }
    }
}

void GameGUI::drawEndGameOverlay() {
    float w = window.getSize().x;
    float h = window.getSize().y;
    float centerX = w / 2.f;
    float centerY = h / 2.f;

    sf::RectangleShape overlay(sf::Vector2f(w * 0.72f, h * 0.48f));
    overlay.setFillColor(sf::Color(10, 10, 30, 220));
    overlay.setOutlineThickness(3.f);
    overlay.setOutlineColor(sf::Color::White);
    overlay.setPosition(centerX - overlay.getSize().x / 2.f, centerY - overlay.getSize().y / 2.f);
    window.draw(overlay);

    sf::Text title;
    title.setFont(font);
    title.setString("You Won!");
    title.setCharacterSize(48);
    title.setStyle(sf::Text::Bold);
    title.setFillColor(sf::Color::White);
    title.setPosition(centerX - title.getLocalBounds().width / 2.f, overlay.getPosition().y + 30.f);
    window.draw(title);

    sf::Text timeText;
    timeText.setFont(font);
    timeText.setString("Time: " + std::to_string((int)game.getElapsedSeconds()) + " seconds");
    timeText.setCharacterSize(28);
    timeText.setFillColor(sf::Color::White);
    timeText.setPosition(centerX - timeText.getLocalBounds().width / 2.f, title.getPosition().y + 70.f);
    window.draw(timeText);

    sf::Text movesText;
    movesText.setFont(font);
    movesText.setString("Moves: " + std::to_string(movesCount));
    movesText.setCharacterSize(28);
    movesText.setFillColor(sf::Color::White);
    movesText.setPosition(centerX - movesText.getLocalBounds().width / 2.f, timeText.getPosition().y + 40.f);
    window.draw(movesText);

    sf::Text prompt;
    prompt.setFont(font);
    prompt.setString("Enter your name, then press Enter:");
    prompt.setCharacterSize(24);
    prompt.setFillColor(sf::Color(220, 220, 220));
    prompt.setPosition(centerX - prompt.getLocalBounds().width / 2.f, movesText.getPosition().y + 50.f);
    window.draw(prompt);

    sf::RectangleShape inputBox(sf::Vector2f(overlay.getSize().x * 0.7f, 52.f));
    inputBox.setFillColor(sf::Color(255, 255, 255, 230));
    inputBox.setOutlineThickness(2.f);
    inputBox.setOutlineColor(sf::Color(100, 100, 100));
    inputBox.setPosition(centerX - inputBox.getSize().x / 2.f, prompt.getPosition().y + 60.f);
    window.draw(inputBox);

    sf::Text nameText;
    nameText.setFont(font);
    nameText.setString(playerNameInput.empty() ? "PLAYER" : playerNameInput);
    nameText.setCharacterSize(28);
    nameText.setFillColor(sf::Color::Black);
    nameText.setPosition(inputBox.getPosition().x + 16.f, inputBox.getPosition().y + 10.f);
    window.draw(nameText);
}

// ================= UI =================
void GameGUI::drawGameUI() {

    sf::Text title;
    title.setFont(font);
    title.setString("Memory Game");
    title.setCharacterSize(44);
    title.setStyle(sf::Text::Bold);
    title.setFillColor(sf::Color::White);
    title.setOutlineColor(sf::Color(40, 40, 40));
    title.setOutlineThickness(2.f);
    title.setPosition(window.getSize().x / 2.f - title.getLocalBounds().width / 2.f, 18.f);
    window.draw(title);

    sf::Text moves;
    moves.setFont(font);
    moves.setString("MOVES\n" + std::to_string(movesCount));
    moves.setCharacterSize(26);
    moves.setStyle(sf::Text::Bold);
    moves.setFillColor(sf::Color::White);
    moves.setOutlineColor(sf::Color(50, 50, 50));
    moves.setOutlineThickness(1.f);
    moves.setPosition(32.f, 18.f);
    moves.setRotation(-10.f);
    window.draw(moves);

    sf::Text time;
    time.setFont(font);
    time.setString("TIME\n" + std::to_string((int)game.getElapsedSeconds()));
    time.setCharacterSize(26);
    time.setStyle(sf::Text::Bold);
    time.setFillColor(sf::Color::White);
    time.setOutlineColor(sf::Color(50, 50, 50));
    time.setOutlineThickness(1.f);
    time.setPosition(window.getSize().x - 162.f, 18.f);
    time.setRotation(10.f);
    window.draw(time);

    float btnW = std::min(180.f, window.getSize().x * 0.16f);
    float btnH = std::min(52.f, window.getSize().y * 0.08f);
    float btnY = offsetY + boardSize + 22.f;
    if (btnY + btnH > window.getSize().y - 20.f)
        btnY = window.getSize().y - btnH - 20.f;

    float leftX = offsetX + 12.f;
    float rightX = offsetX + boardSize - btnW - 12.f;

    sf::RectangleShape replayBtn(sf::Vector2f(btnW, btnH));
    replayBtn.setPosition(leftX, btnY);
    replayBtn.setFillColor(sf::Color(80, 120, 255));
    replayBtn.setOutlineThickness(2.f);
    replayBtn.setOutlineColor(sf::Color::White);
    window.draw(replayBtn);

    sf::Text replayText;
    replayText.setFont(font);
    replayText.setString("Replay");
    replayText.setCharacterSize(22);
    replayText.setFillColor(sf::Color::White);
    replayText.setPosition(leftX + (btnW - replayText.getLocalBounds().width) / 2.f, btnY + (btnH - replayText.getLocalBounds().height) / 2.f - 6.f);
    window.draw(replayText);

    sf::RectangleShape homeBtn(sf::Vector2f(btnW, btnH));
    homeBtn.setPosition(rightX, btnY);
    homeBtn.setFillColor(sf::Color(220, 100, 100));
    homeBtn.setOutlineThickness(2.f);
    homeBtn.setOutlineColor(sf::Color::White);
    window.draw(homeBtn);

    sf::Text homeText;
    homeText.setFont(font);
    homeText.setString("Home");
    homeText.setCharacterSize(22);
    homeText.setFillColor(sf::Color::White);
    homeText.setPosition(rightX + (btnW - homeText.getLocalBounds().width) / 2.f, btnY + (btnH - homeText.getLocalBounds().height) / 2.f - 6.f);
    window.draw(homeText);
}

// ================= BOARD (FIXED SIZE + REAL FLIP) =================
void GameGUI::drawBoard() {

    sf::RectangleShape boardBg(sf::Vector2f(boardSize, boardSize));
    boardBg.setPosition(offsetX, offsetY);
    boardBg.setFillColor(sf::Color(0, 0, 0, 120));
    window.draw(boardBg);

    float cardW = cellSize - gap;
    float cardH = cellSize - gap;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {

            int tileId = game.getTileId(i, j);
            auto key = std::make_pair(i, j);

            bool showFront = (game.isTileMatched(i, j) || game.isTileRevealed(i, j));
            bool animating = flipClock.count(key);
            float flip = 1.f;
            int safeId = (tileId >= 0 && tileId < static_cast<int>(images.size())) ? tileId : 0;
            sf::Texture *tex = showFront ? &images[safeId] : &backTexture;

            if (animating) {
                float ttime = flipClock[key].getElapsedTime().asSeconds();
                const float duration = 0.3f;

                if (ttime < duration) {
                    if (ttime < duration / 2.f) {
                        flip = 1.f - (ttime / (duration / 2.f));
                        tex = &backTexture;
                    }
                    else {
                        flip = (ttime - duration / 2.f) / (duration / 2.f);
                        tex = &images[safeId];
                    }
                }
                else {
                    flip = 1.f;
                    tex = showFront ? &images[safeId] : &backTexture;
                }
            }

            sf::RectangleShape card(sf::Vector2f(cardW, cardH));
            card.setTexture(tex);
            card.setTextureRect(sf::IntRect(0, 0, tex->getSize().x, tex->getSize().y));
            card.setOrigin(cardW / 2.f, cardH / 2.f);
            card.setScale(flip, 1.f);

            float x = offsetX + j * cellSize + cellSize / 2.f;
            float y = offsetY + i * cellSize + cellSize / 2.f;
            card.setPosition(x, y);

            if (flip < 0.15f) {
                card.setFillColor(sf::Color(190, 190, 190));
                card.setOutlineThickness(2.f);
                card.setOutlineColor(sf::Color(220, 220, 220));
            }
            else {
                card.setFillColor(sf::Color::White);
                card.setOutlineThickness(2.f);
                card.setOutlineColor(sf::Color(100, 100, 100));
            }

            window.draw(card);
        }
    }
}