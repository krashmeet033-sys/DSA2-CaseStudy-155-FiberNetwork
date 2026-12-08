#include "kruskal.h"
#include <algorithm>
#include <numeric>
#include <chrono>

class DSU {
    std::vector<int> parent, size;
public:
    unsigned long long operations = 0;
    explicit DSU(int n) : parent(n), size(n,1) { std::iota(parent.begin(),parent.end(),0); }
    int find(int x) {
        ++operations;
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    bool unite(int a,int b) {
        a=find(a); b=find(b);
        if (a==b) return false;
        if (size[a] < size[b]) std::swap(a,b);
        parent[b]=a; size[a]+=size[b]; return true;
    }
};
MSTResult kruskal(const Graph& g) {
    auto start=std::chrono::steady_clock::now();
    MSTResult r; DSU dsu(g.vertices);
    std::vector<Edge> sorted=g.edges;
    std::sort(sorted.begin(),sorted.end(),[&](const Edge&a,const Edge&b){
        ++r.sortComparisons;
        if(a.w!=b.w) return a.w<b.w;
        if(a.u!=b.u) return a.u<b.u;
        return a.v<b.v;
    });
    for(const auto&e:sorted) {
        ++r.operations;
        if(e.u!=e.v && dsu.unite(e.u,e.v)) {
            r.chosen.push_back(e); r.totalCost+=e.w;
        }
    }
    r.components=g.vertices-static_cast<int>(r.chosen.size());
    r.operations += dsu.operations;
    r.elapsedMicroseconds=std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-start).count();
    return r;
}
