#include "graph.h"
#include <istream>
#include <sstream>
#include <limits>

Graph::Graph(int n) : vertices(n), adj(n) {}

void Graph::addEdge(int u, int v, long long w) {
    edges.push_back({u,v,w});
    if (u != v) {
        adj[u].push_back({v,w});
        adj[v].push_back({u,w});
    }
}

bool readGraph(std::istream& in, Graph& g, std::string& error) {
    long long n, m;
    if (!(in >> n >> m)) { error = "Expected vertex count V and edge count E."; return false; }
    if (n < 1 || n > 200000 || m < 0 || m > 2000000) {
        error = "Require 1 <= V <= 200000 and 0 <= E <= 2000000."; return false;
    }
    Graph temp(static_cast<int>(n));
    for (long long i=0; i<m; ++i) {
        long long u,v,w;
        if (!(in >> u >> v >> w)) { error = "Missing or malformed edge at row " + std::to_string(i+1) + "."; return false; }
        if (u < 0 || u >= n || v < 0 || v >= n) { error = "Vertex index out of range at edge " + std::to_string(i+1) + "."; return false; }
        if (w < 0 || w > 1000000000000LL) { error = "Weights must be between 0 and 1000000000000 so total forest cost stays within 64-bit range."; return false; }
        temp.addEdge(static_cast<int>(u), static_cast<int>(v), w);
    }
    g = std::move(temp);
    return true;
}
