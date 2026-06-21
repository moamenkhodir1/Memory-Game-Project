#include "Game.h"
#include <ctime>

using namespace std;

Game::Game(int size, string name)
    : board(size), player(name), startTime(time(0)), finished(false), finalTime(0.0) {}

void Game::startNewGame(int s, const std::string &playerName) {
    board = Board(s);
    board.initialize();
    player = Player(playerName);
    startTime = time(0);
    finished = false;
    finalTime = 0.0;
}

int Game::getSize() const {
    return board.getSize();
}

bool Game::isTileMatched(int r, int c) const {
    return board.getTile(r, c).isMatched();
}

bool Game::isTileRevealed(int r, int c) const {
    return board.getTile(r, c).isRevealed();
}

int Game::getTileId(int r, int c) const {
    return board.getTile(r, c).getId();
}

void Game::revealTile(int r, int c) {
    board.getTile(r, c).reveal();
}

void Game::hideTile(int r, int c) {
    board.getTile(r, c).hide();
}

void Game::setMatched(int r, int c, bool matched) {
    board.getTile(r, c).setMatched(matched);
    if (board.isFinished() && !finished) {
        finished = true;
        finalTime = difftime(time(0), startTime);
    }
}

bool Game::isFinished() const {
    return board.isFinished();
}

double Game::getElapsedSeconds() const {
    if (finished) {
        return finalTime;
    }
    return difftime(time(0), startTime);
}

void Game::setPlayerName(const std::string &name) {
    player = Player(name);
}

std::string Game::getPlayerName() const {
    return player.getName();
}

void Game::saveScore(const std::string &name, double time) {
    sm.saveScore(name, board.getSize(), time);
}

std::vector<Score> Game::loadScores(int size) {
    return sm.loadScores(size);
}