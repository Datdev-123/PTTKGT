#include "types.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <cctype>

using namespace std;

int M = 0;
long long Budget = 0;
Ad ads[MAXM];

static inline string lower_str(const string &s)
{
    string r = s;
    for (size_t i = 0; i < r.size(); ++i)
        r[i] = (char)tolower(r[i]);
    return r;
}

// Đọc file input dạng:
// mỗi dòng item: id profit cost
// hoặc 1 dòng: Budget <SỐ>
// Dòng rỗng hoặc khoảng trắng sẽ bỏ qua.
void readInput(const char *filename)
{
    ifstream fi(filename);
    if (!fi)
    {
        cerr << "Error: cannot open input file: " << filename << "\n";
        exit(1);
    }

    M = 0;
    Budget = 0;
    string token;
    while (fi >> token)
    {
        string low = lower_str(token);
        if (low == "budget")
        {
            long long b;
            if (!(fi >> b))
            {
                cerr << "Error: Budget value missing or invalid\n";
                exit(1);
            }
            Budget = b;
        }
        else
        {
            // token is id
            if (M >= MAXM)
            {
                cerr << "Error: exceed MAXM (" << MAXM << ")\n";
                exit(1);
            }
            int id = 0;
            try
            {
                id = stoi(token);
            }
            catch (...)
            {
                cerr << "Error: invalid id token: " << token << "\n";
                exit(1);
            }
            long long p = 0, c = 0;
            if (!(fi >> p >> c))
            {
                cerr << "Error: missing profit/cost for id " << id << "\n";
                exit(1);
            }
            ads[M].id = id;
            ads[M].profit = p;
            ads[M].cost = c;
            M++;
        }
    }
    fi.close();
}
