#include <iostream>
#include "dp_knapsack.hpp"

using namespace std;

void readInput(const char *filename);

int main(int argc, char **argv)
{
    if (argc < 3)
    {
        cout << "Usage: ./knapsack <input_file> <mode>\n";
        cout << "Modes: dp\n";
        return 0;
    }

    readInput(argv[1]);
    string mode = argv[2];

    if (mode == "dp")
        solveDP();
    else
        cout << "Mode not supported.\n";

    return 0;
}
