module;

#include <string>

export module player;

using namespace std;

export struct Player {
    static const int starting_money = 1500;
    static const int outside_tims = -1;

    string name;
    char piece;
    long long money = starting_money;
    int position = 0;
    int cups = 0;
    int tims_turns = outside_tims;
};
