module;

#include <iosfwd>
#include <random>
#include <vector>

export module game;

import board;
import player;

export class Game {
    static const int die_sides = 6;
    static const int doubles_limit = 3;
    static const int osap_reward = 200;
    static const int monopoly_multiplier = 2;
    static const int all_gyms = 2;
    static const int one_gym_multiplier = 4;
    static const int both_gym_multiplier = 10;

    Board board;
    std::vector<Player> players;
    int current = 0;
    int doubles = 0;
    bool can_roll = true;
    std::mt19937 rng;

    int roll_die();
    int rent_for(const Square &square, std::ostream &out);
    void collect_rent(const Square &square, std::ostream &out);

public:
    explicit Game(std::vector<Player> players);

    void print_board(std::ostream &out) const;
    bool roll(std::ostream &out);
    bool roll(int first, int second, std::ostream &out);
    void buy(std::ostream &out);
    void next(std::ostream &out);
    void assets(std::ostream &out, bool show_all) const;
};
