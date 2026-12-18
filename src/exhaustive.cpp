// Exhaustive search
#include "knapsack.h"
#include <deque>

struct Node {
    int i, weight;
    long long value;
    unsigned long long mask;  // bit k = item k taken
};

static vector<int> maskToItems(unsigned long long mask, int n) {
    vector<int> items;
    for (int k = 0; k < n; k++)
        if (mask & (1ULL << k)) items.push_back(k);
    return items;
}

struct DFS {
    const Instance& in;
    long long best = 0;
    unsigned long long bestMask = 0;

    void explore(int i, int weight, long long value, unsigned long long mask) {
        if (i == in.n) {
            if (value > best) {
                best = value;
                bestMask = mask;
            }
            return;
        }
        if (weight + in.w[i] <= in.W)
            explore(i + 1, weight + in.w[i], value + in.v[i], mask | (1ULL << i));
        explore(i + 1, weight, value, mask);
    }
};

Result dfsRecursive(const Instance& in) {
    DFS d{in};
    d.explore(0, 0, 0, 0);
    return {d.best, maskToItems(d.bestMask, in.n)};
}

Result dfsIterative(const Instance& in) {
    long long best = 0;
    unsigned long long bestMask = 0;
    vector<Node> st;
    st.reserve(in.n + 2);
    st.push_back({0, 0, 0, 0});

    while (!st.empty()) {
        Node x = st.back();
        st.pop_back();
        if (x.i == in.n) {
            if (x.value > best) {
                best = x.value;
                bestMask = x.mask;
            }
            continue;
        }
        st.push_back({x.i + 1, x.weight, x.value, x.mask});
        if (x.weight + in.w[x.i] <= in.W)
            st.push_back({x.i + 1, x.weight + in.w[x.i], x.value + in.v[x.i], x.mask | (1ULL << x.i)});
    }
    return {best, maskToItems(bestMask, in.n)};
}

Result bfs(const Instance& in) {
    long long best = 0;
    unsigned long long bestMask = 0;
    deque<Node> q;
    q.push_back({0, 0, 0, 0});

    while (!q.empty()) {
        Node x = q.front();
        q.pop_front();
        if (x.i == in.n) {
            if (x.value > best) {
                best = x.value;
                bestMask = x.mask;
            }
            continue;
        }
        if (x.weight + in.w[x.i] <= in.W)
            q.push_back({x.i + 1, x.weight + in.w[x.i], x.value + in.v[x.i], x.mask | (1ULL << x.i)});
        q.push_back({x.i + 1, x.weight, x.value, x.mask});
    }
    return {best, maskToItems(bestMask, in.n)};
}
