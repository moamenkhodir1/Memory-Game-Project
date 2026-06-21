#include "Board.h"
#include <algorithm>
#include <random>
#include <iostream>

Board::Board(int s) : size(s) {
    grid.resize(size, std::vector<Tile>(size));
}

int Board::getSize() const {
    return size;
}

void Board::initialize() {
    int pairs = (size * size) / 2;

    std::vector<int> ids;

    for (int i = 0; i < pairs; i++) {
        ids.push_back(i);
        ids.push_back(i);
    }

    std::random_device rd;
    std::mt19937 g(rd());

    std::shuffle(ids.begin(), ids.end(), g);

    int k = 0;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            grid[i][j] = Tile(ids[k++]);
        }
    }
}

Tile& Board::getTile(int r, int c) {
    return grid[r][c];
}

const Tile& Board::getTile(int r, int c) const {
    return grid[r][c];
}

bool Board::isFinished() const {
    for (auto &row : grid)
        for (auto &t : row)
            if (!t.isMatched())
                return false;
    return true;
}