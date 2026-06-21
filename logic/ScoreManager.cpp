#include "ScoreManager.h"
#include <fstream>
#include <algorithm>
#include <filesystem>

void ScoreManager::saveScore(std::string name, int size, double time) {

    std::filesystem::create_directories("data");
    std::string file = "data/highscore_" + std::to_string(size) + "x" + std::to_string(size) + ".txt";

    std::ofstream out(file, std::ios::app);
    if (out.is_open()) {
        out << name << " " << time << "\n";
        out.close();
    }
}

std::vector<Score> ScoreManager::loadScores(int size) {

    std::filesystem::create_directories("data");
    std::string file = "data/highscore_" + std::to_string(size) + "x" + std::to_string(size) + ".txt";

    std::ifstream in(file);

    std::vector<Score> scores;
    Score s;

    while (in >> s.name >> s.time) {
        scores.push_back(s);
    }

    std::sort(scores.begin(), scores.end(),
              [](Score a, Score b) {
                  return a.time < b.time;
              });

    return scores;
}