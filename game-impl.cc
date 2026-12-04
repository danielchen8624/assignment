module;

#include <iostream>
#include <random>
#include <utility>
#include <vector>

module game;

import board;
import player;

using namespace std;

Game::Game(vector<Player> players)
    : players{move(players)}, rng{random_device{}()} {}

bool Game::roll(ostream &out) {
    if (!can_roll) {
        out << "Use next to end your turn.\n";
        return false;
    }

    int first = roll_die();
    int second = roll_die();
    return roll(first, second, out);
}

int Game::roll_die() {
    uniform_int_distribution<int> die{1, die_sides};
    return die(rng);
}

int Game::rent_for(const Square &square, ostream &out) {
    if (square.type == PropertyType::academic) {
        int tuition = square.base_tuition;

        // double base tuition for complete monopoly
        if (board.owns_block(square.owner, square.block)) {
            tuition *= monopoly_multiplier;
        }

        return tuition;
    }
    else if (square.type == PropertyType::residence) {
        const int rent_by_count[] = {25, 50, 100, 200};
        int count = board.owned_count(square.owner, PropertyType::residence);
        return rent_by_count[count - 1];
    }
    else {
        // use fresh dice for gym fee
        int first = roll_die();
        int second = roll_die();
        int count = board.owned_count(square.owner, PropertyType::gym);
        out << "Gym dice: " << first << " and " << second << ".\n";

        int fee = (first + second) * one_gym_multiplier;
        if (count == all_gyms) {
            fee = (first + second) * both_gym_multiplier;
        }
        return fee;
    }
}

void Game::collect_rent(const Square &square, ostream &out) {
    Player &player = players[current];
    Player &owner = players[square.owner];
    int rent = rent_for(square, out);

    if (player.money < rent) {
        out << player.name << " owes " << owner.name << " $" << rent
            << " and cannot pay. Debt handling still needs to be added.\n";
        return;
    }

    player.money -= rent;
    owner.money += rent;

    out << player.name << " pays " << owner.name << " $" << rent;
    if (square.type == PropertyType::academic) {
        out << " in tuition.\n";
    }
    else {
        out << " in rent.\n";
    }
}

void Game::print_board(ostream &out) const {
    board.print(out, players);
    out << "Current player: " << players[current].name << '\n';
}

// return true if landing gives player option to buy
bool Game::roll(int first, int second, ostream &out) {
    if (!can_roll) {
        out << "Use next to end your turn.\n";
        return false;
    }

    Player &player = players[current];
    out << player.name << " rolled " << first << " and " << second << ".\n";

    if (first == second) {
        ++doubles;
        if (doubles == doubles_limit) {
            player.position = Board::tims_position;
            player.tims_turns = 0;
            can_roll = false;
            out << "Three doubles. Go to DC Tims Line.\n";
            return false;
        }
    }
    else {
        can_roll = false;
    }

    long long distance = player.position + static_cast<long long>(first) + second;

    // count full laps before wrapping position back onto board
    long long laps = distance / Board::size;
    player.position = distance % Board::size;

    if (laps > 0) {
        long long reward = osap_reward * laps;
        player.money += reward;
        out << player.name << " collects $" << reward << " in OSAP.\n";
    }

    const Square &square = board.at(player.position);
    out << player.name << " lands on " << square.name << ".\n";

    if (square.type == PropertyType::none || square.owner == current) {
        return false;
    }
    if (square.owner != Square::bank) {
        collect_rent(square, out);
        return false;
    }
    if (player.money < square.price) {
        out << player.name << " cannot afford " << square.name << ".\n";
        return false;
    }

    out << "Buy " << square.name << " for $" << square.price << "? (yes/no): ";
    return true;
}

void Game::buy(ostream &out) {
    Player &player = players[current];
    const Square &square = board.at(player.position);

    if (square.type == PropertyType::none || square.owner != Square::bank ||
        player.money < square.price) {
        out << "Cannot buy this square.\n";
        return;
    }

    player.money -= square.price;
    board.set_owner(player.position, current);
    out << player.name << " buys " << square.name << " for $" << square.price << ".\n";
}

void Game::next(ostream &out) {
    if (can_roll) {
        out << "Roll before ending your turn.\n";
        return;
    }

    current = (current + 1) % players.size();
    doubles = 0;
    can_roll = true;
}

void Game::assets(ostream &out, bool show_all) const {
    for (int i = 0; i < static_cast<int>(players.size()); ++i) {
        if (!show_all && i != current) {
            continue;
        }

        out << players[i].name << ": $" << players[i].money << '\n';
        for (int position = 0; position < Board::size; ++position) {
            const Square &square = board.at(position);
            if (square.owner == i) {
                out << "  " << square.name << '\n';
            }
        }
    }
}
