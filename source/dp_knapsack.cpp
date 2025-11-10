#include "dp_knapsack.hpp"
#include "types.hpp"

#include <iostream>
#include <chrono>
#include <climits>
#include <cstdint>
#include <new>

using namespace std;

void solveDP()
{
    using Clock = chrono::high_resolution_clock;
    auto t0 = Clock::now();

    if (M <= 0)
    {
        cerr << "DP: no items (M=0)\n";
        return;
    }
    if (Budget < 0)
    {
        cerr << "DP: invalid Budget < 0\n";
        return;
    }

    long long rows = (long long)M + 1;
    long long cols = (long long)Budget + 1;

    // Memory check threshold (tunable)
    const long long MEM_LIMIT = 800LL * 1024 * 1024; // 800 MB
    bool overflow = false;
    long long needed = 0;
    if (rows > 0 && cols > 0)
    {
        if (rows > LLONG_MAX / cols)
            overflow = true;
        else
        {
            needed = rows * cols * (long long)sizeof(long long);
        }
    }

    if (overflow || needed > MEM_LIMIT)
    {
        cerr << "DP: required memory too large. Estimated bytes: ";
        if (overflow)
            cerr << "(overflow)";
        else
            cerr << needed;
        cerr << "\nConsider DP-by-profit or heuristics.\n";
        return;
    }

    // allocate dp
    long long **dp = nullptr;
    try
    {
        dp = new long long *[M + 1];
        for (int i = 0; i <= M; ++i)
        {
            dp[i] = new long long[Budget + 1];
        }
    }
    catch (bad_alloc &e)
    {
        cerr << "DP: allocation failed: " << e.what() << "\n";
        // cleanup partial
        if (dp)
        {
            for (int i = 0; i <= M; ++i)
            {
                if (dp[i])
                    delete[] dp[i];
            }
            delete[] dp;
        }
        return;
    }

    // init
    for (long long w = 0; w <= Budget; ++w)
        dp[0][w] = 0;

    // fill DP
    for (int i = 1; i <= M; ++i)
    {
        long long ci = ads[i - 1].cost;
        long long pi = ads[i - 1].profit;
        for (long long w = 0; w <= Budget; ++w)
        {
            long long without_i = dp[i - 1][w];
            long long with_i = LLONG_MIN;
            if (w >= ci)
                with_i = dp[i - 1][w - ci] + pi;
            dp[i][w] = (with_i > without_i) ? with_i : without_i;
        }
    }

    // traceback
    bool *selected = new bool[M];
    for (int i = 0; i < M; ++i)
        selected[i] = false;

    long long w = Budget;
    for (int i = M; i >= 1; --i)
    {
        if (w < 0)
            break;
        long long v = dp[i][w];
        long long vprev = dp[i - 1][w];
        if (v != vprev)
        {
            selected[i - 1] = true;
            w -= ads[i - 1].cost;
        }
    }

    auto t1 = Clock::now();
    long long runtime_ms = chrono::duration_cast<chrono::milliseconds>(t1 - t0).count();

    long long totalProfit = dp[M][Budget];
    long long totalCost = 0;
    // Tính tổng cost
    for (int i = 0; i < M; ++i)
        if (selected[i])
            totalCost += ads[i].cost;

    // In kết quả đẹp hơn
    cout << "\n+====================================+\n";
    cout << "|           KET QUA KNAPSACK         |\n";
    cout << "+====================================+\n";

    // In các món hàng được chọn
    cout << "| Cac mon hang duoc chon:            |\n| ";
    for (int i = 0; i < M; ++i)
    {
        if (selected[i])
        {
            cout << "#" << ads[i].id;
            cout << "(P:" << ads[i].profit << ",C:" << ads[i].cost << ") ";
        }
    }
    cout << "\n";

    // In tổng lợi nhuận và chi phí
    cout << "+------------------------------------+\n";
    cout << "| Tong loi nhuan: " << totalProfit << "\n";
    cout << "| Tong chi phi:   " << totalCost << "/" << Budget << "\n";
    cout << "| Thoi gian:      " << runtime_ms << " ms\n";
    cout << "+====================================+\n";

    // cleanup
    for (int i = 0; i <= M; ++i)
        delete[] dp[i];
    delete[] dp;
    delete[] selected;
}
