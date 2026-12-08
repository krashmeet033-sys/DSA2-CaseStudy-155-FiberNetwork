
#!/bin/bash
set -e

mkdir -p build

g++ -std=c++17 -O2 -Wall -Wextra -pedantic \
    src/main.cpp \
    src/graph.cpp \
    src/kruskal.cpp \
    src/prim.cpp \
    src/verifier.cpp \
    -o build/fiber_mst

g++ -std=c++17 -O2 -Wall -Wextra -pedantic \
    benchmarks/benchmark.cpp \
    src/graph.cpp \
    src/kruskal.cpp \
    src/prim.cpp \
    -o build/benchmark

echo "Build successful:"
echo "  build/fiber_mst"
echo "  build/benchmark"
