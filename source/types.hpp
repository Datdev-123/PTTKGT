#ifndef TYPES_HPP
#define TYPES_HPP

#include <climits>

const int MAXM = 500; // change if needed, document in README

struct Ad
{
    int id;
    long long profit;
    long long cost;
};

// globals defined in io.cpp
extern int M;            // số lượng phần tử
extern long long Budget; // ngân sách
extern Ad ads[MAXM];     // mảng ads

#endif // TYPES_HPP
