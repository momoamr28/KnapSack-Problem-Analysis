#ifndef KNAPSACK_H
#define KNAPSACK_H

#include <string>
#include <vector>
using namespace std;

struct Instance {
    string id, family;
    int n, W;
    vector<int> v, w;
};

struct Result {
    long long value;
    vector<int> items;
};

struct FracResult {
    double value;
    vector<pair<int, double>> picks;
};

Result dfsRecursive(const Instance& in);
Result dfsIterative(const Instance& in);
Result bfs(const Instance& in);

Result dpTopDown(const Instance& in);
Result dpBottomUp(const Instance& in);

FracResult greedyMaxValue(const Instance& in);
FracResult greedyMinWeight(const Instance& in);
FracResult greedyMaxRatio(const Instance& in);

#endif
