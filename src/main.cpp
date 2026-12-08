
#include "graph.h"
#include "kruskal.h"
#include "prim.h"
#include "verifier.h"

#include <iostream>
#include <iomanip>
#include <string>

void printResult(const char* name, const MSTResult& r, int v) {
    std::cout << "\n" << name << "\n";
    std::cout << "Selected edges (u v cost):\n";

    for (const auto& e : r.chosen) {
        std::cout << e.u << " " << e.v << " " << e.w << "\n";
    }

    std::cout << "Total cost: " << r.totalCost << "\n";
    std::cout << "Components: " << r.components << "\n";

    std::cout << "Edges selected: " << r.chosen.size()
              << " (expected for forest: V-components = "
              << v - r.components << ")\n";

    std::cout << "Measured algorithm time (microseconds): "
              << std::fixed << std::setprecision(3)
              << r.elapsedMicroseconds << "\n";

    std::cout << "Operation counter: " << r.operations << "\n";

    if (r.sortComparisons) {
        std::cout << "Sort comparator calls: "
                  << r.sortComparisons << "\n";
    }

    // Display detailed priority-queue measurements for Prim.
    if (std::string(name) == "PRIM") {
        std::cout << "Heap pushes: " << r.heapPushes << "\n";
        std::cout << "Heap pops: " << r.heapPops << "\n";
        std::cout << "Stale heap pops: " << r.stalePops << "\n";
        std::cout << "Maximum heap size: " << r.maxHeapSize << "\n";
    }
}

int main() {
    Graph g;
    std::string error;

    if (!readGraph(std::cin, g, error)) {
        std::cerr << "Input error: " << error << "\n";
        return 1;
    }

    const auto k = kruskal(g);
    const auto p = prim(g);

    std::cout << "MINIMUM-COST FIBER NETWORK\n";
    std::cout << "Vertices: " << g.vertices
              << ", Edges: " << g.edges.size() << "\n";

    printResult("KRUSKAL", k, g.vertices);
    printResult("PRIM", p, g.vertices);

    const bool sameForest =
        k.totalCost == p.totalCost &&
        k.components == p.components &&
        k.chosen.size() == p.chosen.size();

    if (sameForest) {
        std::cout << "\nCross-check: PASS "
                  << "(same minimum-forest cost and component count).\n";
    } else {
        std::cout << "\nCross-check: FAIL. Investigate implementation.\n";
    }

    long long oracleCost = 0;

    if (exhaustiveForestOracle(g, oracleCost)) {
        const bool oraclePass =
            oracleCost == k.totalCost &&
            oracleCost == p.totalCost;

        std::cout << "Exhaustive minimum spanning forest oracle: "
                  << (oraclePass ? "PASS" : "FAIL")
                  << ", cost = " << oracleCost << "\n";

        if (!oraclePass) {
            return 2;
        }
    } else {
        std::cout << "Exhaustive minimum spanning forest oracle: "
                  << "SKIPPED (more than 20 edges).\n";
    }

    if (k.components > 1) {
        std::cout << "Notice: graph is disconnected; result is a "
                  << "minimum spanning forest, not one spanning tree.\n";
    }

    return sameForest ? 0 : 2;
}
