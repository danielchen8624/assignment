#include <iostream>
#include <string>

import controller;

using namespace std;

int main(int argc, char *argv[])
{
    bool testing = false;

    for (int i = 1; i < argc; ++i)
    {
        string arg = argv[i];

        if (arg == "-testing")
        {
            testing = true;
        }
        else
        {
            cerr << "Unknown option: " << arg << '\n';
            return 1;
        }
    }

    return run_game(cin, cout, testing);
}