// Dynamic programming
#include "knapsack.h"
#include <algorithm>
#include <unordered_map>

static unordered_map<long long, int> memo;

static int F(const Instance& in, int i, int c) {
    if (i == in.n) return 0;
    long long key = (long long)i * (in.W + 1) + c;
    auto it = memo.find(key);
    if (it != memo.end()) return it->second;

    int best = F(in, i + 1, c);
    if (in.w[i] <= c) {
        int take = in.v[i] + F(in, i + 1, c - in.w[i]);
        if (take > best) best = take;
    }
    memo[key] = best;
    return best;
}

Result dpTopDown(const Instance& in) {
    memo.clear();
    Result r;
    r.value = F(in, 0, in.W);
    int c = in.W;
    for (int i = 0; i < in.n; i++) {
        if (F(in, i, c) != F(in, i + 1, c)) {
            r.items.push_back(i);
            c -= in.w[i];
        }
    }
    memo.clear();
    return r;
}

Result dpBottomUp(const Instance& in) {
    long long cols = in.W + 1;
    vector<int> T((long long)(in.n + 1) * cols, 0);  // T[i][c] = T[i * cols + c]

    for (int i = 1; i <= in.n; i++) {
        int wi = in.w[i - 1], vi = in.v[i - 1];
        for (long long c = 0; c < cols; c++) {
            T[i * cols + c] = T[(i - 1) * cols + c];
            if (c >= wi && T[(i - 1) * cols + c - wi] + vi > T[i * cols + c])
                T[i * cols + c] = T[(i - 1) * cols + c - wi] + vi;
        }
    }

    Result r;
    r.value = T[in.n * cols + in.W];
    long long c = in.W;
    for (int i = in.n; i >= 1; i--) {
        if (T[i * cols + c] != T[(i - 1) * cols + c]) {
            r.items.push_back(i - 1);
            c -= in.w[i - 1];
        }
    }
    reverse(r.items.begin(), r.items.end());
    return r;
}
