
#pragma once
#include "graph.h"

struct MSTResult {
    std::vector<Edge> chosen;
    long long totalCost = 0;
    int components = 0;

    unsigned long long operations = 0;
    unsigned long long sortComparisons = 0;

    // Prim priority-queue measurements
    unsigned long long heapPushes = 0;
    unsigned long long heapPops = 0;
    unsigned long long stalePops = 0;
    unsigned long long maxHeapSize = 0;

    double elapsedMicroseconds = 0;
};

MSTResult kruskal(const Graph& g);
