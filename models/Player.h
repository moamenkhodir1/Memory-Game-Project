#pragma once
#include <string>
using namespace std;

class Player {
private:
    string name;

public:
    Player(string n);

    string getName() const;
};