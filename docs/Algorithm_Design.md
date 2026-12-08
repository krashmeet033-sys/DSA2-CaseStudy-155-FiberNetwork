# Algorithm Design and Pseudocode

## 1. Problem Definition

The objective is to design a minimum-cost fiber network connecting buildings in a campus or other area.

Each building is represented by a vertex, and each possible fiber connection between two buildings is represented by an undirected weighted edge. The edge weight represents the installation cost.

The goal is to select connections that connect all reachable buildings with minimum total installation cost, without creating cycles.

For a disconnected graph, the algorithms produce a minimum spanning forest, which gives a minimum-cost spanning tree for each connected component.

## 2. Input and Output

### Input
- Number of vertices (V), representing buildings.
- Number of edges (E), representing possible fiber connections.
- E lines containing two vertex indices and an edge weight: `u v w`.

### Output
- Selected edges in the minimum spanning tree or forest.
- Total installation cost.
- Number of connected components.
- Number of selected edges.
- Algorithm execution and operation measurements.
- Comparison of Kruskal and Prim results.

## 3. Assumptions and Constraints

- The graph is undirected and weighted.
- Vertices are numbered from 0 to V-1.
- Edge weights represent non-negative installation costs.
- Multiple edges between the same pair of vertices are allowed.
- Self-loops may appear in the input but are not selected for a spanning tree.
- The graph may be disconnected.
- If the graph is disconnected, the output is a minimum spanning forest rather than a single spanning tree.
- A single-vertex graph with no edges is valid and has a total cost of zero.

## 4. Graph Representation

The implementation uses two graph representations:

**Edge list:** All candidate connections are stored as edges containing source vertex, destination vertex, and weight. Kruskal's algorithm uses this representation to sort edges by increasing weight.

**Adjacency list:** Each vertex stores a list of its neighboring vertices and corresponding edge weights. Prim's algorithm uses this representation to efficiently explore neighboring vertices.

Both representations require O(V + E) storage for an undirected graph.

This approach supports efficient edge sorting and neighbor traversal.

## 5. Kruskal's Algorithm

Kruskal's algorithm selects edges in nondecreasing order of weight. A Disjoint Set Union (DSU) structure checks whether an edge connects two different components.

### Pseudocode

```text
KRUSKAL(G):
    sort all edges by nondecreasing weight
    initialize DSU with one set for each vertex
    forest = empty

    for each edge (u, v, w) in sorted edges:
        if FIND(u) != FIND(v):
            UNION(u, v)
            add (u, v, w) to forest

    return forest
```

### Data Structure: Disjoint Set Union

The implementation uses:
- Path compression to make future FIND operations faster.
- Union by size to attach the smaller set to the larger set.

### Correctness Invariant

The DSU sets represent the connected components formed by the edges selected so far.

An edge is accepted only if its endpoints belong to different sets. Therefore, the selected edges cannot form a cycle.

Since edges are considered in nondecreasing order of weight, the cut property guarantees that the algorithm constructs a minimum spanning forest.

## 6. Prim's Algorithm

Prim's algorithm grows a minimum spanning tree from a starting vertex by repeatedly selecting the minimum-weight available edge that connects a visited vertex to an unvisited vertex.

A min-priority queue is used to select the next minimum-weight candidate.

### Pseudocode

```text
PRIM(G):
    mark every vertex unvisited
    forest = empty

    for each vertex s:
        if s is unvisited:
            insert (0, s, no-parent) into min-heap

            while heap is not empty:
                remove minimum item (w, v, parent)

                if v is already visited:
                    continue

                mark v visited

                if parent exists:
                    add (parent, v, w) to forest

                insert edges from v to unvisited neighbors
                into the min-heap

    return forest
```

### Correctness Invariant

Each accepted edge connects an unvisited vertex to the growing tree using the minimum available crossing edge.

An accepted edge cannot create a cycle because its destination vertex has not been visited.

Restarting the process from each unvisited vertex allows Prim's algorithm to handle disconnected graphs and produce a minimum spanning forest.

## 7. Correctness and Validation Rules

The implementation uses the following validation rules and invariants:

1. **Valid vertex indices:** Every edge endpoint must be within the range 0 to V-1. Invalid vertex indices cause an input error.
2. **No cycles:** An edge is selected only when it connects two different DSU components in Kruskal's algorithm.
3. **Spanning forest edge count:** For V vertices and C connected components, a minimum spanning forest contains exactly V-C selected edges.
4. **Algorithm agreement:** Kruskal's and Prim's algorithms must produce the same minimum total cost for the same graph.
5. **Independent verification:** Small test graphs are checked against an exhaustive-search oracle.
6. **Non-negative weights:** Negative edge weights are outside the intended input assumptions.

## 8. Independent Correctness Oracle

For small graphs containing at most 20 edges, an independent exhaustive-search oracle verifies the minimum spanning forest cost.

First, it determines the connected components of the original graph. If the graph has V vertices and C connected components, a minimum spanning forest must contain exactly V-C edges.

The oracle enumerates candidate edge subsets of that size. It rejects subsets that contain cycles or fail to preserve the connectivity relationships of the original graph. Among the valid forests, it retains the subset with the minimum total cost.

This method handles both connected and disconnected graphs. For a disconnected graph, it verifies a minimum spanning forest rather than incorrectly requiring a single spanning tree.

The exhaustive method is exponential and is therefore restricted to small test cases. It is independent of the production Kruskal and Prim implementations.

## 9. Time and Space Complexity

Let V represent the number of vertices and E represent the number of edges.

| Algorithm | Time Complexity | Space Complexity |
|---|---|---|
| Kruskal | O(E log E) | O(V + E) |
| Prim (adjacency list and binary min-heap) | O((V + E) log(E + 1)) with lazy heap entries | O(V + E) |

Kruskal's main cost is sorting all edges. DSU operations are nearly constant amortized time.

Prim's algorithm uses a min-priority queue to select the next candidate edge. With lazy heap entries, multiple candidate entries may exist for the same vertex. Its implementation records heap pushes, heap pops, stale pops, and maximum heap size.

The graph storage, DSU or visited information, and priority queue contribute to memory usage.

## 10. Testing Strategy

The implementation is tested using normal, boundary, and invalid-input cases.

| Test Case | Purpose |
|---|---|
| Connected graph | Verify minimum spanning tree construction |
| Disconnected graph | Verify minimum spanning forest construction |
| Single vertex | Verify boundary case with zero edges |
| Duplicate weights | Verify handling of multiple valid MSTs |
| Self-loops and parallel edges | Verify cycle avoidance and duplicate connections |
| Invalid vertex | Verify input validation |
| Zero vertices | Verify minimum vertex-count validation |
| Negative weight | Verify non-negative weight validation |
| Malformed input | Verify incomplete edge input is rejected |
| Zero-weight edge | Verify valid zero-cost connections |
| Sparse graphs | Compare algorithms on graphs with relatively few edges |
| Dense graphs | Compare algorithms on graphs with many edges |
| Larger generated graphs | Evaluate performance under increased input sizes |

## 11. Benchmarking Method

Kruskal's and Prim's algorithms are compared using generated sparse and dense graphs.

The benchmark uses:
- Multiple graph sizes.
- Five repetitions per configuration.
- Median execution time in microseconds.
- A fixed random seed for reproducibility.
- The same graph input for both algorithms.
- A correctness check comparing their total costs.

The benchmark records Kruskal's sorting comparisons, aggregate operation counts for both algorithms, and Prim's heap pushes, heap pops, stale pops, and maximum heap size.

The results are stored in CSV format and plotted as sparse-graph and dense-graph runtime charts.

## 12. MST Compared with a Shortest-Path Tree

A minimum spanning tree and a shortest-path tree solve different optimization problems.

- A minimum spanning tree minimizes the sum of the weights of all selected edges needed to connect every vertex.
- A shortest-path tree is built from a chosen source vertex and minimizes the path distance from that source to each other vertex.

An MST does not necessarily provide the shortest route from a particular building to every other building. The fiber-network problem focuses on minimizing the total installation cost of the complete network, so an MST is appropriate.

## 13. Multiple Optimal Minimum Spanning Trees

A graph can have more than one minimum spanning tree when different edges have equal weights.

For example, when several edges have the same minimum weight, more than one combination may connect all vertices without cycles at the same total cost.

Therefore, Kruskal and Prim do not need to select identical edges. Correctness is established by comparing the minimum total cost and verifying the spanning-tree or spanning-forest properties.

The duplicate-weight test demonstrates this situation. Both algorithms produce a valid minimum spanning tree with total cost 3, even if their selected edge lists differ.

## 14. Performance Considerations and Safeguards

Kruskal's algorithm can become expensive on dense graphs because it must sort all E edges. Its sorting cost is O(E log E).

Prim's implementation uses an adjacency list and a lazy binary min-heap. On dense graphs, many candidate edges can enter the heap, including entries that later become stale. This can increase heap activity and memory usage, with O(V + E) space in this implementation.

The implementation uses the following safeguards:

- Input limits restrict the graph to at most 200,000 vertices and 2,000,000 edges.
- Invalid vertex indices, malformed input and negative weights are rejected.
- Prim skips stale heap entries when a vertex has already been visited.
- Kruskal uses path compression and union by size in its DSU.
- Benchmark correctness checks compare the total costs produced by both algorithms.

The measured results in this experiment show Kruskal faster in seven of the eight tested configurations. This is an observation for the tested machine and graph sizes, not a universal performance guarantee.

## 15. Experimental Environment and Memory Measurement

The experiments were conducted using the following environment:

| Item | Configuration |
|---|---|
| Operating system | macOS 27.0.1 |
| Processor | Apple M4 |
| Architecture | arm64 |
| C++ compiler | Apple Clang 21.0.0 |
| C++ standard | C++17 |
| Optimization | -O2 |
| Python | 3.9.6 |
| Benchmark repetitions | 5 |
| Random seed | 12345 |

A process-level memory measurement was performed using the macOS `/usr/bin/time -l` command while running the benchmark.

The reported maximum resident set size was 9,076,736 bytes (approximately 8.65 MiB). This measurement covers the complete benchmark process, including its graph data and runtime overhead. It is not an isolated memory measurement for Kruskal or Prim, so it must not be interpreted as a direct comparison of their individual memory usage.

## 16. Limitations and Future Improvements

- Runtime measurements at very small scales can be affected by system activity and measurement overhead.
- The exhaustive-search oracle is limited to small graphs because its running time grows exponentially.
- The benchmark covers eight generated configurations and five repetitions per configuration; larger experiments could provide broader evidence.
- The current memory measurement covers the complete benchmark process, not the individual Kruskal and Prim algorithms.
- Operation counters are algorithmic proxies and do not represent exact CPU instructions.
- The model does not account for cable capacity, terrain, reliability, maintenance or changing installation costs.

## 17. Follow-up Experiment

A useful follow-up experiment would test larger graphs, more density levels and additional repetitions. Separate peak-memory measurements for Kruskal and Prim would provide a more direct memory comparison. Repeating the experiments on different machines would also help evaluate how hardware and system conditions affect observed performance.