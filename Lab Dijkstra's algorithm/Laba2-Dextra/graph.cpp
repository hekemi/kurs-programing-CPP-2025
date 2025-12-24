#include "graph.h"

#include <vector>
#include <limits>
#include <QtCore/QFile>
#include <QtCore/QTextStream>

// "Бесконечность" для расстояний в алгоритме Дейкстры
static const int INF = std::numeric_limits<int>::max() / 4;

Graph::Graph(int n_) : n(n_), adj(n_, std::vector<int>(n_, 0)) {} // Инициализация графа с n вершинами (матрица нулями)

bool Graph::loadFromFile(const QString& fileName) {
    QFile file(fileName);                                   // Открываем файл с графом
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QTextStream in(&file);                                  // Поток для чтения текста

    in >> n;                                                // Читаем число вершин
    adj.assign(n, std::vector<int>(n, 0));                  // Пересоздаём матрицу нужного размера

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int w;
            in >> w;                                        // Читаем вес ребра i -> j
            adj[i][j] = w;                                  // 0/INF — нет ребра, >0 — вес
        }
    }

    return true;
}

// Алгоритм Дейкстры от вершины source
std::vector<int> Graph::dijkstra(int source, std::vector<int>& parent) const {
    std::vector<int> dist(n, INF);                          // dist[v] — текущее расстояние до v
    parent.assign(n, -1);                                   // parent[v] — предок для восстановления пути
    std::vector<bool> used(n, false);                       // used[v] — вершина уже обработана или нет

    dist[source] = 0;                                       // Стартовая вершина: расстояние 0

    for (int it = 0; it < n; ++it) {
        int v = -1;
        // Выбираем неиспользованную вершину с минимальным расстоянием
        for (int i = 0; i < n; ++i)
            if (!used[i] && (v == -1 || dist[i] < dist[v]))
                v = i;

        if (v == -1 || dist[v] == INF) break;               // Если дальше идти некуда — выходим

        used[v] = true;                                     // Фиксируем кратчайшее расстояние до v

        // Релаксация рёбер v -> to
        for (int to = 0; to < n; ++to) {
            int w = adj[v][to];
            if (w > 0 && !used[to] && dist[v] + w < dist[to]) {
                dist[to] = dist[v] + w;                     // Обновляем кратчайшее расстояние до to
                parent[to] = v;                             // Запоминаем предка для to
            }
        }
    }

    return dist;                                            // Возвращаем массив расстояний
}

