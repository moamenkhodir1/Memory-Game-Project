#include "Player.h"

Player::Player(string n) {
    name = n;
}

string Player::getName() const {
    return name;
}