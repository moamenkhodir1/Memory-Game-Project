#pragma once

#include "models/Board.h"
#include "models/Player.h"
#include "logic/ScoreManager.h"
#include <ctime>
#include <string>

class Game {
private:
    Board board;
    Player player;
    ScoreManager sm;
    time_t startTime;
    bool finished;
    double finalTime;

public:
    Game(int size, std::string name);

    void startNewGame(int size, const std::string &playerName = "Player");

    int getSize() const;
    bool isTileMatched(int r, int c) const;
    bool isTileRevealed(int r, int c) const;
    int getTileId(int r, int c) const;

    void revealTile(int r, int c);
    void hideTile(int r, int c);
    void setMatched(int r, int c, bool matched = true);

    bool isFinished() const;
    double getElapsedSeconds() const;

    void setPlayerName(const std::string &name);
    std::string getPlayerName() const;

    void saveScore(const std::string &name, double time);
    std::vector<Score> loadScores(int size);
};