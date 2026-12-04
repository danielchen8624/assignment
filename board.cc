module;

#include <iosfwd>
#include <string>
#include <vector>

export module board;

import player;

export enum class PropertyType { none, academic, residence, gym };
export enum class Block { none, arts1, arts2, eng, health, env, sci1, sci2, math };

export struct Square {
    static const int bank = -1;

    std::string name;
    PropertyType type = PropertyType::none;
    int price = 0;
    int base_tuition = 0;
    Block block = Block::none;
    int owner = bank; // player index for owned property
};

export class Board {
public:
    static const int size = 40;
    static const int tims_position = size / 4;

    Board();

    const Square &at(int position) const;
    void set_owner(int position, int owner);
    int owned_count(int owner, PropertyType type) const;
    bool owns_block(int owner, Block block) const;
    void print(std::ostream &out, const std::vector<Player> &players) const;

private:
    static const int spaces_per_side = size / 4;
    static const int top_left = 2 * spaces_per_side;
    static const int top_right = 3 * spaces_per_side;
    static const int width = 14;
    static const int edge_length = (spaces_per_side + 1) * (width + 1) + 1;
    static const int center_width = (spaces_per_side - 1) * (width + 1) - 1;

    Square squares[size];

    void print_cell(std::ostream &out, const std::string &text) const;
    std::string pieces_at(int position, const std::vector<Player> &players) const;
    void print_edge(std::ostream &out, int start, int step,
                    const std::vector<Player> &players) const;
};
