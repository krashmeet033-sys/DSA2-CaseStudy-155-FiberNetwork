
#include "../src/graph.h"
#include "../src/kruskal.h"
#include "../src/prim.h"

#include <iostream>
#include <fstream>
#include <random>
#include <algorithm>
#include <vector>
#include <cstdlib>

static double median(std::vector<double> x) {
    std::sort(x.begin(), x.end());

    size_t n = x.size();

    if (n % 2 == 1) {
        return x[n / 2];
    }

    return (x[n / 2 - 1] + x[n / 2]) / 2.0;
}

static Graph makeGraph(
    int n,
    bool dense,
    std::mt19937_64& rng
) {
    Graph g(n);

    std::uniform_int_distribution<long long> w(1, 1000);

    // Ensure a connected backbone.
    for (int i = 1; i < n; ++i) {
        g.addEdge(i - 1, i, w(rng));
    }

    long long target =
        dense
        ? std::min<long long>(
              1LL * n * (n - 1) / 2,
              1LL * n * (n - 1) / 4
          )
        : std::min<long long>(
              1LL * n * (n - 1) / 2,
              4LL * n
          );

    std::vector<std::pair<int, int>> pairs;

    std::vector<std::vector<bool>> used(
        n, std::vector<bool>(n, false)
    );

    for (int i = 1; i < n; ++i) {
        used[i - 1][i] = true;
        used[i][i - 1] = true;
    }

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (!used[i][j]) {
                pairs.push_back({i, j});
            }
        }
    }

    std::shuffle(pairs.begin(), pairs.end(), rng);

    for (auto [u, v] : pairs) {
        if (static_cast<long long>(g.edges.size()) >= target) {
            break;
        }

        g.addEdge(u, v, w(rng));
    }

    return g;
}

int main(int argc, char** argv) {
    int reps = argc > 1
        ? std::max(1, std::atoi(argv[1]))
        : 5;

    unsigned seed = argc > 2
        ? static_cast<unsigned>(
              std::strtoul(argv[2], nullptr, 10)
          )
        : 12345;

    std::string path = argc > 3
        ? argv[3]
        : "benchmark.csv";

    std::ofstream out(path);

    if (!out) {
        std::cerr << "Cannot open output CSV: "
                  << path << "\n";
        return 1;
    }

    // CSV header including Prim heap measurements.
    out << "density,V,E,repetitions,"
        << "kruskal_median_us,prim_median_us,"
        << "kruskal_sort_comparisons,"
        << "kruskal_operations,prim_operations,"
        << "prim_heap_pushes,prim_heap_pops,"
        << "prim_stale_pops,prim_max_heap_size,"
        << "costs_match\n";

    std::mt19937_64 rng(seed);

    for (bool dense : {false, true}) {
        for (int n : {50, 100, 200, 400}) {
            Graph g = makeGraph(n, dense, rng);

            std::vector<double> kt, pt;

            MSTResult kr, pr;

            bool match = true;

            for (int r = 0; r < reps; ++r) {
                kr = kruskal(g);
                pr = prim(g);

                kt.push_back(kr.elapsedMicroseconds);
                pt.push_back(pr.elapsedMicroseconds);

                match = match &&
                        kr.totalCost == pr.totalCost &&
                        kr.components == pr.components;
            }

            // Write benchmark measurements to CSV.
            out << (dense ? "dense" : "sparse") << ","
                << n << ","
                << g.edges.size() << ","
                << reps << ","
                << median(kt) << ","
                << median(pt) << ","
                << kr.sortComparisons << ","
                << kr.operations << ","
                << pr.operations << ","
                << pr.heapPushes << ","
                << pr.heapPops << ","
                << pr.stalePops << ","
                << pr.maxHeapSize << ","
                << (match ? "PASS" : "FAIL")
                << "\n";

            std::cout
                << (dense ? "dense" : "sparse")
                << " V=" << n
                << " E=" << g.edges.size()
                << " Kruskal=" << median(kt) << "us"
                << " Prim=" << median(pt) << "us "
                << "Heap pushes=" << pr.heapPushes << " "
                << "Heap pops=" << pr.heapPops << " "
                << "Stale pops=" << pr.stalePops << " "
                << "Max heap=" << pr.maxHeapSize << " "
                << (match ? "PASS" : "FAIL")
                << "\n";
        }
    }

    out.close();

    std::cout << "CSV written to " << path << "\n";

    return 0;
}
