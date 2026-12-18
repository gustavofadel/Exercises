#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

struct DSU {
    vi parent, sz;
    int components, maxSize;

    DSU(int n) : parent(n + 1), sz(n + 1, 1), components(n), maxSize(1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        components--;
        maxSize = max(maxSize, sz[a]);
    }
};

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    DSU dsu(n);
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        dsu.unite(a, b);
        cout << dsu.components << ' ' << dsu.maxSize << '\n';
    }

    return 0;
}