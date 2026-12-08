# DSA II Case Study 155 — Minimum-Cost Fiber Network Design

**An Algorithmic Implementation and Performance Comparison of Kruskal’s and Prim’s Minimum Spanning Tree Algorithms in C++17**

![Language](https://img.shields.io/badge/Language-C%2B%2B17-blue)
![Subject](https://img.shields.io/badge/Subject-DSA%20II-purple)
![Case Study](https://img.shields.io/badge/Case%20Study-155-orange)
![Algorithms](https://img.shields.io/badge/Algorithms-Kruskal%20%7C%20Prim-success)
![Testing](https://img.shields.io/badge/Testing-10%20Input%20Cases-brightgreen)

---

## 1. Project Introduction

**Minimum-Cost Fiber Network Design** is an algorithmic investigation developed for Data Structures and Algorithms II (DSA II), Case Study No. 155.

The project models a practical network infrastructure problem in which a service provider must connect buildings across a campus or geographical area using fiber-optic cables while minimizing the overall installation cost.

The problem is represented as an **undirected, weighted graph**, where:

- Each building is represented by a vertex.
- Each possible fiber connection is represented by an edge.
- Each edge weight represents the installation cost of that connection.

The project implements and compares two classical Minimum Spanning Tree (MST) algorithms:

1. **Kruskal’s Algorithm** — primary implementation using edge sorting and Disjoint Set Union (DSU).
2. **Prim’s Algorithm** — alternative implementation using an adjacency list and a binary min-heap.

The implementation supports disconnected graphs by constructing a Minimum Spanning Forest (MSF), validates input constraints, compares algorithm results, and uses an independent exhaustive-search oracle to verify small graph instances.

It also includes reproducible sparse and dense graph benchmarks, operation counters, CSV result files, and performance visualization.

The primary objective is not simply to build a working program, but to investigate algorithm correctness, data structure selection, theoretical complexity, and observed performance under different graph conditions.

## 2. Student Information

| Field | Details |
|---|---|
| Student Name | Rashmeet Kaur Nanade |
| Roll Number | 150096725165 |
| University | ITM Skills University |
| Degree | B.Tech Computer Science and Engineering |
| Academic Year | Second Year |
| Cohort | Demis Hassabis |
| Subject | Data Structures and Algorithms II |
| Case Study Number | 155 |
| Case Study Title | Minimum-Cost Fiber Network Design |
| Programming Language | C++17 |

## 3. Case Study Problem Statement

A service provider needs to establish fiber-optic connections between buildings while minimizing the total installation cost.

Given a set of buildings and possible fiber connections, the task is to select a subset of connections that:

- Connects all buildings that are reachable from one another.
- Minimizes the sum of selected edge weights.
- Avoids cycles.
- Correctly handles buildings that cannot be connected to the rest of the network.

The problem is formally represented using a weighted, undirected graph:

\[
G=(V,E)
\]

Where:

- \(V\) represents the set of buildings.
- \(E\) represents the set of possible fiber connections.
- \(w(u,v)\) represents the installation cost of connecting buildings \(u\) and \(v\).

For a connected graph, the objective is to construct a Minimum Spanning Tree containing exactly \(V-1\) edges.

For a disconnected graph, the objective is to construct a Minimum Spanning Forest containing:

\[
V-C
\]

edges, where \(C\) is the number of connected components.

The overall objective is:

\[
\text{Minimize } \sum_{e\in T} w(e)
\]

Subject to the selected edges connecting every vertex within its original connected component without creating cycles.

## 4. Project Objectives

The main objectives of this project are:

1. Formalize the fiber-network scenario as a weighted graph optimization problem.
2. Implement Kruskal’s algorithm using sorting and Disjoint Set Union.
3. Implement Prim’s algorithm using an adjacency list and a binary min-heap.
4. Select and justify suitable data structures for both algorithms.
5. Support disconnected graphs and minimum spanning forests.
6. Handle duplicate edge weights, parallel edges, self-loops, and zero-weight edges.
7. Validate malformed inputs and invalid graph constraints.
8. Verify correctness through algorithm agreement and an independent exhaustive-search oracle.
9. Compare algorithm performance on sparse and dense graphs.
10. Record execution times, operation counts, and priority-queue activity.
11. Generate reproducible benchmark datasets and labelled performance graphs.
12. Analyze theoretical complexity against experimentally observed performance.

## 5. Learning Outcomes

This investigation demonstrates the following learning outcomes:

- Converting a practical network-design requirement into a formal graph problem.
- Applying Minimum Spanning Tree concepts to a real-world optimization scenario.
- Understanding the Greedy approach used by Kruskal’s and Prim’s algorithms.
- Applying Disjoint Set Union with path compression and union by size.
- Using adjacency lists and priority queues for graph processing.
- Understanding correctness invariants and cycle prevention.
- Analyzing time and auxiliary-space complexity.
- Handling boundary cases, disconnected components, and multiple optimal solutions.
- Designing reproducible experiments and interpreting empirical performance measurements.
- Understanding the difference between a Minimum Spanning Tree and a shortest-path tree.

## 6. Technologies and Tools Used

| Technology | Purpose |
|---|---|
| C++17 | Implementation of graph structures and MST algorithms |
| STL `vector` | Edge storage, adjacency lists, DSU arrays, and result storage |
| STL `sort` | Sorting edges for Kruskal’s algorithm |
| STL `priority_queue` | Min-priority queue for Prim’s algorithm |
| STL `tuple` | Storing priority-queue entries |
| STL `numeric` | DSU initialization |
| `<chrono>` | Measuring algorithm execution time |
| `<random>` | Reproducible graph generation |
| CSV | Benchmark result storage |
| Python 3 | Running the graph visualization script |
| Matplotlib | Generating runtime comparison graphs |
| GCC / Clang | C++17 compilation |
| Visual Studio Code | Development and terminal execution |
| Git and GitHub | Version control and project submission |

## 7. Data Structures Used

| Algorithm | Data Structure | Purpose and Justification |
|---|---|---|
| Kruskal | Edge List (`vector<Edge>`) | Stores candidate connections and supports sorting by increasing weight |
| Kruskal | Disjoint Set Union (DSU) | Detects whether an edge connects two different components |
| Prim | Adjacency List | Efficiently stores and traverses neighboring vertices |
| Prim | Binary Min-Heap | Retrieves the minimum-weight available edge |
| Prim | Visited Array | Prevents vertices from being added to the forest more than once |
| Both | Result Vector | Stores the selected edges of the minimum spanning tree or forest |

### 7.1 Disjoint Set Union

Kruskal’s algorithm uses a Disjoint Set Union structure with:

- **Path Compression:** During a `FIND` operation, vertices are connected directly to their representative to reduce future lookup costs.
- **Union by Size:** The smaller component is attached to the larger component during a `UNION` operation.

These optimizations make DSU operations nearly constant amortized time.

### 7.2 Binary Min-Heap

Prim’s algorithm uses a binary min-heap implemented through C++ `priority_queue` with `greater`.

Each heap entry stores:

\[
(weight,\ vertex,\ parent)
\]

The minimum-weight candidate is extracted first. The implementation uses lazy heap entries: entries referring to vertices that have already been visited are discarded as stale entries.

## 8. Algorithm Explanations

### A. Kruskal’s Algorithm — Primary Algorithm

Kruskal’s algorithm constructs a minimum spanning tree by considering edges in nondecreasing order of weight.

**Working procedure:**

1. Sort all candidate edges by increasing weight.
2. Initialize the DSU with one separate set for each vertex.
3. Process edges in sorted order.
4. Use `FIND` to determine the components of the two endpoints.
5. If both endpoints belong to different components, accept the edge.
6. Merge the components using `UNION`.
7. Reject edges that would create cycles.
8. Continue until all possible connections have been processed.

For disconnected graphs, the algorithm returns a minimum spanning forest.

**Why Kruskal is suitable:**

The edge-list representation makes sorting straightforward, and DSU provides efficient cycle detection. The approach is particularly convenient when the graph is supplied as a collection of candidate connections.

### B. Prim’s Algorithm — Alternative Algorithm

Prim’s algorithm constructs a minimum spanning tree by growing a connected tree from a starting vertex.

**Working procedure:**

1. Mark all vertices as unvisited.
2. Select an unvisited vertex as the root of a new component.
3. Insert the root into the min-heap with weight zero.
4. Extract the minimum-weight heap entry.
5. Ignore the entry if its vertex has already been visited.
6. Otherwise, mark the vertex as visited.
7. If it has a parent, add the corresponding edge to the forest.
8. Insert candidate edges leading to unvisited neighbors.
9. Continue until the heap is empty.
10. Restart from another unvisited vertex if any disconnected component remains.

**Why Prim is suitable:**

The adjacency list provides efficient neighbor traversal, while the min-heap selects the next minimum-weight candidate. Restarting from unvisited vertices enables minimum spanning forest construction.

## 9. Mathematical Formulation

Let:

- \(V\) = number of vertices.
- \(E\) = number of edges.
- \(C\) = number of connected components.
- \(T\) = selected minimum spanning tree or forest edges.
- \(w(e)\) = weight of an edge.

**Total installation cost:**

\[
Cost(T)=\sum_{e\in T}w(e)
\]

**Number of selected edges:**

For a connected graph:

\[
|T|=V-1
\]

For a disconnected graph:

\[
|T|=V-C
\]

**Optimization objective:**

\[
T^*=\arg\min_T\sum_{e\in T}w(e)
\]

Subject to the forest connecting exactly the vertices belonging to the same connected components of the original graph.

## 10. Input Format and Constraints

The program reads graph input from standard input.

**Input format:**

```text
V E
u1 v1 w1
u2 v2 w2
...
uE vE wE
```

Where:

- `V` is the number of vertices.
- `E` is the number of edges.
- `u` and `v` are the endpoint vertex indices.
- `w` is the edge weight representing installation cost.

**Example:**

```text
5 7
0 1 2
0 2 6
1 2 3
1 3 8
2 3 4
2 4 7
3 4 5
```

### 10.1 Input Constraints

| Parameter | Constraint |
|---|---|
| Number of vertices | \(1 \leq V \leq 200000\) |
| Number of edges | \(0 \leq E \leq 2000000\) |
| Vertex indices | \(0\) through \(V-1\) |
| Edge weights | \(0 \leq w \leq 10^{12}\) |
| Graph type | Undirected and weighted |
| Parallel edges | Allowed |
| Equal weights | Allowed |
| Self-loops | Accepted but never selected |
| Disconnected graphs | Supported |

The implementation uses `long long` for edge weights and total installation cost.

## 11. Correctness Invariants and Validation Rules

The implementation follows the following correctness conditions:

1. **Valid Vertex Invariant:** Every edge endpoint must be within the valid vertex-index range.
2. **Acyclicity Invariant:** Kruskal accepts an edge only when its endpoints belong to different DSU components.
3. **Minimum-Edge Selection Invariant:** Kruskal processes edges in nondecreasing order of weight.
4. **Prim Visited Invariant:** A vertex is added to the growing forest only once.
5. **Prim Minimum-Candidate Invariant:** The minimum available heap entry is processed before higher-weight candidates.
6. **Forest Edge-Count Invariant:** A minimum spanning forest with \(V\) vertices and \(C\) components contains exactly \(V-C\) edges.
7. **Algorithm Agreement:** Both algorithms must produce the same minimum total cost and component count for the same graph.
8. **Independent Verification:** Small graphs are additionally checked against an exhaustive-search oracle.

The program rejects invalid vertex indices, invalid vertex and edge counts, negative weights, weights outside the supported range, and malformed or incomplete edge input.

## 12. Independent Correctness Verification

An independent exhaustive-search oracle is implemented in `src/verifier.cpp`.

It verifies small graph instances containing at most 20 edges.

The oracle:

1. Determines the connected components of the original graph.
2. Calculates the required number of forest edges as \(V-C\).
3. Enumerates candidate edge subsets of that size.
4. Rejects subsets containing cycles.
5. Rejects subsets that fail to preserve the original graph's connectivity relationships.
6. Calculates the cost of each valid candidate.
7. Identifies the minimum-cost spanning forest.

The oracle is independent of the production Kruskal and Prim implementations.

Because exhaustive enumeration is exponential, it is restricted to graphs with at most 20 edges. Larger graphs are verified through algorithm agreement and spanning-forest properties.

## 13. Project Architecture and Folder Structure

```text
DSA2-CaseStudy-155-FiberNetwork/
│
├── benchmarks/
│   ├── benchmark.cpp
│   └── results/
│       ├── benchmark.csv
│       ├── benchmark_mac.csv
│       ├── sparse_runtime.png
│       └── dense_runtime.png
│
├── docs/
│   └── Algorithm_Design.md
│
├── scripts/
│   └── plot_results.py
│
├── src/
│   ├── graph.cpp
│   ├── graph.h
│   ├── kruskal.cpp
│   ├── kruskal.h
│   ├── main.cpp
│   ├── prim.cpp
│   ├── prim.h
│   ├── verifier.cpp
│   └── verifier.h
│
├── tests/
│   ├── connected.txt
│   ├── disconnected.txt
│   ├── duplicate_weights.txt
│   ├── expected_outputs.txt
│   ├── invalid_vertex.txt
│   ├── malformed_input.txt
│   ├── negative_weight.txt
│   ├── self_loop_parallel.txt
│   ├── single_vertex.txt
│   ├── test_cases.txt
│   ├── zero_vertices.txt
│   └── zero_weight_edge.txt
│
├── .gitignore
├── build.sh
└── README.md
```

### Important Source Files

| File | Responsibility |
|---|---|
| `graph.h` / `graph.cpp` | Graph representation, edge insertion, and input validation |
| `kruskal.h` / `kruskal.cpp` | Kruskal's algorithm and DSU |
| `prim.h` / `prim.cpp` | Prim's algorithm and min-heap processing |
| `verifier.h` / `verifier.cpp` | Independent exhaustive minimum spanning forest oracle |
| `main.cpp` | Input processing, algorithm execution, and result reporting |
| `benchmark.cpp` | Sparse/dense graph generation and performance measurement |
| `plot_results.py` | Runtime comparison graph generation |
| `Algorithm_Design.md` | Problem definition, pseudocode, invariants, complexity, and analysis |

## 14. Installation and Build Instructions

### Prerequisites

- macOS or Linux.
- C++17-compatible compiler (`g++` or `clang++`).
- Python 3 for performance graph generation.
- Matplotlib for plotting.

### Step 1: Clone the Repository

```bash
git clone https://github.com/krashmeet033-sys/DSA2-CaseStudy-155-FiberNetwork.git
```

### Step 2: Open the Project Folder

```bash
cd DSA2-CaseStudy-155-FiberNetwork
```

### Step 3: Make the Build Script Executable

```bash
chmod +x build.sh
```

### Step 4: Compile the Project

```bash
./build.sh
```

The script compiles both executables:

```text
Build successful:
  build/fiber_mst
  build/benchmark
```

The compilation uses:

```text
-std=c++17
-O2
-Wall
-Wextra
-pedantic
```

## 15. How to Execute the Application

### 15.1 Run a Connected Graph

```bash
./build/fiber_mst < tests/connected.txt
```

Expected key results:

| Algorithm | Minimum Cost | Components | Selected Edges |
|---|---:|---:|---:|
| Kruskal | 14 | 1 | 4 |
| Prim | 14 | 1 | 4 |

The program also reports the algorithm execution time, operation counters, and correctness verification status.

### 15.2 Run a Disconnected Graph

```bash
./build/fiber_mst < tests/disconnected.txt
```

Expected key results:

| Algorithm | Minimum Cost | Components | Selected Edges |
|---|---:|---:|---:|
| Kruskal | 13 | 2 | 3 |
| Prim | 13 | 2 | 3 |

The program identifies the disconnected graph and reports a minimum spanning forest rather than incorrectly claiming that a single spanning tree exists.

### 15.3 Run Additional Test Cases

```bash
./build/fiber_mst < tests/single_vertex.txt

./build/fiber_mst < tests/duplicate_weights.txt

./build/fiber_mst < tests/self_loop_parallel.txt

./build/fiber_mst < tests/zero_weight_edge.txt
```

### 15.4 Manual Input

Run:

```bash
./build/fiber_mst
```

Enter the graph using the specified input format.

The program calculates both Kruskal and Prim results and displays their comparison.

## 16. Testing and Expected Results

The project includes ten reproducible input test cases.

| No. | Test File | Purpose | Expected Behavior |
|---:|---|---|---|
| 1 | `connected.txt` | Normal connected graph | MST cost 14 |
| 2 | `disconnected.txt` | Multiple connected components | MSF cost 13 |
| 3 | `single_vertex.txt` | Single building with no connections | Cost 0 |
| 4 | `duplicate_weights.txt` | Multiple optimal MSTs | MST cost 3 |
| 5 | `self_loop_parallel.txt` | Self-loops and parallel edges | MST cost 5 |
| 6 | `invalid_vertex.txt` | Invalid vertex index | Input rejected |
| 7 | `zero_vertices.txt` | Invalid zero-vertex graph | Input rejected |
| 8 | `negative_weight.txt` | Negative edge weight | Input rejected |
| 9 | `malformed_input.txt` | Missing or malformed edge data | Input rejected |
| 10 | `zero_weight_edge.txt` | Valid zero-cost connection | MST cost 0 |

### Testing Results

The ten input scenarios were executed and checked.

**Valid graph cases:**

- Six valid graph scenarios were accepted.
- Kruskal and Prim returned matching minimum costs and component counts.
- The small graph cases were checked using the exhaustive oracle where eligible.

**Invalid input cases:**

- Four invalid-input scenarios were rejected as expected.
- Appropriate validation errors were produced.

The expected key results and error messages are documented in:

- `tests/test_cases.txt`
- `tests/expected_outputs.txt`

Run individual test cases using the commands in Section 15.

## 17. Complexity Analysis

Let:

- \(V\) represent the number of vertices.
- \(E\) represent the number of edges.

| Algorithm | Time Complexity | Auxiliary Space Complexity |
|---|---|---|
| Kruskal | \(O(E\log E)\) | \(O(V+E)\) |
| Prim (Adjacency List + Lazy Binary Min-Heap) | \(O((V+E)\log(E+1))\) | \(O(V+E)\) |

### Kruskal's Complexity

The main operation is sorting all edges:

\[
O(E\log E)
\]

DSU operations use path compression and union by size, resulting in nearly constant amortized operation costs.

The graph edge storage, sorted edge copy, DSU arrays, and result storage contribute to the overall space requirement.

### Prim's Complexity

Prim uses an adjacency list and a binary min-heap.

With lazy heap entries, multiple candidate edges can be inserted for a vertex. Therefore, the heap may contain stale entries that are discarded when extracted.

The time complexity is:

\[
O((V+E)\log(E+1))
\]

The adjacency list, visited array, priority queue, and selected-edge storage require:

\[
O(V+E)
\]

space.

## 18. Benchmarking Methodology

The project compares Kruskal and Prim using generated sparse and dense graph workloads.

### 18.1 Benchmark Configuration

| Parameter | Configuration |
|---|---|
| Graph categories | Sparse and dense |
| Vertex counts | 50, 100, 200, 400 |
| Total configurations | 8 |
| Repetitions per configuration | 5 |
| Random seed | 12345 |
| Timing unit | Microseconds |
| Timing statistic | Median |
| Correctness check | Minimum cost and component count agreement |
| Output format | CSV |

### 18.2 Sparse Graph Generation

Sparse graphs contain relatively few edges compared with the maximum possible number of edges.

The benchmark generates approximately:

\[
E=4V
\]

subject to the maximum number of possible undirected edges.

### 18.3 Dense Graph Generation

Dense graphs contain substantially more edges.

The benchmark generates approximately:

\[
E=\frac{V(V-1)}{4}
\]

A connected backbone is generated first so that the benchmark workloads are connected.

### 18.4 Measurement Method

For every graph configuration:

1. Generate a graph using the fixed random seed.
2. Run Kruskal and Prim on the same graph.
3. Repeat the measurements five times.
4. Record the median execution time.
5. Record algorithm operation counters.
6. Compare the resulting minimum costs and component counts.
7. Store the results in CSV format.

The benchmark records:

- Kruskal median execution time.
- Prim median execution time.
- Kruskal sorting comparisons.
- Kruskal operation count.
- Prim operation count.
- Prim heap pushes.
- Prim heap pops.
- Prim stale heap pops.
- Prim maximum heap size.
- Correctness status.

The benchmark measures the algorithm execution rather than CSV writing or graph plotting.

## 19. Actual Benchmark Results

The following measurements are from `benchmarks/results/benchmark_mac.csv`.

**All eight configurations reported `PASS` for the cost comparison.**

| Graph Type | Vertices (V) | Edges (E) | Kruskal Median (µs) | Prim Median (µs) |
|---|---:|---:|---:|---:|
| Sparse | 50 | 200 | 8.958 | 10.209 |
| Sparse | 100 | 400 | 14.375 | 17.958 |
| Sparse | 200 | 800 | 35.917 | 47.083 |
| Sparse | 400 | 1,600 | 115.083 | 176.750 |
| Dense | 50 | 612 | 33.917 | 47.667 |
| Dense | 100 | 2,475 | 186.000 | 463.959 |
| Dense | 200 | 9,950 | 530.042 | 753.208 |
| Dense | 400 | 39,900 | 2,162.040 | 3,031.880 |

### 19.1 Operation and Heap Measurements

Selected measurements from the same benchmark:

| Configuration | Kruskal Sort Comparisons | Kruskal Operations | Prim Operations | Prim Heap Pushes | Prim Stale Pops |
|---|---:|---:|---:|---:|---:|
| Sparse, V=50 | 1,755 | 961 | 802 | 201 | 151 |
| Sparse, V=400 | 19,238 | 7,769 | 6,402 | 1,601 | 1,201 |
| Dense, V=50 | 6,476 | 3,007 | 2,450 | 613 | 563 |
| Dense, V=400 | 686,235 | 199,120 | 159,602 | 39,901 | 39,501 |

The complete measurements are available in:

`benchmarks/results/benchmark_mac.csv`

An earlier benchmark run is retained separately in:

`benchmarks/results/benchmark.csv`

The two files represent separate measurement runs and should not be combined as if they were the same experiment.

## 20. Performance Graphs

The following graphs are generated from the recorded Mac benchmark data.

### 20.1 Sparse Graph Runtime Comparison

The graph compares the median execution time of Kruskal and Prim as the number of vertices increases in sparse graph workloads.

![Sparse Graph Runtime Comparison](benchmarks/results/sparse_runtime.png)

### 20.2 Dense Graph Runtime Comparison

The graph compares the median execution time of both algorithms on denser graph workloads.

![Dense Graph Runtime Comparison](benchmarks/results/dense_runtime.png)

Both graphs are generated using `scripts/plot_results.py` and the benchmark CSV data.

## 21. Comparative Performance Analysis

### 21.1 Sparse Graph Performance

Kruskal recorded a lower median execution time than Prim in all four tested sparse configurations.

For example, at \(V=400\):

- Kruskal: 115.083 µs
- Prim: 176.750 µs

This demonstrates that the edge-sorting and DSU approach performed efficiently for the tested sparse graph workloads.

### 21.2 Dense Graph Performance

The difference was more noticeable in the dense configurations.

At \(V=400\):

- Kruskal: 2,162.040 µs
- Prim: 3,031.880 µs

Kruskal was faster in this particular experiment, although its sorting comparison count increased substantially as the number of edges increased.

### 21.3 Prim Heap Activity

The lazy min-heap implementation may insert several candidate edges for the same vertex.

When a vertex has already been visited, later entries for that vertex are discarded as stale entries.

For the dense graph with \(V=400\):

- Heap pushes: 39,901
- Heap pops: 39,901
- Stale pops: 39,501
- Maximum heap size: 39,221

This demonstrates the additional heap activity that can occur with a lazy priority-queue implementation.

### 21.4 Theory Versus Measured Runtime

Theoretical complexity describes how an algorithm scales as the input grows.

Actual measured runtime can also be influenced by:

- Compiler optimization.
- Processor architecture.
- Memory allocation.
- Cache behavior.
- Priority-queue activity.
- Graph density.
- Operating-system activity.
- Measurement overhead.

Therefore, the observed results should be interpreted as measurements from the tested machine and generated workloads, rather than universal performance guarantees.

## 22. Advantages and Disadvantages

| Algorithm | Advantages | Disadvantages |
|---|---|---|
| Kruskal | Straightforward edge selection; efficient DSU cycle detection; convenient edge-list processing | Sorting all edges can be expensive for very large edge sets |
| Prim | Builds a tree by exploring neighboring vertices; adjacency lists support efficient traversal | Lazy heap entries can increase heap activity and memory usage |
 
### Kruskal

**Advantages:**

- Uses a clear greedy edge-selection strategy.
- DSU efficiently prevents cycles.
- Naturally handles disconnected graphs.
- Performs well in the tested benchmark configurations.

**Disadvantages:**

- Requires sorting all candidate edges.
- Sorting cost increases with the number of edges.
- Stores a sorted copy of the edge list.

### Prim

**Advantages:**

- Grows the minimum spanning tree from a starting vertex.
- Uses adjacency lists to explore neighboring vertices.
- Uses a min-heap to select minimum-weight candidate edges.
- Supports disconnected graphs through repeated component starts.

**Disadvantages:**

- Lazy priority-queue entries can produce stale heap pops.
- Dense graphs can create substantial heap activity.
- Performance depends on the graph representation and priority-queue implementation.

## 23. MST Versus Shortest-Path Tree

A Minimum Spanning Tree and a shortest-path tree solve different optimization problems.

**Minimum Spanning Tree:**

- Minimizes the total weight of the selected edges.
- Connects all vertices in a connected graph.
- Does not require minimizing the path distance from a particular source.

**Shortest-Path Tree:**

- Is constructed relative to a chosen source vertex.
- Minimizes the path distance from that source to every other reachable vertex.
- Does not necessarily minimize the total weight of the selected edges.

For this case study, the goal is to minimize the total installation cost of the complete fiber network. Therefore, a Minimum Spanning Tree is the appropriate model.

## 24. Multiple Optimal Minimum Spanning Trees

A graph can contain multiple minimum spanning trees when different edges have equal weights.

In such situations, Kruskal and Prim may select different edge combinations while still producing the same minimum total cost.

The project demonstrates this through `tests/duplicate_weights.txt`.

Expected result:

- Minimum total cost: 3
- Connected components: 1
- Selected edges: 3

Correctness does not require the two algorithms to return identical edge lists. The selected structures must satisfy the spanning-tree properties and achieve the same optimal total cost.

## 25. Real-World Applications

Minimum Spanning Tree algorithms are useful in several network-design applications.

| Application | How MST Is Used |
|---|---|
| Fiber-optic networks | Connecting buildings while minimizing cable installation cost |
| Computer networks | Designing cost-efficient network connections |
| Electrical infrastructure | Connecting locations using minimum total wiring cost |
| Road networks | Planning low-cost connections between locations |
| Telecommunications | Designing network infrastructure |
| Water distribution | Connecting facilities through low-cost pipeline layouts |

## 26. Assumptions and Limitations

### Assumptions

- The graph is undirected.
- Edge weights represent non-negative installation costs.
- Costs are additive.
- The graph is supplied as a finite collection of vertices and edges.
- Parallel edges and equal weights are permitted.
- A disconnected graph should produce a minimum spanning forest.
- A unique minimum spanning tree is not required.

### Limitations

1. Cable capacity is not modeled.
2. Terrain, installation difficulty, and geographical restrictions are not modeled.
3. Reliability and maintenance costs are not included.
4. The model assumes static installation costs.
5. The exhaustive oracle is restricted to graphs with at most 20 edges.
6. The benchmark covers eight generated graph configurations and five repetitions per configuration.
7. The recorded memory measurement is process-level rather than an isolated per-algorithm comparison.
8. Operation counters are implementation-level proxies and do not represent exact CPU instructions.
9. Results from one machine cannot establish universal performance superiority.

## 27. Experimental Conclusion and Recommendation

The experiment successfully implemented and compared Kruskal’s and Prim’s Minimum Spanning Tree algorithms for the minimum-cost fiber network problem.

Both algorithms produced matching minimum costs and component counts across all eight recorded benchmark configurations.

In the latest recorded Mac benchmark:

- Kruskal was faster in all eight tested configurations.
- Kruskal's edge sorting and DSU approach performed efficiently for the tested workloads.
- Prim's lazy min-heap produced substantial stale-entry activity, particularly on dense graphs.

**Recommendation for the tested implementation:** Kruskal is the preferred approach based on the measured execution times in this experiment.

However, this recommendation is specific to the tested graph generator, implementation, compiler, machine, and workload sizes. Prim remains an important alternative, particularly when a different graph representation or priority-queue strategy is appropriate.

The project demonstrates that algorithm selection should consider theoretical complexity, graph characteristics, implementation details, and measured experimental evidence.

## 28. Future Improvements

Potential extensions include:

- Testing larger graph sizes and additional graph-density levels.
- Increasing benchmark repetitions.
- Measuring peak memory separately for Kruskal and Prim.
- Comparing Prim with an indexed priority queue or decrease-key implementation.
- Testing additional graph structures and adversarial workloads.
- Running benchmarks on multiple hardware configurations.
- Adding graphical visualization of the selected fiber network.
- Modeling practical constraints such as cable capacity, terrain, reliability, and maintenance cost.

## 29. Repository and Project Resources

**GitHub Repository:**

https://github.com/krashmeet033-sys/DSA2-CaseStudy-155-FiberNetwork

**Important project resources:**

- Algorithm design and pseudocode: `docs/Algorithm_Design.md`
- Source code: `src/`
- Test inputs: `tests/`
- Expected test results: `tests/expected_outputs.txt`
- Benchmark implementation: `benchmarks/benchmark.cpp`
- Latest Mac benchmark results: `benchmarks/results/benchmark_mac.csv`
- Sparse runtime graph: `benchmarks/results/sparse_runtime.png`
- Dense runtime graph: `benchmarks/results/dense_runtime.png`
- Graph plotting script: `scripts/plot_results.py`


## 30. Terminal Demonstrations

The following screenshots show the project build, algorithm execution, boundary-case handling, invalid-input validation, benchmark results, and correctness verification.

### 30.1 Successful Build

![Successful C++17 build](screenshots/01_build_success.png)

### 30.2 Connected Graph Execution

![Connected graph execution using Kruskal and Prim](screenshots/02_connected_graph.png)

### 30.3 Disconnected Graph Execution

![Disconnected graph minimum spanning forest](screenshots/03_disconnected_graph.png)

### 30.4 Duplicate Edge Weights

![Duplicate edge weights and multiple valid minimum spanning trees](screenshots/04_duplicate_weights.png)

### 30.5 Boundary Cases

**Single vertex:**

![Single vertex boundary case](screenshots/05a_single_vertex_test.png)

**Zero-weight edge:**

![Zero-weight edge boundary case](screenshots/05b_zero_weight_edge_test.png)

### 30.6 Invalid Input Handling

![Invalid vertex, zero vertices, negative weight, and malformed input validation](screenshots/06_invalid_inputs.png)

### 30.7 Benchmark Results

![Sparse and dense benchmark results for Kruskal and Prim](screenshots/07_benchmark_results.png)

### 30.8 Correctness Verification

![Kruskal and Prim cross-check and exhaustive oracle verification](screenshots/08_correctness_verification.png)

---

## 31. Author Information

**Rashmeet Kaur Nanade**\
Roll Number: 150096725165\
B.Tech Computer Science and Engineering\
ITM Skills University\
Cohort: Demis Hassabis

**Subject:** Data Structures and Algorithms II\
**Case Study No.:** 155\
**Project:** Minimum-Cost Fiber Network Design

**GitHub:** [krashmeet033-sys](https://github.com/krashmeet033-sys)

---

*Academic project developed as part of the Data Structures and Algorithms II Case Study investigation.*

