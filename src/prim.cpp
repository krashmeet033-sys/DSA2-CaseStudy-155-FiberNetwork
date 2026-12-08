
#include "prim.h"

#include <queue>
#include <chrono>
#include <tuple>
#include <vector>

MSTResult prim(const Graph& g) {
    auto start = std::chrono::steady_clock::now();

    MSTResult r;

    std::vector<bool> used(g.vertices, false);

    using Item = std::tuple<long long, int, int>;
    // weight, vertex, parent

    std::priority_queue<
        Item,
        std::vector<Item>,
        std::greater<Item>
    > pq;

    for (int root = 0; root < g.vertices; ++root) {
        if (used[root]) {
            continue;
        }

        pq.push({0, root, -1});
        ++r.operations;
        ++r.heapPushes;

        if (pq.size() > r.maxHeapSize) {
            r.maxHeapSize = pq.size();
        }

        while (!pq.empty()) {
            auto [w, v, p] = pq.top();
            pq.pop();

            ++r.operations;
            ++r.heapPops;

            if (used[v]) {
                ++r.stalePops;
                continue;
            }

            used[v] = true;

            if (p != -1) {
                r.chosen.push_back({p, v, w});
                r.totalCost += w;
            }

            for (auto [to, cost] : g.adj[v]) {
                ++r.operations;

                if (!used[to]) {
                    pq.push({cost, to, v});

                    ++r.operations;
                    ++r.heapPushes;

                    if (pq.size() > r.maxHeapSize) {
                        r.maxHeapSize = pq.size();
                    }
                }
            }
        }
    }

    r.components =
        g.vertices - static_cast<int>(r.chosen.size());

    r.elapsedMicroseconds =
        std::chrono::duration<double, std::micro>(
            std::chrono::steady_clock::now() - start
        ).count();

    return r;
}
