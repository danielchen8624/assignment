module;

#include <iostream>
#include <string>
#include <vector>

module board;

import player;

using namespace std;

// square order starts at collect osap and follows movement
Board::Board() : squares{
    {"COLLECT OSAP"},
    {"AL", PropertyType::academic, 40, 2, Block::arts1},
    {"SLC"},
    {"ML", PropertyType::academic, 60, 4, Block::arts1},
    {"TUITION"},
    {"MKV", PropertyType::residence, 200},
    {"ECH", PropertyType::academic, 100, 6, Block::arts2},
    {"NEEDLES HALL"},
    {"PAS", PropertyType::academic, 100, 6, Block::arts2},
    {"HH", PropertyType::academic, 120, 8, Block::arts2},
    {"DC TIMS LINE"},
    {"RCH", PropertyType::academic, 140, 10, Block::eng},
    {"PAC", PropertyType::gym, 150},
    {"DWE", PropertyType::academic, 140, 10, Block::eng},
    {"CPH", PropertyType::academic, 160, 12, Block::eng},
    {"UWP", PropertyType::residence, 200},
    {"LHI", PropertyType::academic, 180, 14, Block::health},
    {"SLC"},
    {"BMH", PropertyType::academic, 180, 14, Block::health},
    {"OPT", PropertyType::academic, 200, 16, Block::health},
    {"GOOSE NESTING"},
    {"EV1", PropertyType::academic, 220, 18, Block::env},
    {"NEEDLES HALL"},
    {"EV2", PropertyType::academic, 220, 18, Block::env},
    {"EV3", PropertyType::academic, 240, 20, Block::env},
    {"V1", PropertyType::residence, 200},
    {"PHYS", PropertyType::academic, 260, 22, Block::sci1},
    {"B1", PropertyType::academic, 260, 22, Block::sci1},
    {"CIF", PropertyType::gym, 150},
    {"B2", PropertyType::academic, 280, 24, Block::sci1},
    {"GO TO TIMS"},
    {"EIT", PropertyType::academic, 300, 26, Block::sci2},
    {"ESC", PropertyType::academic, 300, 26, Block::sci2},
    {"SLC"},
    {"C2", PropertyType::academic, 320, 28, Block::sci2},
    {"REV", PropertyType::residence, 200},
    {"NEEDLES HALL"},
    {"MC", PropertyType::academic, 350, 35, Block::math},
    {"COOP FEE"},
    {"DC", PropertyType::academic, 400, 50, Block::math}
} {}

void Board::print_cell(ostream &out, const string &text) const {
    out << '|' << text << string(width - text.size(), ' ');
}

string Board::pieces_at(int position, const vector<Player> &players) const {
    string pieces;
    for (const Player &player : players) {
        if (player.position == position) {
            pieces += player.piece;
        }
    }
    return pieces;
}

void Board::print_edge(ostream &out, int start, int step,
                       const vector<Player> &players) const {
    out << string(edge_length, '-') << '\n';

    for (int i = 0; i <= spaces_per_side; ++i) {
        print_cell(out, squares[start + i * step].name);
    }
    out << "|\n";

    for (int i = 0; i <= spaces_per_side; ++i) {
        print_cell(out, pieces_at(start + i * step, players));
    }
    out << "|\n";

    out << string(edge_length, '-') << '\n';
}

const Square &Board::at(int position) const {
    return squares[position];
}

void Board::set_owner(int position, int owner) {
    squares[position].owner = owner;
}

int Board::owned_count(int owner, PropertyType type) const {
    int count = 0;
    for (const Square &square : squares) {
        if (square.type == type && square.owner == owner) {
            ++count;
        }
    }
    return count;
}

bool Board::owns_block(int owner, Block block) const {
    for (const Square &square : squares) {
        if (square.block == block && square.owner != owner) {
            return false;
        }
    }
    return true;
}

void Board::print(ostream &out, const vector<Player> &players) const {
    print_edge(out, top_left, 1, players);

    // left indices decrease and right indices increase as rows go down
    for (int row = 1; row < spaces_per_side; ++row) {
        int left = top_left - row;
        int right = top_right + row;

        print_cell(out, squares[left].name);
        out << '|' << string(center_width, ' ');
        print_cell(out, squares[right].name);
        out << "|\n";

        print_cell(out, pieces_at(left, players));
        out << '|' << string(center_width, ' ');
        print_cell(out, pieces_at(right, players));
        out << "|\n";
    }

    print_edge(out, tims_position, -1, players);
}
