#pragma once
#include <SFML/Graphics.hpp>

class Tile {
private:
    int id;
    bool revealed;
    bool matched;

public:
    Tile();
    Tile(int i);

    int getId() const;

    bool isRevealed() const;
    bool isMatched() const;

    void reveal();
    void hide();
    void setMatched(bool m);
};