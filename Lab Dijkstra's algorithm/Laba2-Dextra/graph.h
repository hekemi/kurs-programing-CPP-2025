// graph.h
#pragma once
#include <vector>
#include <limits>
#include <QString>

class Graph {
public:
    explicit Graph(int n = 0);

    bool loadFromFile(const QString& fileName); // объявишь QString в .cpp через <QString>
    std::vector<int> dijkstra(int source, std::vector<int>& parent) const;

    int vertexCount() const { return n; }
    int weight(int i, int j) const { return adj[i][j]; }

private:
    int n{};
    std::vector<std::vector<int>> adj; // матрица смежности, 0 = нет ребра (кроме диагонали)
};
