
#include "verifier.h"

#include <numeric>
#include <limits>
#include <vector>
#include <algorithm>

// Independent exhaustive oracle for small graphs.
// Enumerates edge subsets and finds the minimum-cost spanning forest.
bool exhaustiveForestOracle(const Graph& g, long long& bestCost) {
    const int n = g.vertices;
    const int m = static_cast<int>(g.edges.size());

    // Exhaustive enumeration is restricted to small graphs.
    if (m > 20) {
        return false;
    }

    // Find connected components of the original graph.
    std::vector<int> originalParent(n);
    std::iota(originalParent.begin(), originalParent.end(), 0);

    auto originalFind = [&](int x) {
        while (originalParent[x] != x) {
            x = originalParent[x];
        }
        return x;
    };

    for (const auto& e : g.edges) {
        if (e.u == e.v) {
            continue;
        }

        int a = originalFind(e.u);
        int b = originalFind(e.v);

        if (a != b) {
            originalParent[a] = b;
        }
    }

    std::vector<int> originalComponent(n);

    for (int i = 0; i < n; ++i) {
        originalComponent[i] = originalFind(i);
    }

    int originalComponents = 0;
    std::vector<int> seen;

    for (int root : originalComponent) {
        if (std::find(seen.begin(), seen.end(), root) == seen.end()) {
            seen.push_back(root);
            ++originalComponents;
        }
    }

    const int requiredEdges = n - originalComponents;

    bestCost = std::numeric_limits<long long>::max();
    bool found = false;

    const unsigned long long limit = 1ULL << m;

    for (unsigned long long mask = 0; mask < limit; ++mask) {
        if (__builtin_popcountll(mask) != requiredEdges) {
            continue;
        }

        std::vector<int> parent(n);
        std::iota(parent.begin(), parent.end(), 0);

        auto find = [&](int x) {
            while (parent[x] != x) {
                x = parent[x];
            }
            return x;
        };

        long long cost = 0;
        bool cycle = false;

        for (int i = 0; i < m; ++i) {
            if (!(mask & (1ULL << i))) {
                continue;
            }

            const auto& e = g.edges[i];

            if (e.u == e.v) {
                cycle = true;
                break;
            }

            int a = find(e.u);
            int b = find(e.v);

            if (a == b) {
                cycle = true;
                break;
            }

            parent[a] = b;
            cost += e.w;
        }

        if (cycle) {
            continue;
        }

        // The candidate must preserve exactly the original
        // graph's connected-component relationships.
        bool sameComponents = true;

        for (int i = 0; i < n && sameComponents; ++i) {
            for (int j = i + 1; j < n; ++j) {
                bool originallyConnected =
                    originalComponent[i] == originalComponent[j];

                bool candidateConnected =
                    find(i) == find(j);

                if (originallyConnected != candidateConnected) {
                    sameComponents = false;
                    break;
                }
            }
        }

        if (sameComponents && (!found || cost < bestCost)) {
            bestCost = cost;
            found = true;
        }
    }

    return found;
}
