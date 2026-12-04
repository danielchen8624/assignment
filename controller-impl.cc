module;

#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

module controller;

import game;
import player;

using namespace std;

bool read_purchase(istream &in, ostream &out, Game &game)
{
    string answer;
    while (getline(in, answer))
    {
        istringstream response{answer};
        string choice, extra;

        if (response >> choice && !(response >> extra))
        {
            if (choice == "yes" || choice == "y")
            {
                game.buy(out);
                return true;
            }
            if (choice == "no" || choice == "n")
            {
                return true;
            }
        }

        out << "Enter yes or no: ";
    }
    return false;
}

int run_game(istream &in, ostream &out, bool testing)
{
    const int min_players = 2;
    const int max_players = 6;
    int player_count = 0;
    out << "Number of players (2-6): ";

    if (!(in >> player_count) || player_count < min_players || player_count > max_players)
    {
        out << "Expected 2 to 6 players.\n";
        return 1;
    }

    vector<Player> players;
    string used_pieces;
    const string allowed_pieces = "GBDPS$LT";

    for (int i = 0; i < player_count; ++i)
    {
        string name, piece;
        out << "Player " << i + 1 << " name and piece (" << allowed_pieces << "): ";

        if (!(in >> name >> piece))
        {
            return 1;
        }

        bool valid = name != "BANK" && piece.size() == 1 &&
                     allowed_pieces.find(piece) != string::npos &&
                     used_pieces.find(piece) == string::npos;

        for (const Player &player : players)
        {
            if (player.name == name)
            {
                valid = false;
            }
        }

        if (!valid)
        {
            out << "Choose a unique name and unused piece.\n";
            --i;
            continue;
        }

        used_pieces += piece;
        players.push_back(Player{name, piece[0]});
    }

    Game game{move(players)};
    game.print_board(out);

    string line;
    getline(in, line); // clear newline after player setup

    while (getline(in, line))
    {
        istringstream input{line};
        string cmd;
        if (!(input >> cmd))
        {
            continue;
        }

        if (cmd == "roll")
        {
            bool purchase;
            input >> ws;

            if (input.eof())
            {
                purchase = game.roll(out);
            }
            else
            {
                int first, second;
                string extra;

                if (!testing || !(input >> first >> second) ||
                    first < 0 || second < 0 || input >> extra)
                {
                    out << "Use roll, or roll <die1> <die2> in testing mode.\n";
                    continue;
                }

                purchase = game.roll(first, second, out);
            }

            // finish purchase decision before reading next command
            if (purchase && !read_purchase(in, out, game))
            {
                break;
            }

            game.print_board(out);
        }
        else if (cmd == "next")
        {
            game.next(out);
            game.print_board(out);
        }
        else if (cmd == "assets")
        {
            game.assets(out, false);
        }
        else if (cmd == "all")
        {
            game.assets(out, true);
        }
        else
        {
            out << "Unknown command: " << cmd << '\n';
        }
    }

    return 0;
}
