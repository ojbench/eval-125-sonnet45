#include <cstdio>
#include <unordered_map>
#include <vector>
#include <algorithm>

using namespace std;

class UnionFind {
private:
    unordered_map<int, int> parent;
    unordered_map<int, int> rank;

public:
    // Find with path compression
    int find(int x) {
        if (parent.find(x) == parent.end()) {
            parent[x] = x;
            rank[x] = 0;
        }
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    // Union by rank
    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);

        if (rootX == rootY) return;

        if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        } else if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        } else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }

    void clear() {
        parent.clear();
        rank.clear();
    }
};

struct Constraint {
    int i, j, e;
};

int main() {
    int t;
    scanf("%d", &t);

    while (t--) {
        int n;
        scanf("%d", &n);

        vector<Constraint> constraints(n);
        UnionFind uf;

        // Read all constraints
        for (int k = 0; k < n; k++) {
            scanf("%d %d %d", &constraints[k].i, &constraints[k].j, &constraints[k].e);
        }

        // Process all equality constraints first
        for (int k = 0; k < n; k++) {
            if (constraints[k].e == 1) {
                uf.unite(constraints[k].i, constraints[k].j);
            }
        }

        // Check inequality constraints
        bool satisfied = true;
        for (int k = 0; k < n; k++) {
            if (constraints[k].e == 0) {
                // Inequality constraint: x_i != x_j
                // If they're in the same equivalence class, contradiction
                if (uf.find(constraints[k].i) == uf.find(constraints[k].j)) {
                    satisfied = false;
                    break;
                }
            }
        }

        if (satisfied) {
            printf("YES\n");
        } else {
            printf("NO\n");
        }
    }

    return 0;
}
