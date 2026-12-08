# DSA II Case Study 155 — Minimum-Cost Fiber Network Design

C++17 implementation comparing Kruskal (primary) and Prim (alternative).

## Requirements
- Build a minimum spanning forest for an undirected weighted graph.
- Correctly report disconnected graphs (a forest is returned, not a false MST).
- Compare Kruskal and Prim on the same graph.
- Collect operation counts and repeated benchmark timings.
- Verify small graphs against an independent exhaustive oracle.

## Input format
The interactive program reads:
```
V E
u1 v1 w1
...
uE vE wE
```
Vertices are numbered `0` through `V-1`. Weights must be integers from 0 through 10^12. Parallel edges and equal weights are allowed; self-loops are accepted but never selected. `V` must be at least 1 and `E` non-negative.

## Build (macOS / Linux, C++17)
From this folder:
```
mkdir -p build
g++ -std=c++17 -O2 -Wall -Wextra -pedantic src/main.cpp src/graph.cpp src/kruskal.cpp src/prim.cpp src/verifier.cpp -o build/fiber_mst
```
Run:
```
./build/fiber_mst < tests/connected.txt
./build/fiber_mst < tests/disconnected.txt
```
For manual input, run `./build/fiber_mst` and enter the graph in the format above.

## Benchmark
```
g++ -std=c++17 -O2 -Wall -Wextra -pedantic benchmarks/benchmark.cpp src/graph.cpp src/kruskal.cpp src/prim.cpp -o build/benchmark
./build/benchmark 5 12345 benchmarks/results/benchmark.csv
```
Arguments: repetitions (default 5), random seed (default 12345), output CSV path (default `benchmark.csv`). The benchmark generates sparse and dense simple graphs for increasing sizes. It records median elapsed microseconds and algorithm operation counters. Results depend on hardware, compiler and system load; do not present sample numbers as universal guarantees.

Plot the generated CSV:
```
python3 -m pip install matplotlib
python3 scripts/plot_results.py benchmarks/results/benchmark.csv
```

## Tests and expected behavior
See `tests/test_cases.txt` and `tests/expected_outputs.txt`. The reproducible input files cover connected and disconnected graphs, a single vertex, duplicate weights, self-loops and parallel edges, invalid vertices, zero vertices, negative weights, malformed input, and a zero-weight edge. For each connected graph, both algorithms must produce the same minimum total cost and exactly V-1 edges. For disconnected graphs, both return a minimum spanning forest with V-components edges. Invalid inputs must be rejected.

## Model assumptions and limitations
- The graph is undirected: a candidate cable can be used in either direction.
- Each edge weight is an installation cost, represented as a non-negative integer.
- Costs are additive; capacity, cable length, terrain, reliability, and maintenance are not modeled.
- No requirement forces a unique MST. Different edge sets may have the same optimal cost.
- A disconnected graph has no spanning tree; the output is a minimum spanning forest and component count.

## Complexity
Kruskal: O(E log E) time for sorting plus near-constant amortized DSU operations; O(V+E) auxiliary storage including edge storage.
Prim (adjacency list + lazy binary min-heap): O((V+E) log(E+1)) time; O(V+E) storage.
The implementation measures operation counters as proxies, not exact CPU instructions.
 
## MST versus shortest-path tree

A minimum spanning tree minimizes the total weight of the selected edges needed to connect all vertices. A shortest-path tree minimizes the path distance from one chosen source vertex to every other vertex. These are different objectives. This project uses an MST because the goal is to minimize the total installation cost of the complete fiber network.

Different minimum spanning trees may exist when edge weights are equal. Kruskal and Prim may select different edge sets while still producing the same optimal total cost.

## Experimental environment

The recorded benchmark was run on macOS 27.0.1 with an Apple M4 processor (arm64), Apple Clang 21.0.0, C++17, and -O2 optimization. Python 3.9.6 was used for plotting. The benchmark used five repetitions and random seed 12345.

A separate macOS process-level memory measurement reported a maximum resident set size of 9,076,736 bytes (approximately 8.65 MiB). This covers the entire benchmark process and is not a per-algorithm memory comparison.
