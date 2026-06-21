#pragma once
#include <string>
#include <vector>

struct Score {
    std::string name;
    double time;
};

class ScoreManager {
public:
    void saveScore(std::string name, int size, double time);
    std::vector<Score> loadScores(int size);
};