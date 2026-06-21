#pragma once
#include <vector>
#include "Tile.h"

class Board {
private:
    int size;
    std::vector<std::vector<Tile>> grid;

public:
    Board(int s);

    void initialize();

    bool isFinished() const;

    Tile& getTile(int r, int c);
    const Tile& getTile(int r, int c) const;
    int getSize() const;
};