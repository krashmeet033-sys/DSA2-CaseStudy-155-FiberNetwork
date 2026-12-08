#pragma once
#include <vector>
#include <string>
#include <cstdint>
#include <iosfwd>

struct Edge {
    int u, v;
    long long w;
};

struct Graph {
    int vertices = 0;
    std::vector<Edge> edges;
    std::vector<std::vector<std::pair<int,long long>>> adj;
    explicit Graph(int n = 0);
    void addEdge(int u, int v, long long w);
};

bool readGraph(std::istream& in, Graph& g, std::string& error);
