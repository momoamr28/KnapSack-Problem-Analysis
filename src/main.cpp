// Reading the data, running the algorithms, demo
#include "knapsack.h"
#include <algorithm>
#include <chrono>
#include <deque>
#include <fstream>
#include <iostream>
#include <new>
#include <cstdlib>
#include <sstream>

int SIZES[] = {10, 20, 30, 50, 75, 100, 150, 250, 400, 650, 1000, 1600, 2500, 4000, 10000};

string fileTag(int n) {
    string s = to_string(n);
    while (s.size() < 4) s = "0" + s;
    return s;
}

vector<string> split(const string& line) {
    vector<string> parts;
    stringstream ss(line);
    string x;
    while (getline(ss, x, ',')) parts.push_back(x);
    return parts;
}

// all instances of one size
vector<Instance> readSize(const string& dir, int n) {
    vector<Instance> list;
    string line;
    ifstream f1(dir + "/instances_n" + fileTag(n) + ".csv");
    getline(f1, line);
    while (getline(f1, line)) {
        if (line.empty()) continue;
        vector<string> p = split(line);
        Instance in;
        in.id = p[0];
        in.family = p[1];
        in.n = stoi(p[2]);
        in.W = stoi(p[4]);
        in.v.assign(in.n, 0);
        in.w.assign(in.n, 0);
        list.push_back(in);
    }
    ifstream f2(dir + "/items_n" + fileTag(n) + ".csv");
    getline(f2, line);
    int idx = 0;
    while (getline(f2, line)) {
        if (line.empty()) continue;
        vector<string> p = split(line);
        while (list[idx].id != p[0]) idx++;
        int k = stoi(p[1]) - 1;
        list[idx].w[k] = stoi(p[2]);
        list[idx].v[k] = stoi(p[3]);
    }
    return list;
}

// one instance by its id
Instance readInstance(const string& dir, const string& id) {
    Instance in;
    in.n = 0;
    string line;
    for (int n : SIZES) {
        ifstream f(dir + "/instances_n" + fileTag(n) + ".csv");
        while (getline(f, line)) {
            vector<string> p = split(line);
            if (p[0] == id) {
                in.id = id;
                in.family = p[1];
                in.n = stoi(p[2]);
                in.W = stoi(p[4]);
            }
        }
        if (in.n > 0) break;
    }
    if (in.n == 0) {
        cout << "instance " << id << " not found" << endl;
        exit(1);
    }
    in.v.assign(in.n, 0);
    in.w.assign(in.n, 0);
    ifstream f(dir + "/items_n" + fileTag(in.n) + ".csv");
    while (getline(f, line)) {
        if (line.compare(0, id.size() + 1, id + ",") != 0) continue;
        vector<string> p = split(line);
        int k = stoi(p[1]) - 1;
        in.w[k] = stoi(p[2]);
        in.v[k] = stoi(p[3]);
    }
    return in;
}

// peak memory of the program in MB (Linux)
double peakMemory() {
    ifstream f("/proc/self/status");
    string line;
    while (getline(f, line))
        if (line.rfind("VmHWM:", 0) == 0) return stod(line.substr(6)) / 1024.0;
    return 0;
}

double now() {
    return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count();
}

Result run01(const string& algo, const Instance& in) {
    if (algo == "dfs-rec") return dfsRecursive(in);
    if (algo == "dfs-it") return dfsIterative(in);
    if (algo == "bfs") return bfs(in);
    if (algo == "dp-td") return dpTopDown(in);
    return dpBottomUp(in);
}

FracResult runFrac(const string& algo, const Instance& in) {
    if (algo == "g-value") return greedyMaxValue(in);
    if (algo == "g-weight") return greedyMinWeight(in);
    return greedyMaxRatio(in);
}

// ./knapsack run <algo> <data_dir> <id> <reps>
// prints: OK value time memory   then the items
void runCommand(const string& algo, const string& dir, const string& id, int reps) {
    Instance in = readInstance(dir, id);
    double mem0 = peakMemory();
    try {
        if (algo[0] == 'g') {
            FracResult r;
            double t = now();
            for (int k = 0; k < reps; k++) r = runFrac(algo, in);
            t = (now() - t) / reps;
            cout << "OK " << r.value << " " << t << " " << peakMemory() - mem0 << endl;
        } else {
            Result r;
            double t = now();
            for (int k = 0; k < reps; k++) r = run01(algo, in);
            t = (now() - t) / reps;
            cout << "OK " << r.value << " " << t << " " << peakMemory() - mem0 << endl;
            for (int i : r.items) cout << i << " ";
            cout << endl;
        }
    } catch (bad_alloc&) {
        cout << "MEMORY" << endl;
    }
}

// ./knapsack greedy <data_dir> <out.csv> <reps>
void greedyAll(const string& dir, const string& out, int reps) {
    ofstream f(out);
    f << "instance_id,n,family,W,strategy,value,time_s" << endl;
    string names[] = {"g-value", "g-weight", "g-ratio"};
    for (int n : SIZES) {
        vector<Instance> list = readSize(dir, n);
        for (const Instance& in : list) {
            for (string s : names) {
                FracResult r;
                double t = now();
                for (int k = 0; k < reps; k++) r = runFrac(s, in);
                t = (now() - t) / reps;
                f << in.id << "," << n << "," << in.family << "," << in.W << "," << s << ","
                  << r.value << "," << t << endl;
            }
        }
        cout << "greedy done n = " << n << endl;
    }
}

// ./knapsack count <data_dir> <id>
// nodes of the tree, biggest stack, biggest queue (small n only)
void countCommand(const string& dir, const string& id) {
    Instance in = readInstance(dir, id);
    long long nodes = 0;
    size_t maxStack = 0, maxQueue = 0;

    vector<pair<int, int>> st = {{0, 0}};
    while (!st.empty()) {
        pair<int, int> x = st.back();
        st.pop_back();
        nodes++;
        if (x.first == in.n) continue;
        st.push_back({x.first + 1, x.second});
        if (x.second + in.w[x.first] <= in.W) st.push_back({x.first + 1, x.second + in.w[x.first]});
        maxStack = max(maxStack, st.size());
    }

    if (in.n <= 24) {
        deque<pair<int, int>> q = {{0, 0}};
        while (!q.empty()) {
            pair<int, int> x = q.front();
            q.pop_front();
            if (x.first == in.n) continue;
            if (x.second + in.w[x.first] <= in.W) q.push_back({x.first + 1, x.second + in.w[x.first]});
            q.push_back({x.first + 1, x.second});
            maxQueue = max(maxQueue, q.size());
        }
    }
    cout << nodes << " " << maxStack << " " << maxQueue << endl;
}

// ./knapsack demo <data_dir> <id>
void demo(const string& dir, const string& id) {
    Instance in = readInstance(dir, id);
    cout << "Instance " << in.id << " (" << in.family << ")  n = " << in.n << "  W = " << in.W << endl << endl;

    cout << "0/1 knapsack:" << endl;
    string algos[] = {"dfs-rec", "dfs-it", "bfs", "dp-td", "dp-bu"};
    for (string a : algos) {
        bool exhaustive = (a == "dfs-rec" || a == "dfs-it" || a == "bfs");
        long long cells = (long long)in.n * (in.W + 1);
        if ((exhaustive && in.n > 30) || (a == "bfs" && in.n > 24) ||
            (a == "dp-td" && cells > 20000000) || (a == "dp-bu" && cells > 500000000)) {
            cout << "  " << a << ": skipped (too big)" << endl;
            continue;
        }
        double t = now();
        Result r = run01(a, in);
        t = now() - t;
        cout << "  " << a << ": value = " << r.value << ", time = " << t << " s, items:";
        for (int i : r.items) cout << " " << i + 1;
        cout << endl;
    }

    cout << endl << "Fractional knapsack:" << endl;
    string strategies[] = {"g-value", "g-weight", "g-ratio"};
    for (string s : strategies) {
        double t = now();
        FracResult r = runFrac(s, in);
        t = now() - t;
        cout << "  " << s << ": value = " << r.value << ", time = " << t << " s" << endl << "    ";
        for (auto& p : r.picks) cout << p.first + 1 << ":" << p.second << " ";
        cout << endl;
    }
}

int main(int argc, char* argv[]) {
    string cmd = argc > 1 ? argv[1] : "";
    if (cmd == "run" && argc == 6) runCommand(argv[2], argv[3], argv[4], stoi(argv[5]));
    else if (cmd == "greedy" && argc == 5) greedyAll(argv[2], argv[3], stoi(argv[4]));
    else if (cmd == "count" && argc == 4) countCommand(argv[2], argv[3]);
    else if (cmd == "demo" && argc == 4) demo(argv[2], argv[3]);
    else if (argc == 1) {
        string dir, id;
        cout << "Data folder (press Enter for \"data\"): ";
        getline(cin, dir);
        if (dir.empty()) dir = "data";
        cout << "Instance id (for example KB000701): ";
        getline(cin, id);
        cout << endl;
        demo(dir, id);
        cout << endl << "Press Enter to exit...";
        getline(cin, id);
    }
    else {
        cout << "usage:" << endl;
        cout << "  knapsack demo <data_dir> <instance_id>" << endl;
        cout << "  knapsack run <algo> <data_dir> <instance_id> <reps>" << endl;
        cout << "  knapsack greedy <data_dir> <out.csv> <reps>" << endl;
        cout << "  knapsack count <data_dir> <instance_id>" << endl;
        cout << "algo: dfs-rec dfs-it bfs dp-td dp-bu g-value g-weight g-ratio" << endl;
    }
    return 0;
}
