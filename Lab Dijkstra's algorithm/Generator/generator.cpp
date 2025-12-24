#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n = 100;               // число вершин >= 100
    int targetEdges = 1000;    // целевое число рёбер >= 1000

    vector<vector<int>> adj(n, vector<int>(n, 0));

    // 1) Делаем связное дерево (цепочку)
    mt19937 rng((unsigned)chrono::steady_clock::now().time_since_epoch().count());
    uniform_int_distribution<int> wdist(1, 10);

    for (int i = 1; i < n; ++i) {
        int w = wdist(rng);
        adj[i-1][i] = adj[i][i-1] = w;
    }
    int edges = n - 1;

    // 2) Добавляем случайные рёбра, пока не достигнем >= targetEdges
    uniform_int_distribution<int> vdist(0, n - 1);
    while (edges < targetEdges) {
        int u = vdist(rng);
        int v = vdist(rng);
        if (u == v) continue;
        if (adj[u][v] != 0) continue;
        int w = wdist(rng);
        adj[u][v] = adj[v][u] = w;
        ++edges;
    }

    // 3) Пишем в файл
    ofstream fout("graph.txt");
    if (!fout) {
        cerr << "Cannot open graph.txt\n";
        return 1;
    }
    fout << n << "\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            fout << adj[i][j];
            if (j + 1 < n) fout << ' ';
        }
        fout << '\n';
    }

    cerr << "Done: n=" << n << ", edges=" << edges << "\n";
    return 0;
}
