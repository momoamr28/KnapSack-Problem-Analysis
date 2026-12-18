// Greedy strategies for the fractional knapsack
#include "knapsack.h"
#include <algorithm>

static FracResult fill(const Instance& in, const vector<int>& order) {
    FracResult r;
    r.value = 0;
    double rem = in.W;
    for (int i : order) {
        if (rem <= 0) break;
        if (in.w[i] <= rem) {
            r.picks.push_back({i, 1.0});
            r.value += in.v[i];
            rem -= in.w[i];
        } else {
            double f = rem / in.w[i];
            r.picks.push_back({i, f});
            r.value += f * in.v[i];
            rem = 0;
        }
    }
    return r;
}

static vector<int> indexes(int n) {
    vector<int> order(n);
    for (int i = 0; i < n; i++) order[i] = i;
    return order;
}

FracResult greedyMaxValue(const Instance& in) {
    vector<int> order = indexes(in.n);
    sort(order.begin(), order.end(), [&](int a, int b) {
        if (in.v[a] != in.v[b]) return in.v[a] > in.v[b];
        return a < b;
    });
    return fill(in, order);
}

FracResult greedyMinWeight(const Instance& in) {
    vector<int> order = indexes(in.n);
    sort(order.begin(), order.end(), [&](int a, int b) {
        if (in.w[a] != in.w[b]) return in.w[a] < in.w[b];
        return a < b;
    });
    return fill(in, order);
}

FracResult greedyMaxRatio(const Instance& in) {
    vector<int> order = indexes(in.n);
    sort(order.begin(), order.end(), [&](int a, int b) {
        long long x = (long long)in.v[a] * in.w[b], y = (long long)in.v[b] * in.w[a];
        if (x != y) return x > y;
        return a < b;
    });
    return fill(in, order);
}
