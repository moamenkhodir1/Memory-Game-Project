#include "Tile.h"

Tile::Tile() {
    id = 0;
    revealed = false;
    matched = false;
}

Tile::Tile(int i) {
    id = i;
    revealed = false;
    matched = false;
}

int Tile::getId() const {
    return id;
}

bool Tile::isRevealed() const {
    return revealed;
}

bool Tile::isMatched() const {
    return matched;
}

void Tile::reveal() {
    revealed = true;
}

void Tile::hide() {
    revealed = false;
}

void Tile::setMatched(bool m) {
    matched = m;
}